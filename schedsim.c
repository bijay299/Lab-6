// C program for implementation of Simulation 
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include "process.h"
#include "util.h"

/* -------------------- Round Robin waiting times -------------------- */
void findWaitingTimeRR(ProcessType plist[], int n, int quantum) 
{ 
    int *rem = (int*)malloc(sizeof(int)*n);
    if (!rem) { perror("malloc"); exit(1); }

    for (int i = 0; i < n; i++) {
        rem[i]      = plist[i].bt;
        plist[i].wt = 0;
    }

    int t = 0, done = 0;
    while (done < n) {
        int progressed = 0;

        for (int i = 0; i < n; i++) {
            if (rem[i] <= 0) continue;
            if (plist[i].art > t) continue;   // hasn’t arrived yet

            progressed = 1;

            if (rem[i] > quantum) {
                t      += quantum;
                rem[i] -= quantum;
            } else {
                t += rem[i];                   // finishes now
                plist[i].wt = t - plist[i].bt - plist[i].art;
                if (plist[i].wt < 0) plist[i].wt = 0;
                rem[i] = 0;
                done++;
            }
        }

        if (!progressed) t++; // no runnable proc; advance time
    }

    free(rem);
} 

/* -------------------- SJF (preemptive SRTF) waiting times -------------------- */
void findWaitingTimeSJF(ProcessType plist[], int n)
{ 
    int *rem = (int*)malloc(sizeof(int)*n);
    if (!rem) { perror("malloc"); exit(1); }

    for (int i = 0; i < n; i++) rem[i] = plist[i].bt;

    int complete = 0, t = 0;

    while (complete < n) {
        int shortest = -1;
        int min_rem  = INT_MAX;

        // pick arrived process with minimum remaining time
        for (int i = 0; i < n; i++) {
            if (plist[i].art <= t && rem[i] > 0 && rem[i] < min_rem) {
                min_rem  = rem[i];
                shortest = i;
            }
        }

        if (shortest == -1) { t++; continue; }   // nothing ready yet

        // run shortest for one unit
        rem[shortest]--;
        t++;

        // finished?
        if (rem[shortest] == 0) {
            complete++;
            int finish_time = t;
            plist[shortest].wt = finish_time - plist[shortest].bt - plist[shortest].art;
            if (plist[shortest].wt < 0) plist[shortest].wt = 0;
        }
    }

    free(rem);
} 

/* -------------------- FCFS waiting times (given) -------------------- */
void findWaitingTime(ProcessType plist[], int n)
{ 
    // waiting time for first process is 0, or the arrival time if not 
    plist[0].wt = 0 + plist[0].art; 
  
    // calculating waiting time in current order
    for (int i = 1; i < n; i++) 
        plist[i].wt = plist[i-1].bt + plist[i-1].wt; 
} 
  
/* -------------------- Turnaround times (given) -------------------- */
void findTurnAroundTime(ProcessType plist[], int n)
{ 
    for (int i = 0; i < n; i++) 
        plist[i].tat = plist[i].bt + plist[i].wt; 
} 
  
/* -------------------- Priority comparator for qsort -------------------- */
/* The comment in starter said: "return 1 if this->pri < that->pri",
   i.e., sort by priority DESC (higher number first). */
int my_comparer(const void *this, const void *that)
{ 
    const ProcessType *a = (const ProcessType*)this;
    const ProcessType *b = (const ProcessType*)that;

    if (a->pri < b->pri) return  1;  // higher priority first
    if (a->pri > b->pri) return -1;

    // tie-breakers to keep things deterministic
    if (a->art < b->art) return -1;  // earlier arrival first
    if (a->art > b->art) return  1;
    if (a->pid < b->pid) return -1;
    if (a->pid > b->pid) return  1;
    return 0;
} 

/* -------------------- FCFS wrapper (given) -------------------- */
void findavgTimeFCFS(ProcessType plist[], int n) 
{ 
    findWaitingTime(plist, n); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nFCFS\n");
}

/* -------------------- SJF wrapper -------------------- */
void findavgTimeSJF(ProcessType plist[], int n) 
{ 
    findWaitingTimeSJF(plist, n); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nSJF\n");
}

/* -------------------- RR wrapper -------------------- */
void findavgTimeRR(ProcessType plist[], int n, int quantum) 
{ 
    findWaitingTimeRR(plist, n, quantum); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nRR Quantum = %d\n", quantum);
}

/* -------------------- Priority wrapper -------------------- */
void findavgTimePriority(ProcessType plist[], int n) 
{ 
    // 1) sort by priority (desc), then 2) FCFS waiting times on that order
    qsort(plist, n, sizeof(ProcessType), my_comparer);
    findWaitingTime(plist, n); 
    findTurnAroundTime(plist, n); 
    printf("\n*********\nPriority\n");
}

/* -------------------- Printing metrics (given) -------------------- */
void printMetrics(ProcessType plist[], int n)
{
    int total_wt = 0, total_tat = 0; 
    float awt, att;
    
    printf("\tProcesses\tBurst time\tWaiting time\tTurn around time\n"); 
  
    for (int i = 0; i < n; i++) { 
        total_wt  += plist[i].wt; 
        total_tat += plist[i].tat; 
        printf("\t%d\t\t%d\t\t%d\t\t%d\n",
               plist[i].pid, plist[i].bt, plist[i].wt, plist[i].tat); 
    } 
  
    awt = ((float)total_wt  / (float)n);
    att = ((float)total_tat / (float)n);
    
    printf("\nAverage waiting time = %.2f", awt); 
    printf("\nAverage turn around time = %.2f\n", att); 
} 

/* -------------------- Input loader (given) -------------------- */
ProcessType * initProc(char *filename, int *n) 
{
    FILE *input_file = fopen(filename, "r");
    if (!input_file) {
        fprintf(stderr, "Error: Invalid filepath\n");
        fflush(stdout);
        exit(0);
    }

    ProcessType *plist = parse_file(input_file, n);
    fclose(input_file);
    return plist;
}
  
/* -------------------- Driver -------------------- */
int main(int argc, char *argv[]) 
{ 
    int n; 
    int quantum = 2;

    ProcessType *proc_list;
  
    if (argc < 2) {
        fprintf(stderr, "Usage: ./schedsim <input-file-path>\n");
        fflush(stdout);
        return 1;
    }
    
    // FCFS
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeFCFS(proc_list, n);
    printMetrics(proc_list, n);
  
    // SJF (SRTF)
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeSJF(proc_list, n); 
    printMetrics(proc_list, n);
  
    // Priority
    n = 0; 
    proc_list = initProc(argv[1], &n);
    findavgTimePriority(proc_list, n); 
    printMetrics(proc_list, n);
    
    // RR
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeRR(proc_list, n, quantum); 
    printMetrics(proc_list, n);
    
    return 0; 
}
