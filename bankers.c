#include <stdio.h>

#define P 5
#define R 3

int allocation[P][R] = {
    {0, 1, 0},
    {2, 0, 0},
    {3, 0, 2},
    {2, 1, 1},
    {0, 0, 2}
};

int maximum[P][R] = {
    {7, 5, 3},
    {3, 2, 2},
    {9, 0, 2},
    {2, 2, 2},
    {4, 3, 3}
};

int available[R] = {3, 3, 2};
int need[P][R];

void calculateNeed(void)
{
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];
}

int isSafe(void)
{
    int work[R];
    int finish[P] = {0};
    int safeSequence[P];
    int count = 0;

    for (int j = 0; j < R; j++)
        work[j] = available[j];

    while (count < P) {
        int found = 0;

        for (int i = 0; i < P; i++) {
            if (!finish[i]) {
                int possible = 1;

                for (int j = 0; j < R; j++) {
                    if (need[i][j] > work[j]) {
                        possible = 0;
                        break;
                    }
                }

                if (possible) {
                    for (int j = 0; j < R; j++)
                        work[j] += allocation[i][j];

                    safeSequence[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found)
            break;
    }

    if (count == P) {
        printf("System is in a SAFE state.\n");
        printf("Safe sequence: ");

        for (int i = 0; i < P; i++)
            printf("P%d ", safeSequence[i]);

        printf("\n");
        return 1;
    }

    printf("System is in an UNSAFE state.\n");
    return 0;
}

void increaseResources(void)
{
    int added[R];

    printf("Enter resources to add (A B C): ");

    for (int j = 0; j < R; j++)
        scanf("%d", &added[j]);

    for (int j = 0; j < R; j++) {
        if (added[j] < 0) {
            printf("Invalid resource amount!\n");
            return;
        }
    }

    for (int j = 0; j < R; j++)
        available[j] += added[j];

    printf("\nAfter adding resources:\n");
    isSafe();
}

void decreaseResources(void)
{
    int removed[R];
    int old_available[R];

    printf("Enter resources to remove (A B C): ");

    for (int j = 0; j < R; j++)
        scanf("%d", &removed[j]);

    for (int j = 0; j < R; j++) {
        if (removed[j] < 0 || removed[j] > available[j]) {
            printf("Invalid removal! Not enough available resources.\n");
            return;
        }
    }

    for (int j = 0; j < R; j++) {
        old_available[j] = available[j];
        available[j] -= removed[j];
    }

    printf("\nAfter removing resources:\n");

    if (!isSafe()) {
        for (int j = 0; j < R; j++)
            available[j] = old_available[j];

        printf("Removal rejected! Available resources restored.\n");
    } else {
        printf("Resource removal accepted.\n");
    }
}

int main(void)
{
    int choice;

    calculateNeed();

    printf("BANKER'S ALGORITHM - RESOURCE CHANGE\n");
    printf("Initial system safety:\n");
    isSafe();

    do {
        printf("\n1. Increase Available resources\n");
        printf("2. Decrease Available resources\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                increaseResources();
                break;
            case 2:
                decreaseResources();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
