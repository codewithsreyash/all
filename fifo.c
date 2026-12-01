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

int fifo(int pages[], int pageCount, int frameCount)
{
    int frames[MAX_FRAMES];
    int faults = 0;
    int next = 0;

    for (int i = 0; i < frameCount; i++)
        frames[i] = -1;

    printf("\n--- FIFO Page Replacement ---\n");

    for (int i = 0; i < pageCount; i++) {
        printf("Page %d: ", pages[i]);

        if (findPage(frames, frameCount, pages[i]) == -1) {
            frames[next] = pages[i];
            next = (next + 1) % frameCount;
            faults++;
            printf("Page Fault ");
        } else {
            printf("Page Hit ");
        }

        displayFrames(frames, frameCount);
        printf("\n");
    }

    printf("FIFO Page Faults = %d\n", faults);
    return faults;
}

int main(void)
{
    int pages[MAX_PAGES];
    int pageCount, frameCount;

    printf("VIRTUAL MEMORY SYSTEM - FIFO PAGE REPLACEMENT\n");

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

    fifo(pages, pageCount, frameCount);

    return 0;
}
