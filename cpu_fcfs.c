#include <stdio.h>

struct Process {
    int pid, at, bt;
};

float FCFS(struct Process p[], int n) {
    int ct[n], tat[n], wt[n];
    int time = 0;
    
    for(int i = 0; i < n; i++) {
        if (time < p[i].at) {
            time = p[i].at;
        }
        
        time += p[i].bt;
        ct[i] = time;

        tat[i] = ct[i] - p[i].at;
        wt[i] = tat[i] - p[i].bt;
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

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Arrival Time of P%d: ", i + 1);
        scanf("%d", &p[i].at);
        printf("Enter Burst Time of P%d: ", i + 1);
        scanf("%d", &p[i].bt);
    }

    float fcfsWT = FCFS(p, n);

    printf("\nAverage Waiting Time\n");
    printf(" FCFS : %.2f\n", fcfsWT);

    return 0;
}