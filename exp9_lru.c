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
        scanf("%d", &pages[i]);

    int frames[f];
    int lastUsed[f]; // Track when each frame was last used

    for (int i = 0; i < f; i++) 
    {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    int pageFaults = 0, pageHits = 0, time = 0;

    for (int i = 0; i < p; i++) 
    {
        int current_page = pages[i];
        int found = 0;

        // Step 1: Check if page already exists in any frame
        for (int j = 0; j < f; j++) 
        {
            if (frames[j] == current_page) 
            {
                found = 1;
                pageHits++;
                lastUsed[j] = time++;
                printf("\nPage %d caused a page HIT. Current frames: ", current_page);
                for (int k = 0; k < f; k++) 
                    if (frames[k] != -1)
                        printf("%d ", frames[k]);
                break;
            }
        }

        // Step 2: If not found → Page Fault
        if (!found) 
        {
            int toReplace = 0;
            int minTime = lastUsed[0];

            // Find the least recently used frame
            for (int j = 1; j < f; j++) 
            {
                if (frames[j] == -1) // Empty frame found
                {
                    toReplace = j;
                    break;
                }
                if (lastUsed[j] < minTime) 
                {
                    minTime = lastUsed[j];
                    toReplace = j;
                }
            }

            // Debug print before replacement
            if (frames[toReplace] == -1)
            {
                printf("\nPage %d caused a page FAULT. Inserted into empty frame.", current_page);
            }
            else
            {
                printf("\nPage %d caused a page FAULT. Replaced page %d with %d.", 
                       current_page, frames[toReplace], current_page);
            }

            // Replace the page
            frames[toReplace] = current_page;
            lastUsed[toReplace] = time++;
            pageFaults++;

            // Show current frame contents
            printf(" Current frames: ");
            for (int j = 0; j < f; j++) 
                if (frames[j] != -1)
                    printf("%d ", frames[j]);
        }
    }

    printf("\n\nTotal page faults: %d", pageFaults);
    printf("\nTotal page hits: %d\n", pageHits);

    return 0;
}
