 #include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <time.h>
#include <sys/resource.h>

#define MAX_THREADS 10

FILE *file;
sem_t sem;
int compteur = 0;

// ✅ Fonction thread
void *thread_function(void *arg) {
    char line[100];

    while (1) {
        sem_wait(&sem); // 🔒 lock

        if (fgets(line, sizeof(line), file) == NULL) {
            sem_post(&sem);
            break;
        }

        compteur++;
        // ✅ tu peux commenter si trop de logs
        // printf("   [PID %d] Thread lit: %s", getpid(), line);

        sem_post(&sem); // 🔓 unlock
    }

    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc < 4) {
        printf("Usage: %s file.txt nb_process nb_threads\n", argv[0]);
        return 1;
    }

    int nb_process = atoi(argv[2]);
    int nb_threads = atoi(argv[3]);

    clock_t start, end;
    start = clock();

    int pipefd[2];
    pipe(pipefd);

    sem_init(&sem, 0, 1);

    for (int i = 0; i < nb_process; i++) {

        pid_t pid = fork();

        if (pid == 0) {
            // ✅ ENFANT
            close(pipefd[0]);

            file = fopen(argv[1], "r");
            if (file == NULL) {
                printf("Erreur ouverture fichier\n");
                exit(1);
            }

            compteur = 0;

            pthread_t threads[MAX_THREADS];

            for (int j = 0; j < nb_threads; j++) {
                pthread_create(&threads[j], NULL, thread_function, NULL);
            }

            for (int j = 0; j < nb_threads; j++) {
                pthread_join(threads[j], NULL);
            }

            printf("[PID %d] lignes lues = %d\n", getpid(), compteur);

            write(pipefd[1], &compteur, sizeof(int));

            fclose(file);
            close(pipefd[1]);

            exit(0);
        }
    }

    // ✅ PARENT
    close(pipefd[1]);

    int total = 0, temp;

    for (int i = 0; i < nb_process; i++) {
        read(pipefd[0], &temp, sizeof(int));
        total += temp;
    }

    for (int i = 0; i < nb_process; i++) {
        wait(NULL);
    }

    end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    // ✅ CPU usage
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    double cpu_time = usage.ru_utime.tv_sec +
                      usage.ru_utime.tv_usec / 1000000.0;

    // ✅ Affichage final
    printf("\n✅ TOTAL FINAL: %d\n", total);
    printf("⏱ Temps execution: %f sec\n", time_taken);
    printf("💻 CPU utilisé: %f sec\n", cpu_time);

    // ✅ Diagramme CPU
    int bars = (int)(cpu_time * 1000000);

    if (bars > 50) bars = 50;
    if (bars <= 0) bars = 1;

    printf("📊 Diagramme CPU: ");
    for (int i = 0; i < bars; i++) {
        printf("|");
    }
    printf("\n");

    sem_destroy(&sem);
    close(pipefd[0]);

    return 0;
}