#include<stdio.h>
int n,m;//n:no of processes,m:no of resource types
int alloc[10][10],max[10][10],avail[10],need[10][10];
void calculateneed()
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            need[i][j]=max[i][j]-alloc[i][j];//calculates the need matrix for each process
        }
    }
}

int safety(int safeseq[])
{
    int work[10],finish[10]={0},count=0;
    for(int i=0;i<m;i++)
    work[i]=avail[i];
    while(count<n)
    {
        int found=0;
        for(int i=0;i<n;i++)
        {
            if(!finish[i])
            {
                int j;
                for(j=0;j<m;j++)
                {
                    if(need[i][j]>work[j])
                    break;
                }
                if(j==m)
                {
                    for(int k=0;k<m;k++)
                    {
                        work[k]=work[k]+alloc[i][k];
                    }
                    safeseq[count++]=i;
                    finish[i]=1;
                    found=1;
                }
            }
        }
        if(!found)
        return 0;
    }
    return 1;
}

int main()
{
    printf("Enter the number of processes:");
    scanf("%d",&n);
    printf("\nENter the number of resource types:");
    scanf("%d",&m);
    printf("\nEnter the Allocation Matrix:\n");
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            scanf("%d",&alloc[i][j]);
        }
    }

    printf("\nENter the Max matrix:\n");
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            scanf("%d",&max[i][j]);
        }
    }

    printf("\nEnter the number of available resources:");
    for(int i=0;i<m;i++)
    scanf("%d",&avail[i]);

    calculateneed();

    int safeseq[10];
    if(safety(safeseq))
    {
        printf("\nSafe sate!!\n Safe sequence:");
        for(int i=0;i<n;i++)
             printf("P%d ",safeseq[i]);

        printf("\n");
    }
    else
    {
        printf("System is not in safe sequence!!!");
    }
    return 0;
}