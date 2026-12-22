// Rezolvarea problemei 1 din sectiunea procese si thread-uri 

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_DEPTH 512

typedef struct Comanda Comanda;

// Exact unul dintre campurile cuvant si comanda este nenul.
typedef struct {
    char *cuvant;
    Comanda *comanda;
} Argument;

/* Structura pentru stocarea unei comenzi, care poate avea argumente si subcomenzi.
   ex: echo hello world (ls -l):
   Comanda{
       args: [
           Argument{cuvant: "echo", comanda: NULL},
           Argument{cuvant: "hello", comanda: NULL},
           Argument{cuvant: "world", comanda: NULL},
           Argument{cuvant: NULL, comanda: Comanda{
               args: [
                   Argument{cuvant: "ls", comanda: NULL},
                   Argument{cuvant: "-l", comanda: NULL}
               ],
                nr_args: 2,
                cap_args: 8
           }}
       ],
       nr_args: 4,
       cap_args: 8
   } 
*/
struct Comanda {
    Argument *args;
    size_t nr_args;
    size_t cap_args;
};

// Stuctura pentru crearea unui string redimensionat dinamic.
typedef struct {
    char *data;
    size_t len;
    size_t cap;
} StrBuf;

int sb_append(StrBuf *sb, const char *src, size_t n, int fara_newline) {
    // Redimensioneaza bufferul daca este necesar
    if (sb->len + n + 1 > sb->cap) {
        size_t cap = (sb->cap == 0) ? 256 : sb->cap;
        while (sb->len + n + 1 > cap) {
            cap *= 2;
        }
        char *nou = realloc(sb->data, cap);
        if (nou == NULL) {
            perror("realloc");
            return -1;
        }
        sb->data = nou;
        sb->cap = cap;
    }

    // Eliminam newline-urile daca fara_newline este setat
    for (size_t i = 0; i < n; i++) {
        if (fara_newline && src[i] == '\n') continue;
        sb->data[sb->len++] = src[i];
    }
    sb->data[sb->len] = '\0';
    return 0;
}

// Elibereaza memoria alocata pentru o comanda si toate subcomenzile sale.
void elibereaza_comanda(Comanda *cmd) {
    if (cmd == NULL) {
        return;
    }
    for (size_t i = 0; i < cmd->nr_args; i++) {
        free(cmd->args[i].cuvant);
        elibereaza_comanda(cmd->args[i].comanda);
    }
    free(cmd->args);
    free(cmd);
}

Comanda *eroare_sintaxa(Comanda *cmd, const char *mesaj) {
    fprintf(stderr, "Eroare de sintaxa: %s\n", mesaj);
    elibereaza_comanda(cmd);
    return NULL;
}

int adauga_argument(Comanda *cmd, char *cuvant, Comanda *subcmd) {
    // Redimensioneaza vectorul de argumente daca este necesar
    if (cmd->nr_args == cmd->cap_args) {
        size_t cap = (cmd->cap_args == 0) ? 8 : cmd->cap_args * 2;
        Argument *nou = realloc(cmd->args, cap * sizeof(Argument));
        if (nou == NULL) {
            perror("realloc");
            return -1;
        }
        cmd->args = nou;
        cmd->cap_args = cap;
    }
    // Adauga argumentul la comanda
    cmd->args[cmd->nr_args].cuvant = cuvant;
    cmd->args[cmd->nr_args].comanda = subcmd;
    cmd->nr_args++;
    return 0;
}

void sari_spatii(const char **p) {
    while (**p != '\0' && isspace((unsigned char)**p)) {
        (*p)++;
    }
}

