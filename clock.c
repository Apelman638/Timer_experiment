#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    int hour, min, sec, day;
    hour = min = sec = 0;
    while(1) {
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
        if (hour == 24) {
            day++;
            hour = 0;
        }
        usleep(1000000);
    }
    return 0;

}