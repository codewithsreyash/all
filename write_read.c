#include <stdio.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_BLOCKS 20
#define BLOCK_SIZE 32
#define FREE -1
#define EOF_BLOCK -2

struct Inode {
    char filename[20];
    int size;
    int startBlock;
    int used;
};

struct Inode inodes[MAX_FILES];
char disk[MAX_BLOCKS][BLOCK_SIZE];
int FAT[MAX_BLOCKS];

void initialize() {
    for (int i = 0; i < MAX_FILES; i++) {
        inodes[i].used = 0;
        inodes[i].size = 0;
        inodes[i].startBlock = FREE;
    }

    for (int i = 0; i < MAX_BLOCKS; i++) {
        FAT[i] = FREE;
        disk[i][0] = '\0';
    }
}

int findFile(char name[]) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (inodes[i].used &&
            strcmp(inodes[i].filename, name) == 0) {
            return i;
        }
    }

    return -1;
}

int findFreeInode() {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!inodes[i].used) {
            return i;
        }
    }

    return -1;
}

int countFreeBlocks() {
    int count = 0;

    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (FAT[i] == FREE) {
            count++;
        }
    }

    return count;
}

int allocateBlocks(int requiredBlocks, int blocks[]) {
    if (requiredBlocks == 0) {
        return 1;
    }

    if (countFreeBlocks() < requiredBlocks) {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < MAX_BLOCKS && count < requiredBlocks; i++) {
        if (FAT[i] == FREE) {
            blocks[count] = i;
            count++;
        }
    }

    for (int i = 0; i < requiredBlocks - 1; i++) {
        FAT[blocks[i]] = blocks[i + 1];
    }

    FAT[blocks[requiredBlocks - 1]] = EOF_BLOCK;

    return 1;
}

void releaseBlocks(int startBlock) {
    int current = startBlock;

    while (current != EOF_BLOCK && current != FREE) {
        int next = FAT[current];
        FAT[current] = FREE;
        disk[current][0] = '\0';
        current = next;
    }
}

void createFile() {
    char name[20];

    printf("Enter file name: ");
    scanf("%19s", name);

    if (findFile(name) != -1) {
        printf("File already exists!\n");
        return;
    }

    int inodeIndex = findFreeInode();

    if (inodeIndex == -1) {
        printf("No free inode available!\n");
        return;
    }

    strcpy(inodes[inodeIndex].filename, name);
    inodes[inodeIndex].size = 0;
    inodes[inodeIndex].startBlock = FREE;
    inodes[inodeIndex].used = 1;

    printf("File created successfully!\n");
}

void writeFile() {
    char name[20];
    char content[MAX_BLOCKS * BLOCK_SIZE];

    printf("Enter file name: ");
    scanf("%19s", name);

    int inodeIndex = findFile(name);

    if (inodeIndex == -1) {
        printf("File not found!\n");
        return;
    }

    printf("Enter content (maximum %d characters): ",
           MAX_BLOCKS * BLOCK_SIZE - 1);

    scanf(" %639[^\n]", content);

    int length = strlen(content);
    int requiredBlocks = (length + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int blocks[MAX_BLOCKS];

    releaseBlocks(inodes[inodeIndex].startBlock);
    inodes[inodeIndex].startBlock = FREE;
    inodes[inodeIndex].size = 0;

    if (!allocateBlocks(requiredBlocks, blocks)) {
        printf("Not enough free blocks!\n");
        return;
    }

    if (requiredBlocks > 0) {
        inodes[inodeIndex].startBlock = blocks[0];
    }

    inodes[inodeIndex].size = length;

    int position = 0;

    for (int i = 0; i < requiredBlocks; i++) {
        int block = blocks[i];

        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (position < length) {
                disk[block][j] = content[position];
                position++;
            } else {
                disk[block][j] = '\0';
            }
        }
    }

    printf("File written successfully!\n");
}

void readFile() {
    char name[20];

    printf("Enter file name: ");
    scanf("%19s", name);

    int inodeIndex = findFile(name);

    if (inodeIndex == -1) {
        printf("File not found!\n");
        return;
    }

    if (inodes[inodeIndex].size == 0) {
        printf("File is empty.\n");
        return;
    }

    printf("\nFile content:\n");

    int current = inodes[inodeIndex].startBlock;
    int remaining = inodes[inodeIndex].size;

    while (current != EOF_BLOCK && current != FREE) {
        int bytesToRead = remaining < BLOCK_SIZE
                              ? remaining : BLOCK_SIZE;

        for (int i = 0; i < bytesToRead; i++) {
            putchar(disk[current][i]);
        }

        remaining -= bytesToRead;
        current = FAT[current];
    }

    printf("\n");
}

int main() {
    int choice;

    initialize();

    do {
        printf("\n===== FILE SYSTEM - WRITE AND READ =====\n");
        printf("1. Create File\n");
        printf("2. Write File\n");
        printf("3. Read File\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                createFile();
                break;
            case 2:
                writeFile();
                break;
            case 3:
                readFile();
                break;
            case 4:
                printf("Exiting file system...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}