char *citeste_cuvant(const char **p) {
    const char *start = *p;

    // Cuvintele nu pot contine spatii sau paranteze.
    while (**p != '\0' && !isspace((unsigned char)**p) && **p != '(' && **p != ')') {
        (*p)++;
    }
    // '(' lipit de cuvant este eroare; 
    // ')' este validat in parseaza_comanda (ex: "(pwd)").
    if (**p == '(') {
        fprintf(stderr, "Eroare de sintaxa: cuvintele nu pot contine '(' sau ')'.\n");
        return NULL;
    }

    // Alocam memorie pentru cuvant si copiem continutul.
    size_t len = (size_t)(*p - start);
    char *cuvant = malloc(len + 1);
    if (cuvant == NULL) {
        perror("malloc");
        return NULL;
    }
    strncpy(cuvant, start, len);
    cuvant[len] = '\0';
    return cuvant;
}

// Parseaza recursiv o comanda; adancime == 0 pentru linia principala, > 0 in interiorul '(...)'.
Comanda *parseaza_comanda(const char **p, int adancime) {
    // Verifica adancimea de imbricare a parantezelor pentru prevenirea stack overflow-ului.
    if (adancime > MAX_DEPTH) {
        return eroare_sintaxa(NULL, "imbricare prea adanca a parantezelor.");
    }

    sari_spatii(p);

    if (**p == '\0' || **p == ')') {
        return eroare_sintaxa(NULL, "se astepta un nume de comanda.");
    }
    if (**p == '(') {
        return eroare_sintaxa(NULL, "numele comenzii nu poate incepe cu '('.");
    }

    Comanda *cmd = calloc(1, sizeof(Comanda));
    if (cmd == NULL) {
        perror("calloc");
        return NULL;
    }

    char *nume = citeste_cuvant(p);
    if (nume == NULL || adauga_argument(cmd, nume, NULL) == -1) {
        free(nume);
        elibereaza_comanda(cmd);
        return NULL;
    }

    while (1) {
        sari_spatii(p);

        if (**p == '\0') {
            if (adancime > 0) {
                return eroare_sintaxa(cmd, "paranteza '(' neinchisa.");
            }
            return cmd;
        }

        if (**p == ')') {
            if (adancime == 0) {
                return eroare_sintaxa(cmd, "paranteza ')' fara '(' corespunzatoare.");
            }
            (*p)++;
            // Respinge token-uri lipite dupa ')' (ex: "(pwd)abc"), dar permite "))".
            if (**p != '\0' && !isspace((unsigned char)**p) && **p != ')') {
                return eroare_sintaxa(cmd, "lipseste spatiu dupa ')'.");
            }
            return cmd;
        }

        char *cuvant = NULL;
        Comanda *subcmd = NULL;
        if (**p == '(') {
            (*p)++;
            subcmd = parseaza_comanda(p, adancime + 1);
            if (subcmd == NULL) {
                elibereaza_comanda(cmd);
                return NULL;
            }
        } else {
            cuvant = citeste_cuvant(p);
            if (cuvant == NULL) {
                elibereaza_comanda(cmd);
                return NULL;
            }
        }

        if (adauga_argument(cmd, cuvant, subcmd) == -1) {
            free(cuvant);
            elibereaza_comanda(subcmd);
            elibereaza_comanda(cmd);
            return NULL;
        }
    }
}

int citeste_pipe_fara_newline(int fd, char **output_out) {
    StrBuf sb = {NULL, 0, 0};
    // Asigura un string valid "" chiar daca subcomanda nu scrie nimic.
    if (sb_append(&sb, "", 0, 0) == -1) {
        return -1;
    }

    char chunk[4096];
    while (1) {
        ssize_t n = read(fd, chunk, sizeof(chunk));
        if (n < 0) {
            perror("read");
            free(sb.data);
            return -1;
        }
        if (n == 0) {
            // Returnam rezultatul citit, fara newline-uri.
            *output_out = sb.data;
            return 0;
        }
        if (sb_append(&sb, chunk, (size_t)n, 1) == -1) {
            free(sb.data);
            return -1;
        }
    }
}

int asteapta_copil(pid_t pid) {
    if (waitpid(pid, NULL, 0) < 0) {
        perror("waitpid");
        return -1;
    }
    return 0;
}

