#include <stdio.h>

int main() 
{
    int p, f;
    printf("Enter the number of pages: ");
    scanf("%d", &p);
    printf("Enter the number of frames: ");
    scanf("%d", &f);

    int pages[p];
    printf("Enter the page string: ");
    for (int i = 0; i < p; i++) 
    {
        scanf("%d", &pages[i]);
    }

    int frames[f];
    for (int i = 0; i < f; i++)
        frames[i] = -1;

    int pageFaults = 0;
    int nextToReplace = 0;
    int pagehHits=0;
    
    for (int i = 0; i < p; i++) 
    {
        int current_page = pages[i];
        int found = 0;
        
        for (int j = 0; j < f; j++) 
        {
            if (frames[j] == current_page) 
            {
                found = 1;
                pagehHits++;
                printf("\nPage %d caused a page hit. Current frames: ", current_page);
                for (int j = 0; j < f; j++) 
                {
                    if (frames[j] != -1)
                        printf("%d ", frames[j]);
                }
                break;
            }
        }

        if (!found) 
        {
            frames[nextToReplace] = current_page;
            nextToReplace = (nextToReplace + 1) % f;
            pageFaults++;

            printf("\nPage %d caused a page fault. Current frames: ", current_page);
            for (int j = 0; j < f; j++) 
            {
                if (frames[j] != -1)
                    printf("%d ", frames[j]);
            }
        }
    }

    printf("\n\nTotal page faults: %d\n", pageFaults);
    printf("\nTotal page hits: %d\n", pagehHits);
    return 0;
}