#include "life.h"
#include <pthread.h>
#include <semaphore.h>

LifeBoard *State;
LifeBoard* next_state;
int Steps;
int num_of_threads;

int flag = 0;
int end_flag; //use an endflag to avoid calculate repeatedly
int cnt_of_finished_threads = 0;

pthread_cond_t empty = PTHREAD_COND_INITIALIZER;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


//define a struct to pass args
typedef struct {
    int id; //from 0 to threads - 1
    int start_row;
    int end_row;
} ThreadData;

void *calculate_next_generation(void* arg) {
    ThreadData *data = (ThreadData *)arg;
    //every thread calculate steps iteration
    for(int step = 0; step < Steps; step++){

        //fprintf(stderr, "TID: %d, %d step calculate \n", data->id, step);
        if(end_flag) return NULL;

        for (int y = data->start_row; y < data->end_row; y++) {
            for (int x = 1; x < State->width - 1; x++) {
                int live_neighbors = count_live_neighbors(State, x, y);
                LifeCell current_cell = at(State, x, y);
                LifeCell new_cell = (live_neighbors == 3) || (live_neighbors == 4 && current_cell == 1) ? 1 : 0;
                set_at(next_state, x, y, new_cell);
            }
        }

        pthread_mutex_lock(&lock);
        cnt_of_finished_threads++; // record finished cnt
        if(cnt_of_finished_threads == num_of_threads){
            cnt_of_finished_threads = 0;
            flag++; //raise a flag to continue next step
            swap(State, next_state);
            if(step % 200 == 0 //don't check in every step
                && is_equal(State, next_state)){ //nothing changed
                end_flag = 1; //tell all threads to end calculation
            }
            pthread_cond_broadcast(&empty); // wake up other threads by the last
        }
        while(step == flag){
            pthread_cond_wait(&empty, &lock);
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}


void simulate_life_parallel(int threads, LifeBoard *state, int steps) {
    if (steps == 0) return;

    threads++; //we can use (threads + 1) threads to calculate

    //prepare global variables
    Steps = steps;

    State = state;

    num_of_threads = threads;

    next_state = create_life_board(state->width, state->height);

    if (next_state == NULL) {
        fprintf(stderr, "Failed to allocate memory for next state.\n");
        return;
    }

    cnt_of_finished_threads = 0;

    //prepare locks & conds
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&empty, NULL);

    //prepare threads
    pthread_t *Threads = malloc(threads * sizeof(pthread_t));
    ThreadData *thread_data = malloc(threads * sizeof(ThreadData));
    int rows_per_thread = state->height / threads;

    for (int t = 0; t < threads; t++) {
        int start_row = (t == 0) ? 1 : t * rows_per_thread;
        int end_row = (t == threads - 1) ? (state->height - 1) : (t + 1) * rows_per_thread;

        thread_data[t].start_row = start_row;
        thread_data[t].end_row = end_row;
        thread_data[t].id = t;

        pthread_create(&Threads[t], NULL, calculate_next_generation, &thread_data[t]);
    }


    // wait for all threads
    for (int t = 0; t < threads; t++) {
        pthread_join(Threads[t], NULL);
    }

    // free resources
    free(Threads);
    free(thread_data);
    pthread_cond_destroy(&empty);
    pthread_mutex_destroy(&lock);
    destroy_life_board(next_state);
}