// Ruleaza comanda; daca output_out == NULL scrie direct la stdout (fara pipe), altfel ii captureaza stdout-ul.
int ruleaza_proces(char **argv, char **output_out) {
    int pipe_fd[2] = {-1, -1};
    if (output_out != NULL && pipe(pipe_fd) == -1) {
        perror("pipe");
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        if (output_out != NULL) {
            close(pipe_fd[0]);
            close(pipe_fd[1]);
        }
        return -1;
    }

    if (pid == 0) {
        if (output_out != NULL) {
            close(pipe_fd[0]);
            if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
                perror("dup2");
                close(pipe_fd[1]);
                _exit(127);
            }
            close(pipe_fd[1]);
        }
        execvp(argv[0], argv);
        perror(argv[0]);
        _exit(127);
    }

    if (output_out == NULL) {
        return asteapta_copil(pid);
    }

    close(pipe_fd[1]);
    int res_read = citeste_pipe_fara_newline(pipe_fd[0], output_out);
    close(pipe_fd[0]);
    int res_wait = asteapta_copil(pid);

    if (res_read == -1 || res_wait == -1) {
        if (res_read == 0) {
            free(*output_out);
            *output_out = NULL;
        }
        return -1;
    }
    return 0;
}

void elibereaza_argv(char **argv) {
    for (size_t i = 0; argv[i] != NULL; i++) {
        free(argv[i]);
    }
    free(argv);
}

int executa_comanda(const Comanda *cmd, char **output_out) {
    char **argv = calloc(cmd->nr_args + 1, sizeof(char *));
    if (argv == NULL) {
        perror("calloc");
        return -1;
    }

    // Construim vectorul de argumente pentru execvp. Daca un argument este o subcomanda, il executam recursiv si folosim rezultatul ca argument.
    size_t argc = 0;
    for (size_t i = 0; i < cmd->nr_args; i++) {
        char *arg = NULL;
        if (cmd->args[i].comanda != NULL) {
            if (executa_comanda(cmd->args[i].comanda, &arg) == -1) {
                elibereaza_argv(argv);
                return -1;
            }
        } else {
            arg = strdup(cmd->args[i].cuvant);
            if (arg == NULL) {
                perror("strdup");
                elibereaza_argv(argv);
                return -1;
            }
        }

        // Daca arg[0] este '\0', inseamna ca subcomanda nu a produs niciun output, deci nu adaugam nimic.
        if (arg[0] != '\0') {
            argv[argc++] = arg;
        } else {
            free(arg);
        }
    }

    int res_rul = ruleaza_proces(argv, output_out);
    elibereaza_argv(argv);
    return res_rul;
}

// Citeste o linie de lungime arbitrara din stdin. Returneaza 1 (linie citita), 0 (EOF), -1 (eroare).
int citeste_linie(char **linie_out) {
    StrBuf sb = {NULL, 0, 0};
    char chunk[1024];

    while (fgets(chunk, sizeof(chunk), stdin) != NULL) {
        size_t n = strlen(chunk);
        if (sb_append(&sb, chunk, n, 0) == -1) {
            free(sb.data);
            return -1;
        }
        if (n > 0 && chunk[n - 1] == '\n') {
            break;
        }
    }

    if (sb.len == 0) {
        free(sb.data);
        if (ferror(stdin)) {
            perror("fgets");
            return -1;
        }
        return 0;
    }

    *linie_out = sb.data;
    return 1;
}

int main(void) {
    while (1) {
        printf("> ");
        fflush(stdout);

        char *linie = NULL;
        if (citeste_linie(&linie) <= 0) {
            break;
        }

        const char *p = linie;
        sari_spatii(&p);
        if (*p == '\0') {
            free(linie);
            continue;
        }

        Comanda *cmd = parseaza_comanda(&p, 0);
        free(linie);
        if (cmd == NULL) {
            continue;
        }

        if (strcmp(cmd->args[0].cuvant, "exit") == 0) {
            elibereaza_comanda(cmd);
            break;
        }

        executa_comanda(cmd, NULL);
        elibereaza_comanda(cmd);
    }

    return EXIT_SUCCESS;
}
