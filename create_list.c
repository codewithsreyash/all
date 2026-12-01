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

void listFiles() {
    printf("\n--- File List ---\n");

    int found = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        if (inodes[i].used) {
            printf("File: %s | Size: %d bytes | Start Block: %d\n",
                   inodes[i].filename,
                   inodes[i].size,
                   inodes[i].startBlock);
            found = 1;
        }
    }

    if (!found) {
        printf("No files available.\n");
    }
}

int main() {
    int choice;

    initialize();

    do {
        printf("\n===== FILE SYSTEM - CREATE AND LIST =====\n");
        printf("1. Create File\n");
        printf("2. List Files\n");
        printf("3. Exit\n");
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
                listFiles();
                break;
            case 3:
                printf("Exiting file system...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
