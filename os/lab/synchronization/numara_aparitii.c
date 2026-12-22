// Rezolvarea problemei 2 din sectiunea de sincronizare

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define PRAG_IMPARTIRE 1

typedef struct ArgumenteThread {
  int* vector;
  int stanga;
  int dreapta;
  int numar_cautat;
} ArgumenteThread;

int numar_total_aparitii = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int citeste_intreg(const char* sir, int* rezultat) {
  // Folosim caracterul extra pentru a verifica ca sirul contine doar un numar intreg si nimic altceva.
  // ex: "123" -> 123, "123abc" -> eroare
  char caracter_extra;
  return sscanf(sir, "%d%c", rezultat, &caracter_extra) == 1;
}

void* numara_aparitii_recursiv(void* argumente) {
  ArgumenteThread* argumente_thread = (ArgumenteThread*)argumente;
  int* vector = argumente_thread->vector;
  int stanga = argumente_thread->stanga;
  int dreapta = argumente_thread->dreapta;
  int numar_cautat = argumente_thread->numar_cautat;

  if (dreapta - stanga < PRAG_IMPARTIRE) {
    int contor = 0;
    for (int i = stanga; i <= dreapta; i++) {
      if (vector[i] == numar_cautat) {
        contor++;
      }
    }
    if (contor > 0) {
      pthread_mutex_lock(&mutex);
      numar_total_aparitii += contor;
      pthread_mutex_unlock(&mutex);
    }
    return NULL;
  }

  int mijloc = stanga + (dreapta - stanga) / 2;
  pthread_t thread_stanga, thread_dreapta;
  ArgumenteThread argumente_stanga = {vector, stanga, mijloc, numar_cautat};
  ArgumenteThread argumente_dreapta = {vector, mijloc + 1, dreapta, numar_cautat};

  if (pthread_create(&thread_stanga, NULL, numara_aparitii_recursiv, &argumente_stanga) != 0) {
    fprintf(stderr, "Eroare la crearea thread-ului pentru jumatatea stanga\n");
    exit(EXIT_FAILURE);
  }

  if (pthread_create(&thread_dreapta, NULL, numara_aparitii_recursiv, &argumente_dreapta) != 0) {
    fprintf(stderr, "Eroare la crearea thread-ului pentru jumatatea dreapta\n");
    pthread_join(thread_stanga, NULL);
    exit(EXIT_FAILURE);
  }

  if (pthread_join(thread_stanga, NULL) != 0) {
    fprintf(stderr, "Eroare la asteptarea thread-ului pentru jumatatea stanga\n");
    exit(EXIT_FAILURE);
  }

  if (pthread_join(thread_dreapta, NULL) != 0) {
    fprintf(stderr, "Eroare la asteptarea thread-ului pentru jumatatea dreapta\n");
    exit(EXIT_FAILURE);
  }

  return NULL;
}

void numara_aparitii(int* vector, int lungime_vector, int numar_cautat) {
  if (lungime_vector <= 0) {
    return;
  }

  ArgumenteThread argumente = {vector, 0, lungime_vector - 1, numar_cautat};
  numara_aparitii_recursiv(&argumente);
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Mod de utilizare: %s <numar_cautat> [<elemente_vector...>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  int numar_cautat;
  if (!citeste_intreg(argv[1], &numar_cautat)) {
    fprintf(stderr, "Eroare: <numar_cautat> trebuie sa fie un numar intreg\n");
    return EXIT_FAILURE;
  }

  if (argc == 2) {
    // Se da doar numarul de gasit la linia de comanda
    // Folosim un vector predefinit pentru testare rapida
    int vector[] = {22, 55, 28, 53, 23, 97, 17, 55, 1, 37, 41, 77, 93, 86, 55, 59, 25, 58, 27, 99};
    int lungime_vector = sizeof(vector) / sizeof(int);
    numara_aparitii(vector, lungime_vector, numar_cautat);
  } else {
    int lungime_vector = argc - 2;
    int* vector = malloc((size_t)lungime_vector * sizeof(int));
    if (vector == NULL) {
      fprintf(stderr, "Eroare la alocarea memoriei pentru vector\n");
      return EXIT_FAILURE;
    }

    for (int i = 0; i < lungime_vector; i++) {
      if (!citeste_intreg(argv[i + 2], &vector[i])) {
        fprintf(stderr, "Eroare: elementul cu indexul %d din vector nu este un numar intreg\n", i);
        free(vector);
        return EXIT_FAILURE;
      }
    }

    numara_aparitii(vector, lungime_vector, numar_cautat);
    free(vector);
  }

  printf("Au fost gasite %d aparitii\n", numar_total_aparitii);
  pthread_mutex_destroy(&mutex);
  return EXIT_SUCCESS;
}
