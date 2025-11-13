#include<stdio.h>

int main()
{
    int n,at[10],bt[10],ct[10],tat[10],wt[10],rt[10];
    int completed=0,current_time=0,smallest;
    float total_tat=0.0;
    float total_wt=0.0;
    int choice;
    int data_entered=0;
    
    do
    {
        printf("\n===== SRTF =====\n");
        printf("\n1. Enter process details. ");
        printf("\n2. Display Results. ");
        printf("\n3. Exit");
        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch(choice)
        {
            case 1:
                printf("Enter the total number of processes: ");
                scanf("%d",&n);
                
                for(int i=0;i<n;i++)
                {
                    printf("Enter the arrival time of process %d: ",i+1);
                    scanf("%d",&at[i]);
                    printf("Enter the burst time of process %d: ",i+1);
                    scanf("%d",&bt[i]);
                    rt[i]=bt[i];
                }
                data_entered=1;
                break;
            
            case 2: 
                if(!data_entered)
                {
                    printf("Enter data first !!");
                    break;
                }
                
                current_time=0;
                completed=0;
                total_tat=0.0;
                total_wt=0.0;
                
                for(int i=0;i<n;i++)
                {
                    rt[i]=bt[i];
                }
                while(completed!=n)
                {
                    smallest=-1;
                    for(int i=0;i<n;i++)
                    {
                        if(at[i]<=current_time && rt[i]>0)
                        {
                            if(smallest==-1 || rt[i]<rt[smallest])
                            {
                                smallest=i;
                            }
                        }
                    }
                    
                    if(smallest==-1)
                    {
                        current_time++;
                        continue;
                    }
                    
                    rt[smallest]--;
                    current_time++;
                    
                    if(rt[smallest]==0)
                    {
                        completed++;
                        ct[smallest]=current_time;
                    }
                }
                
                for(int i=0;i<n;i++)
                {
                    tat[i]=ct[i]-at[i];
                    wt[i]=tat[i]-bt[i];
                    total_tat=total_tat+tat[i];
                    total_wt=total_wt+wt[i];
                }
                
                printf("\n----------- SRTF Scheduling Table --------------\n\n");
                printf("Process\tAT\t\tBT\t\tCT\t\tTAT\t\tWT\n");
                for (int i = 0; i < n; i++)
                {
                    printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
                }
            
                printf("\nAverage Turnaround Time = %.2f", total_tat / n);
                printf("\nAverage Waiting Time = %.2f\n", total_wt / n);
                break;
                
            case 3:
                printf("Exiting !!");
                break;
                
            default:
                printf("Invalid entry!! Please try again !!");
                
        }
    }while(choice!=3);

    return 0;
}