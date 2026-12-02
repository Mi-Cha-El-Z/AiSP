#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MIN 10
#define MAX 100

typedef struct Element* Pozicija;;

struct Element {
	int broj;
	Pozicija next;
};

void push(Pozicija head) {
	Pozicija q = (Pozicija)malloc(sizeof(struct Element));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije.\n");
		return;
	}
	q->broj = rand() % 91 + 10;
	q->next = head->next;
	head->next = q;
	printf("Push: %d\n", q->broj);
}

void pop(Pozicija head) {
	Pozicija temp = head->next;
	if (temp == NULL) {
		printf("Stog je prazan.\b");
		return;
	}
	printf("Pop: %d\n", temp->broj);
	head->next = temp->next;
	free(temp);
}

void dodajURed(Pozicija head) {
	Pozicija q = (Pozicija)malloc(sizeof(struct Element));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return;
	}
	q->broj = rand() % 91 + 10;   /* 10 - 100 */
	q->next = NULL;

	while (head->next != NULL) {
		head = head->next;
	}
	head->next = q;
	printf("Dodano u red: %d\n", q->broj);
}

void skiniIzReda(Pozicija head) {
	Pozicija temp = head->next;
	if (temp == NULL) {
		printf("Red je prazan!\n");
		return;
	}
	printf("Skinuto iz reda: %d\n", temp->broj);
	head->next= temp->next;
	free(temp);
}

void ispisi(Pozicija head) {
	head = head->next;
	if (head == NULL) {
		printf("(prazno)\n");
		return;
	}
	while (head != NULL) {
		printf("%d ", head->broj);
		head = head->next;
	}
	printf("\n");
}

void obrisiListu(Pozicija head) {
	Pozicija temp;
	while (head->next != NULL) {
		temp = head->next;
		head->next = temp->next;
		free(temp);
	}
}

int main() {
	Pozicija stog = (Pozicija)malloc(sizeof(struct Element));
	Pozicija red = (Pozicija)malloc(sizeof(struct Element));
	int izbor = -1;

	if (stog == NULL || red == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return 1;
	}

	stog->next = NULL;
	red->next = NULL;

	srand((unsigned)time(NULL));
	printf("\n1 - push\n2 - pop\n3 - ispis stoga\n");
	printf("4 - dodaj u red\n5 - skini iz reda\n6 - ispis reda\n0 - izlaz\n");
	printf("Izbor: ");
	while (izbor != 0) {
		scanf("%d", &izbor);

		switch (izbor) {
		case 1: push(stog); break;
		case 2: pop(stog); break;
		case 3: ispisi(stog); break;
		case 4: dodajURed(red); break;
		case 5: skiniIzReda(red); break;
		case 6: ispisi(red); break;
		}
	}

	obrisiListu(stog);
	obrisiListu(red);
	free(stog);
	free(red);

	return 0;
}
