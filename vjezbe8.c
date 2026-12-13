#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

/*
   Napisati program koji omogucava rad s binarnim stablom pretrazivanja.
   Omoguciti unosenje novog elementa, ispis (inorder, preorder, 
   postorder i level order),
   brisanje i pronalazenje nekog elementa.
*/

#define SUCCESS (0)
#define ERROR_MALLOC (-1)
#define ERROR_NOT_FOUND (1)
#define ERROR_DUPLICATE (2)

struct _Node;
typedef struct _Node* TreePosition;
typedef struct _Node {
	int value;
	TreePosition left;
	TreePosition right;
} Node;

struct _QueueNode;
typedef struct _QueueNode* QueuePosition;
typedef struct _QueueNode {
	TreePosition treeNode;
	QueuePosition next;
} QueueNode;

int createNode(int value, TreePosition* createdNode);
int insertNode(TreePosition* root, int value);
int searchNode(TreePosition root, int value, TreePosition* foundNode);
int deleteNode(TreePosition* root, int value);
int findMinNode(TreePosition root, TreePosition* minNode);
int printInorder(TreePosition root);
int printPreorder(TreePosition root);
int printPostorder(TreePosition root);
int printLevelOrder(TreePosition root);
int enqueue(QueuePosition queueHead, TreePosition treeNode);
int dequeue(QueuePosition queueHead, TreePosition* treeNode);
int freeTree(TreePosition root);
int freeQueue(QueuePosition queueHead);

int main() {
	TreePosition root = NULL;
	TreePosition found = NULL;
	int choice = 0;
	int value = 0;
	int status = 0;

	do {
		printf("\n1-unos  2-trazi  3-brisi  4-inorder  5-preorder  6-postorder  7-level  8-izlaz\nsta biras: ");
		if (scanf(" %d", &choice) != 1) {
			while (getchar() != '\n') {}
			printf("krivi unos, probaj opet\n");
			choice = 0;
			continue;
		}

		if (choice == 1) {
			printf("vrijednost: ");
			if (scanf(" %d", &value) == 1) {
				status = insertNode(&root, value);
				if (status == SUCCESS) printf("ubacen %d\n", value);
				else if (status == ERROR_DUPLICATE) printf("%d vec postoji u stablu\n", value);
				else printf("greska pri alokaciji\n");
			}
		} else if (choice == 2) {
			printf("koji broj trazis: ");
			if (scanf(" %d", &value) == 1) {
				found = NULL;
				status = searchNode(root, value, &found);
				if (status == SUCCESS && found != NULL) printf("pronadjen %d\n", found->value);
				else printf("nema %d u stablu\n", value);
			}
		} else if (choice == 3) {
			printf("koji broj brises: ");
			if (scanf(" %d", &value) == 1) {
				status = deleteNode(&root, value);
				if (status == SUCCESS) printf("obrisan %d\n", value);
				else printf("nema %d za obrisat\n", value);
			}
		} else if (choice == 4) {
			printf("inorder: ");
			printInorder(root);
			printf("\n");
		} else if (choice == 5) {
			printf("preorder: ");
			printPreorder(root);
			printf("\n");
		} else if (choice == 6) {
			printf("postorder: ");
			printPostorder(root);
			printf("\n");
		} else if (choice == 7) {
			printf("level order: ");
			printLevelOrder(root);
			printf("\n");
		} else if (choice != 8) {
			printf("nema te opcije\n");
		}
	} while (choice != 8);

	freeTree(root);
	return SUCCESS;
}

int createNode(int value, TreePosition* createdNode) {
	TreePosition newNode = (TreePosition)malloc(sizeof(Node));
	if (!newNode) return ERROR_MALLOC;

	newNode->value = value;
	newNode->left = NULL;
	newNode->right = NULL;
	*createdNode = newNode;
	return SUCCESS;
}

int insertNode(TreePosition* root, int value) {
	if (*root == NULL) return createNode(value, root);

	if (value < (*root)->value) return insertNode(&(*root)->left, value);
	if (value > (*root)->value) return insertNode(&(*root)->right, value);

	return ERROR_DUPLICATE;
}

