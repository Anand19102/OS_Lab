#include <stdio.h>

struct Process {
    int pid;
    int at;
    int bt;
    int remaining_bt;
    int ct, tat, wt;
};

float RR(struct Process p[], int n, int quantum) {
    int time = 0, processesLeft = n;

    while(processesLeft > 0) {
        for(int i = 0; i < n; i++) {
            if(p[i].at <= time && p[i].remaining_bt > 0) {
                
                int exec = (p[i].remaining_bt > quantum) ? quantum : p[i].remaining_bt;

                p[i].remaining_bt -= exec;
                time += exec;

                if(p[i].remaining_bt == 0) {
                    processesLeft--;
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                }
            } 
            else if(p[i].at > time) {
                time++;
                i--; 
            }
        }
    }

    float totalWT = 0;
    for(int i = 0; i < n; i++) {
        totalWT += p[i].wt;
    }

    return totalWT / n;
}

int main() {
    int n, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Arrival Time of P%d: ", i + 1);
        scanf("%d", &p[i].at);
        printf("Enter Burst Time of P%d: ", i + 1);
        scanf("%d", &p[i].bt);

        p[i].remaining_bt = p[i].bt; 
    }

    printf("\nEnter Time Quantum for Round Robin: ");
    scanf("%d", &quantum);

    float rrWT = RR(p, n, quantum);

    printf("\nRound Robin Scheduling Result (Q = %d):\n", quantum);
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage Waiting Time = %.2f\n", rrWT);

    return 0;
}