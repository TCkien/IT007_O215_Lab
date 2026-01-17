/*# <Your name>, <your Student ID>#
# File: sjf.c#
######################################*/
#include<stdio.h>

void main() {
    int pn[10];
    int arr[10], bur[10], star[10], finish[10], tat[10], wt[10], i, j, n, temp;
    int totwt=0, tottat=0;

    printf("Enter the number of processes:");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter the Process Name, Arrival Time & Burst Time:");
        scanf("%d%d%d", &pn[i], &arr[i], &bur[i]);
    }

    // Implementing SJF with tie-breaker based on arrival time
    for(i = 0; i < n; i++) {
        for(j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1] || (arr[j] == arr[j+1] && bur[j] > bur[j+1])) {
                // Swap Arrival Time
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;

                // Swap Process Name
                temp = pn[j];
                pn[j] = pn[j+1];
                pn[j+1] = temp;

                // Swap Burst Time
                temp = bur[j];
                bur[j] = bur[j+1];
                bur[j+1] = temp;
            }
        }
        
    }
    
    
    // Implementing SJF
    for(i = 0; i < n; i++) {
        if(i == 0) {
            star[i] = arr[i];
            wt[i] = star[i] - arr[i];
            finish[i] = star[i] + bur[i];
            tat[i] = finish[i] - arr[i];
        } else {
            star[i] = finish[i-1];
            wt[i] = star[i] - arr[i];
            finish[i] = star[i] + bur[i];
            tat[i] = finish[i] - arr[i];
        }
        // Calculate total waiting time and total turnaround time
        totwt += wt[i];
        tottat += tat[i];
    }
    
    float avg_wt = (float)totwt / n;
    float avg_tat = (float)tottat / n;


    printf("\nPName Arrtime Burtime Start Wait TAT");
    for(i = 0; i < n; i++) {
        printf("\n%d\t%6d\t%6d\t%6d\t%6d\t%6d", pn[i], arr[i], bur[i], star[i], wt[i], tat[i]);
        totwt += wt[i];
        tottat += tat[i];
    }
    printf("\nAverage Waiting Time: %.2f", avg_wt);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat);
}

