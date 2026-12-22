#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct Stog* Pozicija;

struct Stog {
	double broj;
	Pozicija next;
};

Pozicija noviElem(double broj) {
	Pozicija q = (Pozicija)malloc(sizeof(struct Stog));

	if (q == NULL)
		return NULL;

	q->broj = broj;
	q->next = NULL;

	return q;
}

void push(Pozicija head, double broj) {
	Pozicija q = noviElem(broj);

	if (q == NULL)
		return;

	q->next = head->next;
	head->next = q;
}

double pop(Pozicija head) {
	Pozicija q = head->next;
	double broj = q->broj;

	head->next = q->next;
	free(q);

	return broj;
}

int prioritet(char op) {
	if (op == '*' || op == '/')
		return 2;

	if (op == '+' || op == '-')
		return 1;

	return 0;
}

int infiksUPostfiks(char* infiks, char* postfiks) {
	Pozicija operatori = noviElem(0);
	int i, k = 0;
	char c;

	if (operatori == NULL)
		return 0;

	for (i = 0; infiks[i] != '\0'; i++) {
		c = infiks[i];

		if (isspace((unsigned char)c))
			continue;

		if (isdigit((unsigned char)c)) {
			while (isdigit((unsigned char)infiks[i])) {
				postfiks[k++] = infiks[i++];
			}

			postfiks[k++] = ' ';
			i--;
		}

		else if (c == '(') {
			push(operatori, c);
		}

		else if (c == ')') {
			while (operatori->next != NULL &&
				operatori->next->broj != '(') {
				postfiks[k++] = (char)pop(operatori);
				postfiks[k++] = ' ';
			}

			if (operatori->next == NULL) {
				free(operatori);
				return 0;
			}

			pop(operatori);
		}

		else if (c == '+' || c == '-' || c == '*' || c == '/') {
			while (operatori->next != NULL &&
				operatori->next->broj != '(' &&
				prioritet((char)operatori->next->broj) >= prioritet(c)) {

				postfiks[k++] = (char)pop(operatori);
				postfiks[k++] = ' ';
			}

			push(operatori, c);
		}
		else {
			free(operatori);
			return 0;
		}
	}

	while (operatori->next != NULL) {
		if (operatori->next->broj == '(') {
			free(operatori);
			return 0;
		}

		postfiks[k++] = (char)pop(operatori);
		postfiks[k++] = ' ';
	}

	postfiks[k] = '\0';

	free(operatori);

	return 1;
}

int izracunaj(char* postfiks, double* rezultat) {
	Pozicija brojevi = noviElem(0);
	char* token;
	char* kraj;
	double a, b, broj;

	if (brojevi == NULL)
		return 0;

	token = strtok(postfiks, " ");

	while (token != NULL) {

		if (isdigit((unsigned char)token[0])) {
			broj = strtod(token, &kraj);

			if (*kraj != '\0') {
				free(brojevi);
				return 0;
			}

			push(brojevi, broj);
		}
		else if (strlen(token) == 1) {

			if (brojevi->next == NULL ||
				brojevi->next->next == NULL) {
				free(brojevi);
				return 0;
			}

			b = pop(brojevi);
			a = pop(brojevi);

			switch (token[0]) {
			case '+':
				push(brojevi, a + b);
				break;

			case '-':
				push(brojevi, a - b);
				break;

			case '*':
				push(brojevi, a * b);
				break;

			case '/':
				if (b == 0) {
					free(brojevi);
					return 0;
				}

				push(brojevi, a / b);
				break;

			default:
				free(brojevi);
				return 0;
			}
		}
		else {
			free(brojevi);
			return 0;
		}

		token = strtok(NULL, " ");
	}

	if (brojevi->next == NULL ||
		brojevi->next->next != NULL) {
		free(brojevi);
		return 0;
	}

	*rezultat = pop(brojevi);

	free(brojevi);

	return 1;
}

int main() {
	FILE* fp;

	char infiks[200];
	char postfiks[400];

	double rezultat;

	printf("Unesi infiksni izraz: ");
	fgets(infiks, 200, stdin);

	infiks[strcspn(infiks, "\n")] = '\0';

	fp = fopen("infiks.txt", "w");

	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return 1;
	}

	fprintf(fp, "%s", infiks);
	fclose(fp);

	if (!infiksUPostfiks(infiks, postfiks)) {
		printf("Neispravan infiksni izraz!\n");
		return 1;
	}

	fp = fopen("postfiks.txt", "w");

	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return 1;
	}

	fprintf(fp, "%s", postfiks);
	fclose(fp);

	/* citanje postfiksa iz datoteke */
	fp = fopen("postfiks.txt", "r");

	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return 1;
	}

	fgets(postfiks, 400, fp);
	fclose(fp);

	printf("\nInfiksni izraz: %s\n", infiks);
	printf("Postfiksni izraz: %s\n", postfiks);

	if (!izracunaj(postfiks, &rezultat)) {
		printf("Greska pri racunanju izraza!\n");
		return 1;
	}

	printf("Rezultat: %.2lf\n", rezultat);

	return 0;
}