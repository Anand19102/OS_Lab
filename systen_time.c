#include <stdio.h>
#include <time.h>

int main() {
    time_t now;
    time(&now);
    printf("Current system time: %s", ctime(&now));
    
    // CRITICAL EXAM HACK: Add this to make it work!
    for (long i = 0; i < 1000000000; i++); 
    
    return 0;
}