#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct Element* Pozicija;
struct Element {
	int broj;
	int prioritet;
	Pozicija next;
};

Pozicija noviElem(int broj, int prioritet) {
	Pozicija q = (Pozicija)malloc(sizeof(struct Element));
	q->broj = broj;
	q->prioritet = prioritet;
	q->next = NULL;
	return q;
}

int skini(Pozicija head) {
	Pozicija q = head->next;
	if (q == NULL) {
		printf("Prazno.\n");
		return 0;
	}
	printf("Skinuto: %d (prioritet %d - za stog je 0)\n", q->broj, q->prioritet);
	head->next = q->next;
	free(q);
	return 1;
}

void ispisi(Pozicija head) {
	Pozicija p = head->next;
	while (p != NULL) {
		printf("%d/%d\n", p->broj, p->prioritet);
		p = p->next;
	}
}

void push(Pozicija head, int broj, int* brojac, int max) {
	Pozicija p = head;
	Pozicija q = noviElem(broj, 0);

	if (*brojac == max) {
		while (p->next->next != NULL) {
			p = p->next;
		}

		free(p->next);
		p->next = NULL;

		(*brojac)--;
	}

	q->next = head->next;
	head->next = q;

	(*brojac)++;
}

void dodaj(Pozicija head, int broj, int prioritet) {
	Pozicija p = head;
	Pozicija q = noviElem(broj, prioritet);

	while (p->next != NULL && p->next->prioritet >= prioritet)
		p = p->next;

	q->next = p->next;
	p->next = q;
}

void oslobodi(Pozicija head) {
	Pozicija temp;
	while (head != NULL) {
		temp = head->next;
		free(head);
		head = temp;
	}
}

int main() {
	int max;
	int brojac = 0;
	int izbor = -1;
	int prioritet, broj;
	printf("Maksimalan broj elemenata na stogu: ");
	scanf("%d", &max);
	Pozicija stog = noviElem(0, 0);
	Pozicija red = noviElem(0, 0);

	srand((unsigned)time(NULL));

	while (izbor != 0) {
		printf("\n1 -push, 2 - pop, 3 - dodaj u red, 4 - skini iz reda, 0 - izlaz\n");
		scanf("%d", &izbor);

		if (izbor == 1) {
			broj = rand() % 91 + 10;
			printf("Push: %d\n", broj);
			push(stog, broj, &brojac, max);
			ispisi(stog);
		}
		else if (izbor == 2) {
			if (skini(stog)) {
				brojac--;
			}
			ispisi(stog);
		}
		else if (izbor == 3) {
			broj = rand() % 91 + 10;
			prioritet = rand() % 5 + 1;
			printf("Dodano %d - prioritet %d\n", broj, prioritet);
			dodaj(red, broj, prioritet);
			ispisi(red);
		}
		else if (izbor == 4) {
			skini(red);
			ispisi(red);
		}
	}

	oslobodi(stog);
	oslobodi(red);
	return 0;
}