int searchNode(TreePosition root, int value, TreePosition* foundNode) {
	if (!root) return ERROR_NOT_FOUND;

	if (value == root->value) {
		*foundNode = root;
		return SUCCESS;
	}
	if (value < root->value) return searchNode(root->left, value, foundNode);
	return searchNode(root->right, value, foundNode);
}

int findMinNode(TreePosition root, TreePosition* minNode) {
	if (!root) return ERROR_NOT_FOUND;

	while (root->left != NULL) root = root->left;
	*minNode = root;
	return SUCCESS;
}

int deleteNode(TreePosition* root, int value) {
	TreePosition temp = NULL;
	TreePosition minRight = NULL;

	if (!(*root)) return ERROR_NOT_FOUND;

	if (value < (*root)->value) return deleteNode(&(*root)->left, value);
	if (value > (*root)->value) return deleteNode(&(*root)->right, value);

	/* slucaj 0 ili 1 dijete */
	if ((*root)->left == NULL) {
		temp = (*root)->right;
		free(*root);
		*root = temp;
		return SUCCESS;
	}
	if ((*root)->right == NULL) {
		temp = (*root)->left;
		free(*root);
		*root = temp;
		return SUCCESS;
	}

	/* slucaj 2 djeteta: mijenjamo s najmanjim u desnom podstablu */
	if (findMinNode((*root)->right, &minRight) != SUCCESS) return ERROR_NOT_FOUND;
	(*root)->value = minRight->value;
	return deleteNode(&(*root)->right, minRight->value);
}

int printInorder(TreePosition root) {
	if (!root) return SUCCESS;
	printInorder(root->left);
	printf("%d ", root->value);
	printInorder(root->right);
	return SUCCESS;
}

int printPreorder(TreePosition root) {
	if (!root) return SUCCESS;
	printf("%d ", root->value);
	printPreorder(root->left);
	printPreorder(root->right);
	return SUCCESS;
}

int printPostorder(TreePosition root) {
	if (!root) return SUCCESS;
	printPostorder(root->left);
	printPostorder(root->right);
	printf("%d ", root->value);
	return SUCCESS;
}

int enqueue(QueuePosition queueHead, TreePosition treeNode) {
	QueuePosition newNode = (QueuePosition)malloc(sizeof(QueueNode));
	QueuePosition temp = queueHead;
	if (!newNode) return ERROR_MALLOC;

	newNode->treeNode = treeNode;
	newNode->next = NULL;

	while (temp->next != NULL) temp = temp->next;
	temp->next = newNode;
	return SUCCESS;
}

int dequeue(QueuePosition queueHead, TreePosition* treeNode) {
	QueuePosition temp = queueHead->next;
	if (!temp) return ERROR_NOT_FOUND;

	*treeNode = temp->treeNode;
	queueHead->next = temp->next;
	free(temp);
	return SUCCESS;
}

int freeQueue(QueuePosition queueHead) {
	QueuePosition temp = NULL;
	while (queueHead->next != NULL) {
		temp = queueHead->next;
		queueHead->next = temp->next;
		free(temp);
	}
	return SUCCESS;
}

int printLevelOrder(TreePosition root) {
	QueueNode queueHead = { NULL, NULL };
	TreePosition current = NULL;

	if (!root) {
		printf("prazno stablo");
		return SUCCESS;
	}

	if (enqueue(&queueHead, root) != SUCCESS) {
		freeQueue(&queueHead);
		return ERROR_MALLOC;
	}

	while (dequeue(&queueHead, &current) == SUCCESS) {
		printf("%d ", current->value);
		if (current->left != NULL) {
			if (enqueue(&queueHead, current->left) != SUCCESS) {
				freeQueue(&queueHead);
				return ERROR_MALLOC;
			}
		}
		if (current->right != NULL) {
			if (enqueue(&queueHead, current->right) != SUCCESS) {
				freeQueue(&queueHead);
				return ERROR_MALLOC;
			}
		}
	}

	return SUCCESS;
}

int freeTree(TreePosition root) {
	if (!root) return SUCCESS;
	freeTree(root->left);
	freeTree(root->right);
	free(root);
	return SUCCESS;
}