#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAX_PARTICIPANTI 32
#define MAX_MESAJE 64
#define LUNGIME_NUME 32
#define LUNGIME_TEXT 256
#define LUNGIME_CALE 256

#define SEM_MUTEX 0
#define SEM_NOTIFICA(loc) (1 + (loc))
#define NR_SEMAFOARE (1 + MAX_PARTICIPANTI)

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};

typedef struct {
    unsigned long nr_ordine;
    pid_t pid_expeditor;
    int este_sistem;
    time_t timp;
    char expeditor[LUNGIME_NUME];
    char text[LUNGIME_TEXT];
} Mesaj;

typedef struct {
    int activ;
    pid_t pid;
    char nume[LUNGIME_NUME];
} Participant;

typedef struct {
    int nr_participanti;
    unsigned long urmatorul_nr;
    Participant participanti[MAX_PARTICIPANTI];
    Mesaj mesaje[MAX_MESAJE];
} CameraDiscutie;

static volatile sig_atomic_t g_ruleaza = 1;

static void tratare_semnal(int sig) {
    (void)sig;
    g_ruleaza = 0;
}

static int blocheaza_mutex(int semid) {
    struct sembuf op = {SEM_MUTEX, -1, SEM_UNDO};
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            if (!g_ruleaza) {
                return -1;
            }
            continue;
        }
        return -1;
    }
    return 0;
}

static int blocheaza_mutex_neintrerupt(int semid) {
    struct sembuf op = {SEM_MUTEX, -1, SEM_UNDO};
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            continue;
        }
        return -1;
    }
    return 0;
}

static int deblocheaza_mutex(int semid) {
    struct sembuf op = {SEM_MUTEX, 1, SEM_UNDO};
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            continue;
        }
        return -1;
    }
    return 0;
}

static void notifica_loc(int semid, int loc) {
    int val = semctl(semid, SEM_NOTIFICA(loc), GETVAL);
    if (val == 0) {
        struct sembuf op = {(unsigned short)SEM_NOTIFICA(loc), 1, 0};
        while (semop(semid, &op, 1) == -1) {
            if (errno != EINTR) {
                break;
            }
        }
    }
}

static void notifica_toti_activii(int semid, const CameraDiscutie *camera, int loc_exclus) {
    for (int i = 0; i < MAX_PARTICIPANTI; i++) {
        if (camera->participanti[i].activ && i != loc_exclus) {
            notifica_loc(semid, i);
        }
    }
}

static void construieste_cale_cheie(const char *nume_camera, char *iesire, size_t dim_iesire) {
    char curatat[128];
    size_t j = 0;
    for (size_t i = 0; nume_camera[i] != '\0' && j < sizeof(curatat) - 1; i++) {
        char c = nume_camera[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.') {
            curatat[j++] = c;
        } else {
            curatat[j++] = '_';
        }
    }
    curatat[j] = '\0';
    snprintf(iesire, dim_iesire, "/tmp/talk_camera_%s", curatat);
}

static key_t obtine_cheie_camera(const char *nume_camera, char *cale_cheie, size_t dim_cale) {
    construieste_cale_cheie(nume_camera, cale_cheie, dim_cale);

    int fd = open(cale_cheie, O_CREAT | O_RDONLY, 0666);
    if (fd == -1) {
        perror("open fisier cheie");
        return (key_t)-1;
    }
    close(fd);

    key_t cheie = ftok(cale_cheie, 'T');
    if (cheie == (key_t)-1) {
        perror("ftok");
        return (key_t)-1;
    }
    return cheie;
}

static void adauga_mesaj_blocat(CameraDiscutie *camera, int semid, int loc_expeditor,
                                pid_t pid_expeditor, const char *expeditor,
                                const char *text, int este_sistem) {
    unsigned long nr = camera->urmatorul_nr++;
    Mesaj *mesaj = &camera->mesaje[nr % MAX_MESAJE];
    mesaj->nr_ordine = nr;
    mesaj->pid_expeditor = pid_expeditor;
    mesaj->este_sistem = este_sistem;
    mesaj->timp = time(NULL);
    snprintf(mesaj->expeditor, sizeof(mesaj->expeditor), "%s", expeditor);
    snprintf(mesaj->text, sizeof(mesaj->text), "%s", text);

    notifica_toti_activii(semid, camera, loc_expeditor);
}

static void afiseaza_mesaj(const Mesaj *mesaj) {
    struct tm tm_buf;
    char ora_str[16] = "00:00:00";
    if (localtime_r(&mesaj->timp, &tm_buf) != NULL) {
        strftime(ora_str, sizeof(ora_str), "%H:%M:%S", &tm_buf);
    }

    if (mesaj->este_sistem) {
        printf("[%s] *** %s ***\n", ora_str, mesaj->text);
    } else {
        printf("[%s] %s: %s\n", ora_str, mesaj->expeditor, mesaj->text);
    }
    fflush(stdout);
}

