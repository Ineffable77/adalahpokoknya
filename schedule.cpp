#include <stdio.h>

#define MAX 20
// FCFS
void fcfs(int n, int bt[]) {
    int wt[MAX], tat[MAX];
    float avg_wt = 0, avg_tat = 0;

    wt[0] = 0;
    for (int i = 1; i < n; i++) {
        wt[i] = bt[i - 1] + wt[i - 1];
    }

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nFCFS Scheduling\n");
    printf("Process\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// sjf
void sjf(int n, int bt[]) {
    int wt[MAX], tat[MAX], p[MAX];
    float avg_wt = 0, avg_tat = 0;

    for (int i = 0; i < n; i++)
        p[i] = i + 1;

    // Sorting berdasarkan burst time
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (bt[j] > bt[j + 1]) {
                int temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = bt[i - 1] + wt[i - 1];

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nSJF Scheduling\n");
    printf("Process\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\n", p[i], bt[i], wt[i], tat[i]);

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// Priority
void priorityScheduling(int n, int bt[], int pr[]) {
    int wt[MAX], tat[MAX], p[MAX];
    float avg_wt = 0, avg_tat = 0;

    for (int i = 0; i < n; i++)
        p[i] = i + 1;

    // Sorting berdasarkan prioritas (besar = tinggi)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (pr[j] < pr[j + 1]) {
                int temp = pr[j];
                pr[j] = pr[j + 1];
                pr[j + 1] = temp;

                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = bt[i - 1] + wt[i - 1];

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nPriority Scheduling\n");
    printf("Process\tPriority\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t\t%d\t%d\t%d\n", p[i], pr[i], bt[i], wt[i], tat[i]);

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

// Round Robin
void roundRobin(int n, int bt[], int quantum) {
    int rem_bt[MAX], wt[MAX], tat[MAX];
    float avg_wt = 0, avg_tat = 0;

    for (int i = 0; i < n; i++) {
        rem_bt[i] = bt[i];
        wt[i] = 0;
    }

    int t = 0;
    while (1) {
        int done = 1;
        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                done = 0;
                if (rem_bt[i] > quantum) {
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    t += rem_bt[i];
                    wt[i] = t - bt[i];
                    rem_bt[i] = 0;
                }
            }
        }
        if (done)
            break;
    }

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nRound Robin Scheduling (Quantum = %d)\n", quantum);
    printf("Process\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

int main() {
    int n, choice, quantum;
    int bt[MAX], pr[MAX];

    printf("Masukkan jumlah proses: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Burst Time P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    printf("\nPilih Algoritma:\n");
    printf("1. FCFS\n");
    printf("2. SJF\n");
    printf("3. Priority\n");
    printf("4. Round Robin\n");
    printf("Pilihan: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            fcfs(n, bt);
            break;

        case 2:
            sjf(n, bt);
            break;

        case 3:
            for (int i = 0; i < n; i++) {
                printf("Priority P%d: ", i + 1);
                scanf("%d", &pr[i]);
            }
            priorityScheduling(n, bt, pr);
            break;

        case 4:
            printf("Masukkan Quantum: ");
            scanf("%d", &quantum);
            roundRobin(n, bt, quantum);
            break;

        default:
            printf("Pilihan tidak valid!\n");
    }

    return 0;
}

