#define _CRT_SECURE_NO_WARNINGS

#define MAX_SIZE (256)
#define MAX_CHR (265)

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void red() {
	printf("\033[1;31m");
}

void cyan() {
	printf("\033[0;36m");
}

void white() {
	printf("\033[0;37m");
}

/*1. MD – stvaranje novog direktorija.
2. CD DIR – ulazak u direktorij.
3. CD.. – povratak u prethodni direktorij.
4. DIR – ispis direktorija unutar trenutnog direktorija.
5. EXIT – izlazak iz programa.*/

struct Directory;
typedef struct Directory *DirPosition;
typedef struct Directory {
	char name [MAX_SIZE];
	DirPosition child;
	DirPosition siblings;
}Directory;

/*Ovdje definiramo stog (stack).

Stog služi za pamćenje prethodnih direktorija kako bismo se mogli vratiti naredbom CD...

Ima dvije varijable:
- Dir – pokazuje na direktorij koji je spremljen.
- next – pokazuje na sljedeći element stoga.*/

typedef struct stack *StackPosition;
typedef struct stack {
	DirPosition Dir;
	StackPosition next;
}Stack;

	DirPosition md(DirPosition, DirPosition);
	int dir(DirPosition);
	StackPosition MakeStack(DirPosition);
	DirPosition MakeDirectory ();
	void Remove (DirPosition);
	DirPosition ChangeDirectory(StackPosition, DirPosition);
	int PushStack(StackPosition, DirPosition);
	DirPosition PopStack(StackPosition);
	StackPosition AllocateMemoryForStack();

	/* x	    Kontrolira izvođenje while petlje
       y	    Sprema odabranu opciju iz izbornika
       stack	Pokazivač na stog
       Dir   	Pokazivač na korijenski direktorij
       current	Pokazivač na trenutno otvoreni direktorij
      element	Privremeni pokazivač za direktorij*/

	int main()
	{
		int x = 1;
		char y = { 0 };

		StackPosition stack = NULL;
		DirPosition Dir = NULL, current = NULL, element = NULL;
		printf("\n  \n");
		red();
		printf("\n                             Welcome to my code! \n");
		white();
		printf("\n     Your tree is empty and you need to write the name of directory\n");
		red();

	/*	1. Stvaraju početni direktorij.
        2. Stvaraju stog i u njega spremaju početni direktorij.
        3. Postavljaju trenutni direktorij na početni direktorij. */  

		Dir = MakeDirectory();
		stack = MakeStack(Dir);
		current = Dir;
		

		while (x)
		{
			printf("\n  \n");
			cyan();
			printf("\t\t    ______________  PLEASE CHOOSE  ______________ \n");
			white();
			printf("\n                ---------------------------------------------------  \n");
			red();
			printf("\n             *     PRESS 1:");
			white();
			printf(" MD                                      *");
			red();
			printf("\n             *     PRESS 2:");
			white();
			printf(" CD DIR                                  *");
			red();
			printf("\n             *     PRESS 3:");
			white();
			printf(" CD..                                    *");
			red();
			printf("\n             *     PRESS 4:");
			white();
			printf(" DIR                                     *");
			red();
			printf("\n             *     PRESS 5:");
			white();
			printf(" TO EXIT THE PROGRAM.                    *");
			printf("\n                ___________________________________________________\n");
			scanf(" %c", &y);

			switch (y) {
			case '1':
				element = MakeDirectory();
				current->child = md(current->child, element);
				break;
			case '2':
				element = ChangeDirectory( stack,current);
				current = element;
				break;
			case '3':
				element = PopStack(stack);
				if (!element)
					printf("It cannot go higher than root!");
				else
					current = element;
				break;
			case '4':
				dir(current);
				break;
			case '5':
				Remove(Dir);
				x = 0;
				break;
			default:
				printf("    I'm sorry, you chose the wrong option.\n");
				printf("       TRY AGAIN!");
				break;
			}
		}
		return 0;
	}

	/*Funkcija MakeStack() služi za stvaranje stoga (stacka) i 
	postavljanje početnog, odnosno korijenskog direktorija (root) na njega.*/

	StackPosition MakeStack(DirPosition root)
	{
		StackPosition newStackElement = NULL;
		newStackElement = (StackPosition)malloc(sizeof(Stack));
		if (newStackElement == NULL)
		{
			printf("Can not allocate memory!\n");
			return NULL;
		}
		newStackElement->Dir = root;
		newStackElement->next = NULL;

		return newStackElement;
	}

	DirPosition MakeDirectory()
	{
		DirPosition newDirectory = NULL;
		newDirectory = (DirPosition)malloc(sizeof(Directory));
		if (newDirectory == NULL)
		{
			printf("Can not allocate memory!\n");
			return NULL;
		}
		newDirectory->child = NULL;
		newDirectory->siblings = NULL;

		printf("\n       INSERT NAME:");
		white();
		scanf(" %s", newDirectory->name);

		return newDirectory;
	}


	DirPosition md(DirPosition current, DirPosition element)
	{

		/*Prima dva argumenta:
      - current – početak liste djece.
      - element – novi direktorij koji želimo ubaciti.
      Cilj je umetnuti direktorij u abecednom redoslijedu.*/
	  
		if (current == NULL)
			return element;

		if (strcmp(current->name, element->name) < 0)
		{
			current->siblings = md(current->siblings, element);
		}
		else if (strcmp(current->name, element->name) > 0)
		{
			element->siblings = current;
			return element;
		}
		else if (strcmp(current->name, element->name) == 0)
		{
			printf("\nThat name already exists!");
		}
		return current;
	}

	int dir(DirPosition current)
	{
		/*Provjerava ima li trenutni direktorij djece.*/
		if (!current->child)
			printf("Directory is empty!\n");

			/*Ako ima djece:
1. Prelazi na prvo dijete.
2. Ispisuje njegovo ime.
3. Prelazi na sljedećeg brata/sestru.
4. Ponavlja dok ne dođe do NULL.
Dakle, ispisuje svu djecu trenutnog direktorija, ali ne ulazi u njihovu djecu.*/

		else
		{
			current = current->child;
			while (current)
			{
				printf(" %s\n", current->name);
				current = current->siblings;
			}
		}
		return 0;
	}

	void Remove(DirPosition current)
	{
		if (!current)
			return;
		remove(current->siblings);
		remove(current->child);
		free(current);
	}

	DirPosition ChangeDirectory(StackPosition stack, DirPosition current)
	{

		/*- q – pokazivač na pronađeni direktorij.
- pom – pomoćni pokazivač za prolazak kroz listu.
- ime – ime direktorija koje korisnik traži.*/

		DirPosition q = NULL, pom = NULL;
		char  ime[MAX_CHR] = { 0 };

		/*Korisnik upisuje ime direktorija.*/
     	printf("Enter the name of the directory you want to access:\n");
		scanf(" %s", ime);

		if (current->child == NULL)
		{
			printf("Directory is empty!\n");
			return NULL;
		}
		pom = current->child;
		while (pom != NULL)
		{
			if (strcmp(pom->name, ime) == 0)
				q = pom;
			pom = pom->siblings;
		}

		/*Ovdje se trenutni direktorij sprema na stog kako bismo se kasnije mogli vratiti.*/
		PushStack(stack, current);
		return q;
	}

	/*Služi za dodavanje direktorija na stog.*/
	int PushStack(StackPosition stack, DirPosition current)
	{
		StackPosition temp = NULL;
		StackPosition p = NULL;
		p = (StackPosition)malloc(sizeof(Stack));
		if (stack->next == NULL) {
			p->Dir = current->child;
			p->next = NULL;
			stack->next = p;
		}
		else {
			temp = stack->next;
			while (temp->next != NULL) {
				temp = temp->next;
			}
			p->Dir = current;
			p->next = NULL;
			temp->next = p;
		}

		return 0;
	}

	/*Služi za vraćanje na prethodni direktorij.*/
	DirPosition PopStack(StackPosition stack)
	{
		StackPosition temp = NULL;
		temp = (StackPosition)malloc(sizeof(Stack));
		DirPosition dir = NULL;
		dir = (DirPosition)malloc(sizeof(Directory));

		if (stack == NULL || stack->next == NULL)
			return NULL;

		temp = stack->next;
		while (temp->next != NULL) {
			temp = temp->next;
		}

		dir->child = temp->Dir;

		free(temp);
		return dir;
	}

	StackPosition AllocateMemoryForStack()
	{
		StackPosition newStackElement = (StackPosition)malloc(sizeof(Directory));
		if (!newStackElement)
		{
			printf("Can not allocate memory!\n");
		}
		return newStackElement;
	}

	
	