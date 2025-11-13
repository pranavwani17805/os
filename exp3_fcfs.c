// Online C compiler to run C program online
#include <stdio.h>

int main() 
{
    int n, at[10], bt[10], ct[10], tat[10], wt[10];
    int total_tat = 0, total_wt = 0;
    int choice;
    int data_entered = 0;  // flag to check if process details are entered

    do
    {
        printf("\n========== FCFS CPU Scheduling ==========\n");
        printf("1. Enter Process Details\n");
        printf("2. Display FCFS Scheduling Table & Gantt Chart\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the total number of processes: ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++)
                {
                    printf("\nEnter the Arrival Time of Process %d: ", i + 1);
                    scanf("%d", &at[i]);
                    printf("Enter the Burst Time of Process %d: ", i + 1);
                    scanf("%d", &bt[i]);
                }
                data_entered = 1;
                break;

            case 2:
                if (!data_entered)
                {
                    printf("\nPlease enter process details first!\n");
                    break;
                }

                total_tat = 0;
                total_wt = 0;
                
                // Calculating Completion Time
                int sum = 0;
                for (int j = 0; j < n; j++)
                {
                    // if the next process arrives after the current process finishes
                    if (at[j] > sum)
                        sum = at[j];
                    sum = sum + bt[j];
                    ct[j] = sum;
                }

                // Calculating Turnaround Time 
                for (int k = 0; k < n; k++)
                {
                    tat[k] = ct[k] - at[k];
                    total_tat += tat[k];
                }

                // Calculating Waiting Time
                for (int k = 0; k < n; k++)
                {
                    wt[k] = tat[k] - bt[k];
                    total_wt += wt[k];
                }

                // Display Table
                printf("\n----------- FCFS Scheduling Table --------------\n");
                printf("\nProcess\tAT\tBT\tCT\tTAT\tWT");
                for (int i = 0; i < n; i++)
                {
                    printf("\nP%d\t%d\t%d\t%d\t%d\t%d", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
                }

                // Gantt Chart
                printf("\n\nGantt Chart:\n|");
                for (int i = 0; i < n; i++)
                    printf(" P%d |", i + 1);

                printf("\n0\t");
                for (int i = 0; i < n; i++)
                    printf("%d\t", ct[i]);
                printf("\n");

                // Average Times
                printf("\nThe average Turnaround Time: %.2f", (float)total_tat / n);
                printf("\nThe average Waiting Time: %.2f\n", (float)total_wt / n);
                break;

            case 3:
                printf("\nExiting program... Goodbye!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}
