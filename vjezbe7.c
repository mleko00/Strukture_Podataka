#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
   Napisati program koji pomocu vezanih listi (stabala) predstavlja strukturu direktorija
   Omoguciti unos novih direktorija i pod-direktorija, ispis sadrzaja direktorija i
   povratak u prethodni direktorij
   Tocnije program treba preko menija simulirati koristenje DOS naredbi: 
   1 - "md", 2 - "cd dir", 3 - "cd..", 4 - "dir" i 5 - izlaz
*/

#define SUCCESS (0)
#define ERROR_MALLOC (-1)
#define ERROR_NOT_FOUND (1)
#define ERROR_EXISTS (2)
#define MAX_NAME (64)
#define ROOT_NAME ("root")

struct _Directory;
typedef struct _Directory* DirPosition;
typedef struct _Directory {
	char name[MAX_NAME];
	DirPosition next;
	DirPosition subDir;
} Directory;

struct _StackNode;
typedef struct _StackNode* StackPosition;
typedef struct _StackNode {
	DirPosition dirLevel;
	StackPosition next;
} StackNode;

int createDirectory(const char* name, DirPosition* createdDir);
int makeDirectory(DirPosition currentDir, const char* name);
int changeDirectory(DirPosition* currentDir, StackPosition stackHead, const char* name);
int goBackDirectory(DirPosition* currentDir, StackPosition stackHead);
int printDirectory(DirPosition currentDir);
int pushStack(StackPosition stackHead, DirPosition dir);
int popStack(StackPosition stackHead, DirPosition* poppedDir);
int freeDirectoryTree(DirPosition rootDir);
int freeStack(StackPosition stackHead);

int main() {
	DirPosition rootDir = NULL;
	DirPosition currentDir = NULL;
	StackNode stackHead = { NULL, NULL };
	int choice = 0;
	int status = 0;
	char dirName[MAX_NAME] = { 0 };

	/* radimo pocetni root direktorij */
	status = createDirectory(ROOT_NAME, &rootDir);
	if (status != SUCCESS) {
		printf("nije uspjela alokacija za root\n");
		return status;
	}
	currentDir = rootDir;

	do {
		printf("\n[%s] 1-md  2-cd dir  3-cd  4-dir  5-izlaz\nsta biras: ", currentDir->name);
		if (scanf(" %d", &choice) != 1) {
			while (getchar() != '\n') {}
			printf("krivi unos, probaj opet\n");
			choice = 0;
			continue;
		}

		if (choice == 1) {
			printf("ime novog direktorija: ");
			if (scanf(" %63s", dirName) == 1) {
				status = makeDirectory(currentDir, dirName);
				if (status == SUCCESS) printf("napravljen direktorij %s\n", dirName);
				else if (status == ERROR_EXISTS) printf("vec postoji %s\n", dirName);
				else printf("greska pri pravljenju\n");
			}
		} else if (choice == 2) {
			printf("u koji direktorij ides: ");
			if (scanf(" %63s", dirName) == 1) {
				status = changeDirectory(&currentDir, &stackHead, dirName);
				if (status == SUCCESS) printf("sad si u %s\n", currentDir->name);
				else printf("nema tog direktorija\n");
			}
		} else if (choice == 3) {
			status = goBackDirectory(&currentDir, &stackHead);
			if (status == SUCCESS) printf("vraceno u %s\n", currentDir->name);
			else printf("vec si na rootu\n");
		} else if (choice == 4) {
			printDirectory(currentDir);
		} else if (choice != 5) {
			printf("nema te opcije\n");
		}
	} while (choice != 5);

	freeStack(&stackHead);
	freeDirectoryTree(rootDir);
	return SUCCESS;
}

int createDirectory(const char* name, DirPosition* createdDir) {
	DirPosition newDir = (DirPosition)malloc(sizeof(Directory));
	if (!newDir) return ERROR_MALLOC;

	strncpy(newDir->name, name, MAX_NAME - 1);
	newDir->name[MAX_NAME - 1] = '\0';
	newDir->next = NULL;
	newDir->subDir = NULL;
	*createdDir = newDir;
	return SUCCESS;
}

int makeDirectory(DirPosition currentDir, const char* name) {
	DirPosition newDir = NULL;
	DirPosition temp = currentDir->subDir;
	int status = 0;

	/* provjeravamo postoji li vec isti pod-direktorij */
	while (temp != NULL) {
		if (strcmp(temp->name, name) == 0) return ERROR_EXISTS;
		temp = temp->next;
	}

	status = createDirectory(name, &newDir);
	if (status != SUCCESS) return status;

	newDir->next = currentDir->subDir;
	currentDir->subDir = newDir;
	return SUCCESS;
}

int changeDirectory(DirPosition* currentDir, StackPosition stackHead, const char* name) {
	DirPosition temp = (*currentDir)->subDir;
	while (temp != NULL) {
		if (strcmp(temp->name, name) == 0) {
			if (pushStack(stackHead, *currentDir) != SUCCESS) return ERROR_MALLOC;
			*currentDir = temp;
			return SUCCESS;
		}
		temp = temp->next;
	}
	return ERROR_NOT_FOUND;
}

int goBackDirectory(DirPosition* currentDir, StackPosition stackHead) {
	DirPosition previousDir = NULL;
	if (popStack(stackHead, &previousDir) != SUCCESS) return ERROR_NOT_FOUND;
	*currentDir = previousDir;
	return SUCCESS;
}

int printDirectory(DirPosition currentDir) {
	DirPosition temp = currentDir->subDir;
	int count = 0;

	printf("sadrzaj direktorija %s\n", currentDir->name);
	while (temp != NULL) {
		printf("  <DIR> %s\n", temp->name);
		count++;
		temp = temp->next;
	}
	if (count == 0) printf("  prazan direktorij\n");
	return count;
}

int pushStack(StackPosition stackHead, DirPosition dir) {
	StackPosition newNode = (StackPosition)malloc(sizeof(StackNode));
	if (!newNode) return ERROR_MALLOC;

	newNode->dirLevel = dir;
	newNode->next = stackHead->next;
	stackHead->next = newNode;
	return SUCCESS;
}

int popStack(StackPosition stackHead, DirPosition* poppedDir) {
	StackPosition temp = stackHead->next;
	if (!temp) return ERROR_NOT_FOUND;

	*poppedDir = temp->dirLevel;
	stackHead->next = temp->next;
	free(temp);
	return SUCCESS;
}

int freeDirectoryTree(DirPosition rootDir) {
	DirPosition sibling = NULL;
	DirPosition nextSibling = NULL;
	if (!rootDir) return SUCCESS;

	/* prvo brisemo pod-direktorije pa onda susjedne direktorije */
	freeDirectoryTree(rootDir->subDir);
	sibling = rootDir->next;
	while (sibling != NULL) {
		nextSibling = sibling->next;
		freeDirectoryTree(sibling->subDir);
		free(sibling);
		sibling = nextSibling;
	}
	free(rootDir);
	return SUCCESS;
}

int freeStack(StackPosition stackHead) {
	StackPosition temp = NULL;
	while (stackHead->next != NULL) {
		temp = stackHead->next;
		stackHead->next = temp->next;
		free(temp);
	}
	return SUCCESS;
}