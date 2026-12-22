#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#define KEY "/tmp/pub_sub"

#define MESSAGE_COUNT 20
#define MESSAGE_SIZE 256

#define SEM_COUNT 3
#define SEM_MUTEX 0
#define SEM_EMPTY 1
#define SEM_FULL 2


typedef struct {
    char text[MESSAGE_SIZE];
} Message;

typedef struct {
    int read;
    int written;
    int active_processes;
    Message messages[MESSAGE_COUNT];
} SharedBuffer;

static volatile sig_atomic_t running = 1;

static void handle_signal(int sig) {
    (void)sig;
    running = 0;
}

static int sem_op_checked(int semid, unsigned short num, short delta, short flg) {
    struct sembuf op = {num, delta, flg};
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            if (!running) {
                return -1;
            }
            continue;
        }
        return -1;
    }
    return 0;
}

static int sem_op_uninterruptible(int semid, unsigned short num, short delta, short flg) {
    struct sembuf op = {num, delta, flg};
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            continue;
        }
        return -1;
    }
    return 0;
}

void producer(SharedBuffer *buf, int semid) {
    while (running) {
        if (sem_op_checked(semid, SEM_EMPTY, -1, 0) == -1) {
            break;
        }
        if (sem_op_checked(semid, SEM_MUTEX, -1, SEM_UNDO) == -1) {
            sem_op_uninterruptible(semid, SEM_EMPTY, 1, 0);
            break;
        }

        int index = buf->written % MESSAGE_COUNT;
        snprintf(buf->messages[index].text, MESSAGE_SIZE, "Message %d", buf->written);
        printf("Produced: %s\n", buf->messages[index].text);
        fflush(stdout);
        buf->written++;

        sem_op_uninterruptible(semid, SEM_MUTEX, 1, SEM_UNDO);
        sem_op_uninterruptible(semid, SEM_FULL, 1, 0);

        sleep(rand() % 3 + 1); // Simulate production time
    }
}

void consumer(SharedBuffer *buf, int semid) {
    while (running) {
        if (sem_op_checked(semid, SEM_FULL, -1, 0) == -1) {
            break;
        }
        if (sem_op_checked(semid, SEM_MUTEX, -1, SEM_UNDO) == -1) {
            sem_op_uninterruptible(semid, SEM_FULL, 1, 0);
            break;
        }

        int index = buf->read % MESSAGE_COUNT;
        printf("Consumed %d: %s\n", buf->read, buf->messages[index].text);
        fflush(stdout);
        buf->read++;

        sem_op_uninterruptible(semid, SEM_MUTEX, 1, SEM_UNDO);
        sem_op_uninterruptible(semid, SEM_EMPTY, 1, 0);

        sleep(rand() % 3 + 1); // Simulate processing time
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (strcmp(argv[1], "producer") != 0 && strcmp(argv[1], "consumer") != 0)) {
        printf("Usage: %s <producer|consumer>\n", argv[0]);
        return 1;
    }

    int is_producer = strcmp(argv[1], "producer") == 0;

    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    int fd = open(KEY, O_CREAT | O_RDONLY, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("open key file");
        return 1;
    }
    close(fd);

    key_t key = ftok(KEY, 1);
    if (key == (key_t)-1) {
        perror("ftok");
        return 1;
    }

    int creator = 0;
    int semid = semget(key, SEM_COUNT, S_IRUSR | S_IWUSR | IPC_CREAT | IPC_EXCL);
    if (semid == -1) {
        if (errno == EEXIST) {
            semid = semget(key, SEM_COUNT, S_IRUSR | S_IWUSR);
        }
        if (semid == -1) {
            perror("semget");
            return 1;
        }
    } else {
        creator = 1;
    }

    int shmid = shmget(key, sizeof(SharedBuffer), S_IRUSR | S_IWUSR | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        if (creator) {
            semctl(semid, 0, IPC_RMID);
            unlink(KEY);
        }
        return 2;
    }

    SharedBuffer *buf = (SharedBuffer *)shmat(shmid, NULL, 0);
    if (buf == (SharedBuffer *)-1) {
        perror("shmat");
        if (creator) {
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
            unlink(KEY);
        }
        return 3;
    }

    if (creator) {
        memset(buf, 0, sizeof(SharedBuffer));
        int val = MESSAGE_COUNT;     
        semctl(semid, SEM_EMPTY, SETVAL, val);
        val = 0;
        semctl(semid, SEM_FULL, SETVAL, val);
        /* Unlock mutex last so concurrent joiners wait until init finishes */
        val = 1;
        semctl(semid, SEM_MUTEX, SETVAL, val);
    }

    if (sem_op_checked(semid, SEM_MUTEX, -1, SEM_UNDO) == 0) {
        buf->active_processes++;
        sem_op_uninterruptible(semid, SEM_MUTEX, 1, SEM_UNDO);
    } else {
        shmdt(buf);
        return 1;
    }

    srand(time(NULL));
    if (is_producer) {
        producer(buf, semid);
    } else {
        consumer(buf, semid);
    }

    if (sem_op_uninterruptible(semid, SEM_MUTEX, -1, SEM_UNDO) == 0) {
        buf->active_processes--;
        if (buf->active_processes <= 0) {
            unlink(KEY);
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
        } else {
            sem_op_uninterruptible(semid, SEM_MUTEX, 1, SEM_UNDO);
        }
    }

    shmdt(buf);
    return 0;
}
