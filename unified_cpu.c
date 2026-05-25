#include <stdio.h>
#include <limits.h>

struct Process {
    int pid;
    int at;
    int bt;
    int priority;
    int remaining_bt;
    int ct, tat, wt;
    int completed;
};

// --- UPGRADE 1: Sort by Arrival Time ---
void sortByArrival(struct Process p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].at > p[j + 1].at) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

// --- UPGRADE 2: State Reset ---
void resetProcesses(struct Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].remaining_bt = p[i].bt;
        p[i].completed = 0;
        p[i].ct = 0;
        p[i].tat = 0;
        p[i].wt = 0;
    }
}

// Helper function to print the table cleanly
void printTable(struct Process p[], int n, const char* algoName, float awt) {
    printf("\n=== %s Scheduling ===\n", algoName);
    printf("PID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].priority,
               p[i].ct, p[i].tat, p[i].wt);
    }
    printf("Average Waiting Time: %.2f\n", awt);
}

// ----------------------------------------
// 1. First-Come, First-Served (FCFS)
// ----------------------------------------
float FCFS(struct Process p[], int n) {
    int time = 0;
    float totalWT = 0;

    for (int i = 0; i < n; i++) {
        if (time < p[i].at) {
            time = p[i].at;
        }
        
        time += p[i].bt;
        
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        p[i].completed = 1;
        
        totalWT += p[i].wt;
    }
    return totalWT / n;
}

// ----------------------------------------
// 2. Shortest Remaining Time First (SRTF)
// ----------------------------------------
float SRTF(struct Process p[], int n) {
    int time = 0, completedCount = 0;
    float totalWT = 0;

    while (completedCount < n) {
        int idx = -1, minBT = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].at <= time && p[i].remaining_bt < minBT && p[i].remaining_bt > 0) {
                minBT = p[i].remaining_bt;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        p[idx].remaining_bt--;
        time++;

        if (p[idx].remaining_bt == 0) {
            p[idx].completed = 1;
            completedCount++;
            
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            
            totalWT += p[idx].wt;
        }
    }
    return totalWT / n;
}

// ----------------------------------------
// 3. Non-Preemptive Priority 
// ----------------------------------------
float Priority(struct Process p[], int n) {
    int time = 0, completedCount = 0;
    float totalWT = 0;

    while (completedCount < n) {
        int idx = -1, bestPriority = -1;

        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].at <= time) {
                // Higher number = higher priority
                if (p[i].priority > bestPriority) {
                    bestPriority = p[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        time += p[idx].bt;
        
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;
        
        p[idx].completed = 1;
        completedCount++;
        totalWT += p[idx].wt;
    }
    return totalWT / n;
}

// ----------------------------------------
// 4. Round Robin (RR)
// ----------------------------------------
float RR(struct Process p[], int n, int quantum) {
    int time = 0, processesLeft = n;
    float totalWT = 0;

    while (processesLeft > 0) {
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].remaining_bt > 0) {
                
                int exec = (p[i].remaining_bt > quantum) ? quantum : p[i].remaining_bt;

                p[i].remaining_bt -= exec;
                time += exec;

                if (p[i].remaining_bt == 0) {
                    processesLeft--;
                    p[i].completed = 1;
                    
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    
                    totalWT += p[i].wt;
                }
            } 
            else if (p[i].at > time && !p[i].completed) {
                time++;
                i--; 
            }
        }
    }
    return totalWT / n;
}

// ----------------------------------------
// MAIN EXECUTION
// ----------------------------------------
int main() {
    int n, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\n--- Details for Process P%d ---\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("Burst Time: ");
        scanf("%d", &p[i].bt);
        printf("Priority (Higher number = Higher priority): ");
        scanf("%d", &p[i].priority);
    }

    printf("\nEnter Time Quantum for Round Robin: ");
    scanf("%d", &quantum);

    // Safeguard: Sort processes by arrival time to ensure queue logic holds
    sortByArrival(p, n);

    // Run FCFS
    resetProcesses(p, n);
    float fcfs_awt = FCFS(p, n);
    printTable(p, n, "FCFS", fcfs_awt);

    // Run SRTF
    resetProcesses(p, n);
    float srtf_awt = SRTF(p, n);
    printTable(p, n, "SRTF", srtf_awt);

    // Run Priority
    resetProcesses(p, n);
    float prio_awt = Priority(p, n);
    printTable(p, n, "Non-Preemptive Priority", prio_awt);

    // Run Round Robin
    resetProcesses(p, n);
    float rr_awt = RR(p, n, quantum);
    printTable(p, n, "Round Robin", rr_awt);

    // Final Comparison Summary
    printf("\n============================================\n");
    printf("   FINAL AVERAGE WAITING TIME COMPARISON    \n");
    printf("============================================\n");
    printf(" 1. FCFS                     : %.2f\n", fcfs_awt);
    printf(" 2. SRTF                     : %.2f\n", srtf_awt);
    printf(" 3. Priority (Non-Preemptive): %.2f\n", prio_awt);
    printf(" 4. Round Robin (Q=%d)       : %.2f\n", quantum, rr_awt);
    printf("============================================\n");

    return 0;
}