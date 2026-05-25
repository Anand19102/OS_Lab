#include <stdio.h>
#include <limits.h>

struct Process {
    int pid, at, bt;
};

void copyBT(int dest[], int src[], int n) {
    for(int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

float SRTF(struct Process p[], int n, int originalBT[]) {
    int remainingBT[n], completed[n];
    int tat[n], wt[n];
    int time = 0, completedCount = 0;

    copyBT(remainingBT, originalBT, n);

    for(int i = 0; i < n; i++) {
        completed[i] = 0;
    }

    while(completedCount < n) {
        int idx = -1;
        int minBT = INT_MAX;

        for(int i = 0; i < n; i++) {
            if(!completed[i] && p[i].at <= time && remainingBT[i] < minBT && remainingBT[i] > 0) {
                minBT = remainingBT[i];
                idx = i;
            }
        }

        if(idx == -1) {
            time++;
            continue;
        }

        remainingBT[idx]--;
        time++;

        if(remainingBT[idx] == 0) {
            completed[idx] = 1;
            completedCount++;
            
            tat[idx] = time - p[idx].at;
            wt[idx] = tat[idx] - originalBT[idx];
        }
    }

    float totalWT = 0;
    for(int i = 0; i < n; i++) {
        totalWT += wt[i];
    }

    return totalWT / n;
}

int main() {
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    int originalBT[n];

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Arrival Time of P%d: ", i + 1);
        scanf("%d", &p[i].at);
        printf("Enter Burst Time of P%d: ", i + 1);
        scanf("%d", &p[i].bt);
        
        originalBT[i] = p[i].bt;
    }

    float srtfWT = SRTF(p, n, originalBT);

    printf("\n=========== Average Waiting Time ===========\n");
    printf(" SRTF : %.2f\n", srtfWT);
    printf("============================================\n");

    return 0;
}