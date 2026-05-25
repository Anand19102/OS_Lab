#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int N; 

sem_t room;
sem_t mutex;
sem_t *chopstick; 

void* philosopher(void* num) {
    int id = *(int*)num;

    while (1) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);

        sem_wait(&room); 

        sem_wait(&chopstick[id]); 
        sem_wait(&chopstick[(id + 1) % N]); 

        sem_wait(&mutex);
        printf("Philosopher %d is eating\n", id);
        sem_post(&mutex);

        sleep(2);

        sem_post(&chopstick[id]);
        sem_post(&chopstick[(id + 1) % N]);

        sem_post(&room); 
    }
}

int main() {
    printf("Enter number of philosophers: ");
    scanf("%d", &N);

    pthread_t tid[N];
    int phil[N];
    sem_t local_chopstick[N]; 
    
    chopstick = local_chopstick; 

    sem_init(&room, 0, N - 1); 
    sem_init(&mutex, 0, 1);

    for (int i = 0; i < N; i++) {
        sem_init(&chopstick[i], 0, 1);
    }

    for (int i = 0; i < N; i++) {
        phil[i] = i;
        pthread_create(&tid[i], NULL, philosopher, &phil[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(tid[i], NULL);
    }

    return 0;
}