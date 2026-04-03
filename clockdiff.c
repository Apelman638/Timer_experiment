#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#define DAY 60*60*24
#define HOUR 60*60
#define MIN 60

/*
this is done to prove that the wait time is not good for timers. 

t1
19 sec delay per hour
10 min delay per day 
control and test the same for minute

t2
30 sec delay per hour
10 min delay per day 
control and test the same for minute
*/

void junk() { // this is to use up time in the thread
    static int hour = 0, min = 0, sec = 0, day = 0;
    printf("\r%02d : %02d : %02d\n", hour, min , sec);
    fflush(stdout);
    sec++;
    if (sec == 60) {
        min++;
        sec = 0;
    }
    if (min == 60) {
        hour++;
        min = 0;
    }
}

void test() {
    int sec = 0;
    while(sec < MIN) {
        junk(); 
        usleep(1000); // seconds are faster so i dont actually have to wait
        sec++;
    }
    printf("\n\033[31mdone test\033[0m\n\n"); 
}

void *control(void* arg) {
    int sec = 0;
    while(sec < MIN) {
        usleep(1000);
        sec++;
    }
    printf("\n\033[31mdone control\033[0m\n\n"); 
    return NULL;
}

int main() {
    pthread_t cont; 
    pthread_create(&cont, NULL, control, NULL); 
    test();
    pthread_join(cont, NULL);
    return EXIT_SUCCESS;
}