#include <stdio.h>

#define MAX_PAGES 100
#define MAX_FRAMES 20

void displayFrames(int frames[], int frameCount)
{
    printf("[ ");

    for (int i = 0; i < frameCount; i++) {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }

    printf("]");
}

int findPage(int frames[], int frameCount, int page)
{
    for (int i = 0; i < frameCount; i++) {
        if (frames[i] == page)
            return i;
    }

    return -1;
}

int optimal(int pages[], int pageCount, int frameCount)
{
    int frames[MAX_FRAMES];
    int faults = 0;

    for (int i = 0; i < frameCount; i++)
        frames[i] = -1;

    printf("\n--- Optimal Page Replacement ---\n");

    for (int i = 0; i < pageCount; i++) {
        printf("Page %d: ", pages[i]);

        if (findPage(frames, frameCount, pages[i]) == -1) {
            int replace = -1;
            int farthest = -1;

            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    replace = j;
                    break;
                }

                int nextUse = pageCount;

                for (int k = i + 1; k < pageCount; k++) {
                    if (pages[k] == frames[j]) {
                        nextUse = k;
                        break;
                    }
                }

                if (nextUse > farthest) {
                    farthest = nextUse;
                    replace = j;
                }
            }

            frames[replace] = pages[i];
            faults++;
            printf("Page Fault ");
        } else {
            printf("Page Hit ");
        }

        displayFrames(frames, frameCount);
        printf("\n");
    }

    printf("Optimal Page Faults = %d\n", faults);
    return faults;
}

int main(void)
{
    int pages[MAX_PAGES];
    int pageCount, frameCount;

    printf("VIRTUAL MEMORY SYSTEM - OPTIMAL PAGE REPLACEMENT\n");

    printf("Enter number of page references (max %d): ", MAX_PAGES);
    scanf("%d", &pageCount);

    if (pageCount <= 0 || pageCount > MAX_PAGES) {
        printf("Invalid number of page references!\n");
        return 1;
    }

    printf("Enter page reference string: ");

    for (int i = 0; i < pageCount; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames (max %d): ", MAX_FRAMES);
    scanf("%d", &frameCount);

    if (frameCount <= 0 || frameCount > MAX_FRAMES) {
        printf("Invalid number of frames!\n");
        return 1;
    }

    optimal(pages, pageCount, frameCount);

    return 0;
}
