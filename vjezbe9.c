#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
    Zadan je niz brojeva 2, 5, 7, 8, 11, 1, 4, 2, 3, 7
    koji su spremljeni u cvorove binarnog stabla.

    a) Napisati funkciju insert koja dodaje element u stablo
       tako da se stvori stablo kao na slici 1.
       Funkcija vraca pokazivac na korijen stabla.

    b) Napisati funkciju replace koja svaki element stabla
       zamjenjuje sumom svih njegovih potomaka prije zamjene.

    c) Umjesto predefiniranog polja generirati slucajne
       brojeve u rasponu <10, 90> pomocu funkcije rand().
       Upisati u datoteku sve brojeve u inorder prolasku
       prije i nakon koristenja funkcije replace.
*/

#define SUCCESS (0)
#define ERROR_MALLOC (-1)
#define ERROR_FILE (-2)
#define ERROR_WRITE (-3)

#define ARRAY_SIZE (10)
#define MIN_VALUE (11)
#define MAX_VALUE (89)
#define FILE_NAME "inorder.txt"

struct _Node;
typedef struct _Node* TreePosition;
typedef struct _Node {
    int value;
    TreePosition left;
    TreePosition right;
} Node;

int createNode(int value, TreePosition* createdNode);
TreePosition insert(TreePosition root, int value, int* status);
int replace(TreePosition root);
int generateNumbers(int numbers[], int size);
int printInorder(TreePosition root);
int collectInorder(TreePosition root, int numbers[], int* index);
int writeInorder(TreePosition root, const char* fileName,
    const char* mode, const char* title);
int freeTree(TreePosition root);

int main() {
    TreePosition root = NULL;
    int numbers[ARRAY_SIZE] = { 0 };
    int status = SUCCESS;
    int i = 0;

    srand((unsigned int)time(NULL));

    status = generateNumbers(numbers, ARRAY_SIZE);

    if (status != SUCCESS) {
        printf("Error generating numbers.\n");
        return status;
    }

    printf("Generated numbers:\n");

    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    /* Inserting all generated numbers into the tree */
    for (i = 0; i < ARRAY_SIZE; i++) {
        root = insert(root, numbers[i], &status);

        if (status != SUCCESS) {
            printf("Memory allocation error.\n");
            freeTree(root);
            return status;
        }
    }

    printf("\nInorder before replace:\n");

    status = printInorder(root);

    if (status != SUCCESS) {
        freeTree(root);
        return status;
    }

    printf("\n");

    /* Writing the original tree to the file */
    status = writeInorder(root, FILE_NAME, "w",
        "Inorder before replace:");

    if (status != SUCCESS) {
        printf("Error writing to file.\n");
        freeTree(root);
        return status;
    }

    /* Replacing each value with the sum of its descendants */
    replace(root);

    printf("\nInorder after replace:\n");

    status = printInorder(root);

    if (status != SUCCESS) {
        freeTree(root);
        return status;
    }

    printf("\n");

    /* Appending the modified tree to the same file */
    status = writeInorder(root, FILE_NAME, "a",
        "Inorder after replace:");

    if (status != SUCCESS) {
        printf("Error writing to file.\n");
        freeTree(root);
        return status;
    }

    status = freeTree(root);

    if (status != SUCCESS) {
        return status;
    }

    root = NULL;

    printf("\nResults saved to %s.\n", FILE_NAME);

    return SUCCESS;
}

int createNode(int value, TreePosition* createdNode) {
    TreePosition newNode = (TreePosition)malloc(sizeof(Node));

    if (!newNode) {
        return ERROR_MALLOC;
    }

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    *createdNode = newNode;

    return SUCCESS;
}

TreePosition insert(TreePosition root, int value, int* status) {
    if (!root) {
        *status = createNode(value, &root);
        return root;
    }

    /* Greater or equal values go into the left subtree */
    if (value >= root->value) {
        root->left = insert(root->left, value, status);
    }
    else {
        root->right = insert(root->right, value, status);
    }

    return root;
}

int replace(TreePosition root) {
    int originalValue = 0;
    int leftSum = 0;
    int rightSum = 0;

    if (!root) {
        return 0;
    }

    originalValue = root->value;

    /* Calculate the original sums of both subtrees */
    leftSum = replace(root->left);
    rightSum = replace(root->right);

    /* Replace the current value with the sum of descendants */
    root->value = leftSum + rightSum;

    /* Return the original sum of the entire subtree */
    return originalValue + root->value;
}

int generateNumbers(int numbers[], int size) {
    int i = 0;

    for (i = 0; i < size; i++) {
        numbers[i] = MIN_VALUE +
            rand() % (MAX_VALUE - MIN_VALUE + 1);
    }

    return SUCCESS;
}

int printInorder(TreePosition root) {
    int status = SUCCESS;

    if (!root) {
        return SUCCESS;
    }

    status = printInorder(root->left);

    if (status != SUCCESS) {
        return status;
    }

    printf("%d ", root->value);

    return printInorder(root->right);
}

int collectInorder(TreePosition root, int numbers[], int* index) {
    int status = SUCCESS;

    if (!root) {
        return SUCCESS;
    }

    status = collectInorder(root->left, numbers, index);

    if (status != SUCCESS) {
        return status;
    }

    numbers[*index] = root->value;
    (*index)++;

    return collectInorder(root->right, numbers, index);
}

int writeInorder(TreePosition root, const char* fileName,
    const char* mode, const char* title) {

    FILE* filePointer = NULL;
    int numbers[ARRAY_SIZE] = { 0 };
    int index = 0;
    int i = 0;
    int status = SUCCESS;

    /* Store tree values in an array using inorder traversal */
    status = collectInorder(root, numbers, &index);

    if (status != SUCCESS) {
        return status;
    }

    filePointer = fopen(fileName, mode);

    if (!filePointer) {
        return ERROR_FILE;
    }

    if (fprintf(filePointer, "%s\n", title) < 0) {
        fclose(filePointer);
        return ERROR_WRITE;
    }

    for (i = 0; i < index; i++) {
        if (fprintf(filePointer, "%d ", numbers[i]) < 0) {
            fclose(filePointer);
            return ERROR_WRITE;
        }
    }

    if (fprintf(filePointer, "\n\n") < 0) {
        fclose(filePointer);
        return ERROR_WRITE;
    }

    if (fclose(filePointer) != 0) {
        return ERROR_FILE;
    }

    return SUCCESS;
}

int freeTree(TreePosition root) {
    if (!root) {
        return SUCCESS;
    }

    freeTree(root->left);
    freeTree(root->right);

    free(root);

    return SUCCESS;
}