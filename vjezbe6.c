#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS (0)
#define ERROR_GENERAL (-1)
#define ERROR_MALLOC (-2)
#define ERROR_FILE (-3)
#define MAX_LINE (1024)
#define MAX_NAME (64)
#define DATE_LEN (11)

struct _Article;
typedef struct _Article* ArticlePosition;
typedef struct _Article {
	char name[MAX_NAME];
	int quantity;
	double price;
	ArticlePosition next;
} Article;

struct _Bill;
typedef struct _Bill* BillPosition;
typedef struct _Bill {
	char date[DATE_LEN];
	ArticlePosition articleHead;
	BillPosition next;
} Bill;

int readBillsFile(BillPosition billHead);
int readSingleBill(const char* fileName, BillPosition billHead);
int insertBillSorted(BillPosition billHead, const char* date, BillPosition* createdBill);
int insertArticleSorted(ArticlePosition articleHead, const char* name, int quantity, double price);
int printBills(BillPosition billHead);
int queryPeriodAndArticle(BillPosition billHead);
int deleteAllBills(BillPosition billHead);

int main() {
	Bill billHead = { "", NULL, NULL };
	int status = 0;

	status = readBillsFile(&billHead);
	if (status != SUCCESS) {
		deleteAllBills(&billHead);
		return status;
	}

	printBills(&billHead);
	queryPeriodAndArticle(&billHead);
	deleteAllBills(&billHead);

	return SUCCESS;
}

int readBillsFile(BillPosition billHead) {
	FILE* fp = NULL;
	char buffer[MAX_LINE] = { 0 };
	char singleBillFile[MAX_NAME] = { 0 };
	int status = 0;

	fp = fopen("racuni.txt", "r");
	if (!fp) {
		perror("Greska pri otvaranju racuni.txt");
		return ERROR_FILE;
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		if (sscanf(buffer, " %63s", singleBillFile) == 1) {
			status = readSingleBill(singleBillFile, billHead);
			if (status != SUCCESS) {
				fclose(fp);
				return status;
			}
		}
	}

	fclose(fp);
	return SUCCESS;
}

int readSingleBill(const char* fileName, BillPosition billHead) {
	FILE* fp = NULL;
	char buffer[MAX_LINE] = { 0 };
	char date[DATE_LEN] = { 0 };
	char articleName[MAX_NAME] = { 0 };
	int quantity = 0;
	double price = 0.0;
	BillPosition currentBill = NULL;

	fp = fopen(fileName, "r");
	if (!fp) {
		perror("Greska pri otvaranju datoteke racuna");
		return ERROR_FILE;
	}

	/* Prvi red je datum u formatu YYYY-MM-DD, a svaki sljedeci je: naziv, kolicina, cijena */
	if (fgets(buffer, sizeof(buffer), fp) == NULL || sscanf(buffer, " %10s", date) != 1) {
		fclose(fp);
		return ERROR_GENERAL;
	}
	if (insertBillSorted(billHead, date, &currentBill) != SUCCESS) {
		fclose(fp);
		return ERROR_MALLOC;
	}
	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		if (sscanf(buffer, " %63[^,] , %d , %lf", articleName, &quantity, &price) == 3) {
			if (insertArticleSorted(currentBill->articleHead, articleName, quantity, price) != SUCCESS) {
				fclose(fp);
				return ERROR_MALLOC;
			}
		}
	}

	fclose(fp);
	return SUCCESS;
}

int insertBillSorted(BillPosition billHead, const char* date, BillPosition* createdBill) {
	BillPosition newBill = NULL;
	ArticlePosition dummyHead = NULL;
	BillPosition current = billHead;

	newBill = (BillPosition)malloc(sizeof(Bill));
	dummyHead = (ArticlePosition)malloc(sizeof(Article));
	if (!newBill || !dummyHead) {
		free(newBill);
		free(dummyHead);
		return ERROR_MALLOC;
	}

	strcpy(newBill->date, date);
	dummyHead->next = NULL;
	newBill->articleHead = dummyHead;

	/* YYYY-MM-DD format omogucuje kronolosko sortiranje preko strcmp */
	while (current->next != NULL && strcmp(current->next->date, newBill->date) < 0) {
		current = current->next;
	}
	newBill->next = current->next;
	current->next = newBill;
	*createdBill = newBill;

	return SUCCESS;
}

int insertArticleSorted(ArticlePosition articleHead, const char* name, int quantity, double price) {
	ArticlePosition newArticle = NULL;
	ArticlePosition current = articleHead;

	newArticle = (ArticlePosition)malloc(sizeof(Article));
	if (!newArticle) {
		return ERROR_MALLOC;
	}

	strcpy(newArticle->name, name);
	newArticle->quantity = quantity;
	newArticle->price = price;

	while (current->next != NULL && strcmp(current->next->name, newArticle->name) < 0) {
		current = current->next;
	}
	newArticle->next = current->next;
	current->next = newArticle;

	return SUCCESS;
}

int printBills(BillPosition billHead) {
	BillPosition currentBill = billHead->next;
	ArticlePosition currentArticle = NULL;

	while (currentBill != NULL) {
		printf("Datum: %s\n", currentBill->date);
		currentArticle = currentBill->articleHead->next;
		while (currentArticle != NULL) {
			printf("   %s - %d x %.2lf\n", currentArticle->name, currentArticle->quantity, currentArticle->price);
			currentArticle = currentArticle->next;
		}
		currentBill = currentBill->next;
	}
	return SUCCESS;
}

int queryPeriodAndArticle(BillPosition billHead) {
	char targetArticle[MAX_NAME] = { 0 };
	char startDate[DATE_LEN] = { 0 };
	char endDate[DATE_LEN] = { 0 };
	BillPosition currentBill = billHead->next;
	ArticlePosition currentArticle = NULL;
	int totalQuantity = 0;
	double totalSpent = 0.0;

	printf("Unesi naziv artikla, pocetni i zavrsni datum (YYYY-MM-DD): ");
	if (scanf(" %63[^,\n] %10s %10s", targetArticle, startDate, endDate) != 3) {
		return ERROR_GENERAL;
	}

	while (currentBill != NULL && strcmp(currentBill->date, endDate) <= 0) {
		if (strcmp(currentBill->date, startDate) >= 0) {
			currentArticle = currentBill->articleHead->next;
			while (currentArticle != NULL) {
				if (strcmp(currentArticle->name, targetArticle) == 0) {
					totalQuantity += currentArticle->quantity;
					totalSpent += currentArticle->quantity * currentArticle->price;
				}
				currentArticle = currentArticle->next;
			}
		}
		currentBill = currentBill->next;
	}

	printf("Kolicina: %d | Ukupno potroseno: %.2lf\n", totalQuantity, totalSpent);
	return SUCCESS;
}

int deleteAllBills(BillPosition billHead) {
	BillPosition tempBill = NULL;
	ArticlePosition tempArticle = NULL;

	while (billHead->next != NULL) {
		tempBill = billHead->next;
		billHead->next = tempBill->next;
		while (tempBill->articleHead->next != NULL) {
			tempArticle = tempBill->articleHead->next;
			tempBill->articleHead->next = tempArticle->next;
			free(tempArticle);
		}
		free(tempBill->articleHead);
		free(tempBill);
	}
	return SUCCESS;
}