static void bucla_cititor(CameraDiscutie *camera, int semid, int locul_meu,
                          pid_t pid_meu, unsigned long nr_start) {
    unsigned long urmatorul_de_citit = nr_start;

    while (1) {
        if (blocheaza_mutex_neintrerupt(semid) == -1) {
            break;
        }

        if (camera->urmatorul_nr > urmatorul_de_citit &&
            camera->urmatorul_nr - urmatorul_de_citit > MAX_MESAJE) {
            urmatorul_de_citit = camera->urmatorul_nr - MAX_MESAJE;
        }

        Mesaj lot[MAX_MESAJE];
        int cate = 0;
        while (urmatorul_de_citit < camera->urmatorul_nr && cate < MAX_MESAJE) {
            lot[cate++] = camera->mesaje[urmatorul_de_citit % MAX_MESAJE];
            urmatorul_de_citit++;
        }

        int inca_activ = camera->participanti[locul_meu].activ;
        deblocheaza_mutex(semid);

        for (int i = 0; i < cate; i++) {
            if (lot[i].pid_expeditor != pid_meu || lot[i].este_sistem) {
                afiseaza_mesaj(&lot[i]);
            }
        }

        if (!inca_activ) {
            break;
        }

        struct sembuf op_asteptare = {(unsigned short)SEM_NOTIFICA(locul_meu), -1, 0};
        while (semop(semid, &op_asteptare, 1) == -1) {
            if (errno == EINTR) {
                continue;
            }
            return;
        }
    }
}

