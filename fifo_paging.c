#include <stdio.h>
#include <stdlib.h>

#define MAX_FRAMES 10
#define MAX_PAGES 50

int isPageInFrames(int frames[], int num_frames, int page) {
    for (int i = 0; i < num_frames; i++) {
        if (frames[i] == page) {
            return 1;
        }
    }
    return 0;
}

void simulateFIFO(int pages[], int n, int num_frames) {
    int frames[MAX_FRAMES];
    int pointer = 0;
    int hits = 0, misses = 0;

    for (int i = 0; i < num_frames; i++) {
        frames[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        if (isPageInFrames(frames, num_frames, pages[i])) {
            hits++;
        } else {
            frames[pointer] = pages[i];
            pointer = (pointer + 1) % num_frames;
            misses++;
        }
    }

    printf("\nAlgorithm: FIFO\n");
    printf("Total Hits = %d\n", hits);
    printf("Total Misses (Page Faults) = %d\n", misses);
}

int main() {
    int pages[MAX_PAGES];
    int n, num_frames;

    printf("Enter number of page frames (1 to 7): ");
    scanf("%d", &num_frames);

    printf("Enter length of reference string: ");
    scanf("%d", &n);

    printf("Enter the reference string (space separated): ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    simulateFIFO(pages, n, num_frames);

    return 0;
}