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

int findFrameIndex(int frames[], int num_frames, int page) {
    for (int i = 0; i < num_frames; i++) {
        if (frames[i] == page) {
            return i;
        }
    }
    return -1;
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

void simulateLRU(int pages[], int n, int num_frames) {
    int frames[MAX_FRAMES];
    int recent[MAX_FRAMES];
    int hits = 0, misses = 0, time = 0;

    for (int i = 0; i < num_frames; i++) {
        frames[i] = -1;
        recent[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        time++;
        int pos = findFrameIndex(frames, num_frames, pages[i]);

        if (pos != -1) {
            hits++;
            recent[pos] = time;
        } else {
            int lru_index = 0;
            
            for (int j = 1; j < num_frames; j++) {
                if (recent[j] < recent[lru_index]) {
                    lru_index = j;
                }
            }

            frames[lru_index] = pages[i];
            recent[lru_index] = time;
            misses++;
        }
    }

    printf("\nAlgorithm: LRU\n");
    printf("Total Hits = %d\n", hits);
    printf("Total Misses (Page Faults) = %d\n", misses);
}

void simulateOptimal(int pages[], int n, int num_frames) {
    int frames[MAX_FRAMES];
    int hits = 0, misses = 0;

    for (int i = 0; i < num_frames; i++) {
        frames[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        if (isPageInFrames(frames, num_frames, pages[i])) {
            hits++;
        } else {
            int empty_found = 0;
            
            for (int j = 0; j < num_frames; j++) {
                if (frames[j] == -1) {
                    frames[j] = pages[i];
                    empty_found = 1;
                    break;
                }
            }

            if (!empty_found) {
                int farthest_index = -1;
                int victim_frame = -1;

                for (int j = 0; j < num_frames; j++) {
                    int next_use = -1;

                    for (int k = i + 1; k < n; k++) {
                        if (frames[j] == pages[k]) {
                            next_use = k;
                            break;
                        }
                    }

                    if (next_use == -1) {
                        victim_frame = j;
                        break; 
                    }

                    if (next_use > farthest_index) {
                        farthest_index = next_use;
                        victim_frame = j;
                    }
                }
                frames[victim_frame] = pages[i];
            }
            misses++;
        }
    }

    printf("\nAlgorithm: Optimal\n");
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
    simulateLRU(pages, n, num_frames);
    simulateOptimal(pages, n, num_frames);

    return 0;
}