static void afiseaza_participanti(CameraDiscutie *camera, int semid) {
    if (blocheaza_mutex(semid) == -1) {
        return;
    }

    printf("--- Participanti (%d) ---\n", camera->nr_participanti);
    for (int i = 0; i < MAX_PARTICIPANTI; i++) {
        if (camera->participanti[i].activ) {
            printf("  - %s (PID %d)\n", camera->participanti[i].nume,
                   (int)camera->participanti[i].pid);
        }
    }
    printf("-------------------------\n");
    fflush(stdout);

    deblocheaza_mutex(semid);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Utilizare: %s <nume_camera> [nume_utilizator]\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *nume_camera = argv[1];
    char nume_utilizator[LUNGIME_NUME];
    if (argc == 3 && argv[2][0] != '\0') {
        snprintf(nume_utilizator, sizeof(nume_utilizator), "%s", argv[2]);
    } else {
        const char *utilizator_env = getenv("USER");
        if (utilizator_env != NULL && utilizator_env[0] != '\0') {
            snprintf(nume_utilizator, sizeof(nume_utilizator), "%s_%d",
                     utilizator_env, (int)getpid());
        } else {
            snprintf(nume_utilizator, sizeof(nume_utilizator), "utilizator_%d",
                     (int)getpid());
        }
    }

    struct sigaction sa;
    sa.sa_handler = tratare_semnal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; /* Fara SA_RESTART ca fgets sa se deblocheze la SIGINT/SIGTERM */
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    char cale_cheie[LUNGIME_CALE];
    key_t cheie = obtine_cheie_camera(nume_camera, cale_cheie, sizeof(cale_cheie));
    if (cheie == (key_t)-1) {
        return EXIT_FAILURE;
    }

    /*
     * Creare sau deschidere vector de semafoare.
     * Creatorul primeste semafoarele initializate cu 0 de kernel, initializeaza
     * memoria partajata si abia apoi seteaza SEM_MUTEX = 1, astfel incat
     * participantii concurenti asteapta pana la terminarea initializarii.
     */
    int este_creator = 0;
    int semid = semget(cheie, NR_SEMAFOARE, IPC_CREAT | IPC_EXCL | 0666);
    if (semid != -1) {
        este_creator = 1;
    } else if (errno == EEXIST) {
        semid = semget(cheie, NR_SEMAFOARE, 0666);
        if (semid == -1) {
            perror("semget existent");
            return EXIT_FAILURE;
        }
    } else {
        perror("semget");
        return EXIT_FAILURE;
    }

    int shmid = shmget(cheie, sizeof(CameraDiscutie), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        if (este_creator) {
            semctl(semid, 0, IPC_RMID);
            unlink(cale_cheie);
        }
        return EXIT_FAILURE;
    }

    CameraDiscutie *camera = (CameraDiscutie *)shmat(shmid, NULL, 0);
    if (camera == (CameraDiscutie *)-1) {
        perror("shmat");
        if (este_creator) {
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
            unlink(cale_cheie);
        }
        return EXIT_FAILURE;
    }

    if (este_creator) {
        memset(camera, 0, sizeof(CameraDiscutie));
        union semun arg;
        arg.val = 1;
        if (semctl(semid, SEM_MUTEX, SETVAL, arg) == -1) {
            perror("semctl SETVAL mutex");
            shmdt(camera);
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
            unlink(cale_cheie);
            return EXIT_FAILURE;
        }
    }

    pid_t pid_meu = getpid();
    int locul_meu = -1;
    unsigned long nr_start = 0;

    if (blocheaza_mutex(semid) == -1) {
        perror("blocheaza_mutex intrare");
        shmdt(camera);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < MAX_PARTICIPANTI; i++) {
        if (!camera->participanti[i].activ) {
            locul_meu = i;
            break;
        }
    }

    if (locul_meu == -1) {
        deblocheaza_mutex(semid);
        fprintf(stderr, "Camera '%s' este plina (maxim %d participanti).\n",
                nume_camera, MAX_PARTICIPANTI);
        shmdt(camera);
        return EXIT_FAILURE;
    }

    camera->participanti[locul_meu].activ = 1;
    camera->participanti[locul_meu].pid = pid_meu;
    snprintf(camera->participanti[locul_meu].nume,
             sizeof(camera->participanti[locul_meu].nume), "%s", nume_utilizator);
    camera->nr_participanti++;

    /* Resetam semaforul de notificare al acestui loc inainte de a porni cititorul. */
    union semun arg_zero;
    arg_zero.val = 0;
    semctl(semid, SEM_NOTIFICA(locul_meu), SETVAL, arg_zero);

    /* Citim istoricul existent din buffer-ul circular. */
    if (camera->urmatorul_nr > MAX_MESAJE) {
        nr_start = camera->urmatorul_nr - MAX_MESAJE;
    } else {
        nr_start = 0;
    }

    char mesaj_sistem[LUNGIME_TEXT];
    snprintf(mesaj_sistem, sizeof(mesaj_sistem), "%s a intrat in camera", nume_utilizator);
    adauga_mesaj_blocat(camera, semid, locul_meu, pid_meu, "SISTEM", mesaj_sistem, 1);

    deblocheaza_mutex(semid);

    printf("Conectat la camera '%s' ca '%s'. Comenzi: /cine, /ajutor, /iesire.\n",
           nume_camera, nume_utilizator);
    fflush(stdout);

    pid_t pid_cititor = fork();
    if (pid_cititor == -1) {
        perror("fork");
        if (blocheaza_mutex_neintrerupt(semid) == 0) {
            camera->participanti[locul_meu].activ = 0;
            camera->nr_participanti--;
            if (camera->nr_participanti <= 0) {
                unlink(cale_cheie);
                shmctl(shmid, IPC_RMID, NULL);
                semctl(semid, 0, IPC_RMID);
            } else {
                deblocheaza_mutex(semid);
            }
        }
        shmdt(camera);
        return EXIT_FAILURE;
    }

    if (pid_cititor == 0) {
        /* Procesul copil (cititor) ignora SIGINT/SIGTERM si iese cand parintele il marcheaza inactiv. */
        signal(SIGINT, SIG_IGN);
        signal(SIGTERM, SIG_IGN);
        bucla_cititor(camera, semid, locul_meu, pid_meu, nr_start);
        shmdt(camera);
        _exit(EXIT_SUCCESS);
    }

    /* Bucla scriitor (parinte) */
    char linie[LUNGIME_TEXT];
    while (g_ruleaza) {
        if (fgets(linie, sizeof(linie), stdin) == NULL) {
            if (ferror(stdin) && errno == EINTR) {
                clearerr(stdin);
                continue;
            }
            break; /* EOF */
        }

        size_t lungime = strlen(linie);
        while (lungime > 0 && (linie[lungime - 1] == '\n' || linie[lungime - 1] == '\r')) {
            linie[--lungime] = '\0';
        }
        if (lungime == 0) {
            continue;
        }

        if (strcmp(linie, "/iesire") == 0 || strcmp(linie, "/quit") == 0) {
            break;
        }
        if (strcmp(linie, "/cine") == 0) {
            afiseaza_participanti(camera, semid);
            continue;
        }
        if (strcmp(linie, "/ajutor") == 0) {
            printf("Comenzi: /cine (lista participanti), /iesire (parasire camera), /ajutor\n");
            fflush(stdout);
            continue;
        }

        if (blocheaza_mutex(semid) == -1) {
            if (!g_ruleaza) {
                break;
            }
            perror("blocheaza_mutex trimitere");
            break;
        }
        adauga_mesaj_blocat(camera, semid, locul_meu, pid_meu, nume_utilizator, linie, 0);
        deblocheaza_mutex(semid);
    }

    /* Faza 1 curatare: oprim procesul cititor */
    if (blocheaza_mutex_neintrerupt(semid) == 0) {
        camera->participanti[locul_meu].activ = 0;
        notifica_loc(semid, locul_meu);
        deblocheaza_mutex(semid);
    }

    while (waitpid(pid_cititor, NULL, 0) == -1 && errno == EINTR) {
    }

    /* Faza 2 curatare: anuntam plecarea si stergem resursele IPC daca suntem ultimul participant */
    if (blocheaza_mutex_neintrerupt(semid) == 0) {
        camera->nr_participanti--;
        if (camera->nr_participanti <= 0) {
            unlink(cale_cheie);
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
        } else {
            snprintf(mesaj_sistem, sizeof(mesaj_sistem), "%s a parasit camera", nume_utilizator);
            adauga_mesaj_blocat(camera, semid, locul_meu, pid_meu, "SISTEM", mesaj_sistem, 1);
            deblocheaza_mutex(semid);
        }
    }

    shmdt(camera);
    printf("Deconectat din camera '%s'.\n", nume_camera);
    return EXIT_SUCCESS;
}
