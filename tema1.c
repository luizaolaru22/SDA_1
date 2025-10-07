// OLARU Elena-Luiza - 312 CC
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

FILE *fout;

//Definirea structurii unei pagini
typedef struct page {
	int id;
	char url[50];
	char *description;
} page;

//Structura pentru un nod din stiva
typedef struct stack_nod {
	//un nod contine un pointer catre o pagina
	page *object;
	struct stack_nod *next;
} stack_nod;

//Structura pentru stiva
typedef struct stack {
	stack_nod *top;
} stack;

//Functie pentru initializarea stivei
stack *initializare_stiva(void)
{
	stack *s = (stack *)malloc(sizeof(stack));
	s->top = NULL;

	return s;
}

//Definirea structurii unui tab
typedef struct tab {
	int id;
	page *currentPage;
	stack *backwardStack;
	stack *forwardStack;
} tab;

//Structura pentru un nod din lista dubla circulara
typedef struct tab_nod {
	//este un pointer la un tab
	tab *data;
	struct tab_nod *prev, *next;
} tab_nod;

//Structura pentru lista intreaga de taburi
typedef struct tabsList {
	//nodul de la capatul listei
	tab_nod *santinela;
} tabsList;

//Definirea structurii unui browser
typedef struct browser {
	tab *current;
	tabsList list;
} browser;

//Functie pentru initializarea santinelei
void initializare_santinela(tabsList *list)
{
	list->santinela = (tab_nod *)malloc(sizeof(tab_nod));
	list->santinela->data = NULL;
	//Lista este initial vida, iar santinela pointeaza catre ea insasi
	list->santinela->next = list->santinela;
	list->santinela->prev = list->santinela;
}

//Functie pentru crearea paginii implicite
page *initializare_pagina(void)
{
	page *p = (page *)malloc(sizeof(page));
	p->id = 0;
	strcpy(p->url, "https://acs.pub.ro/");
	char *text = "Computer Science";
	//Alocam memorie pentru descriere
	p->description = malloc(strlen(text) + 1);
	strcpy(p->description, text);

	return p;
}

//Functie care initializeaza un tab si pagina acestuia devine pagina implicita
tab *initializare_tab(int id_tab)
{
	tab *new_tab = malloc(sizeof(tab));
	new_tab->id = id_tab;
	//Seteaza pagina implicita
	new_tab->currentPage = initializare_pagina();
	new_tab->backwardStack = initializare_stiva();
	new_tab->forwardStack = initializare_stiva();

	return new_tab;
}

//Functie pentru initializarea browserului
//Creeaza un browser cu un tab initial cu id = 0 si pagina implicita
browser *initializare_browser(void)
{
	browser *b = (browser *)malloc(sizeof(browser));
	initializare_santinela(&(b->list));
	//Creeaza tabul initial ci id = 0
	tab *t0 = initializare_tab(0);
	//Seteaza tabul curent
	b->current = t0;
	tab_nod *nod = (tab_nod *)malloc(sizeof(tab_nod));
	nod->data = t0;
	nod->next = b->list.santinela;
	nod->prev = b->list.santinela;
	b->list.santinela->next = nod;
	b->list.santinela->prev = nod;

	return b;
}

//Implementarea operatiei NEW_TAB
//Adauga un tab nou la sfarsitul listei si il seteaza ca tab curent
void NEW_TAB(browser *b, int *id_next)
{
	//Creaza un tab nou cu id-ul urmator
	tab *new = initializare_tab(*id_next);
	//Incrementeaza id-ul pentru tabul urmator
	(*id_next)++;
	tab_nod *nod = (tab_nod *)malloc(sizeof(tab_nod));
	nod->data = new;
	//Adauga la sfarsitul listei
	nod->next = b->list.santinela;
	nod->prev = b->list.santinela->prev;
	b->list.santinela->prev->next = nod;
	b->list.santinela->prev = nod;
	//Seteaza noul tab ca tab curent
	b->current = new;
}

//Functie pentru cautarea pozitiei tabului curent
//Returneaza NULL daca tabul nu este gasit
tab_nod *cautare(browser *b)
{
	tab_nod *start = b->list.santinela;
	for (tab_nod *i = start->next; i != start; i = i->next) {
		if (i->data == b->current) {
			return i;
		}
	}
	return NULL;
}

//Implementarea operatiei Print
//Afiseaza id-urile tuturor taburilor incepand de la tabul curent
//si afiseaza descrierea paginii curente
void PRINT(browser *b)
{
	tab_nod *p = cautare(b);
	if (p) {
		tab_nod *i = p;
		do {
			fprintf(fout, "%d ", i->data->id);
			i = i->next;
			if (i == b->list.santinela) {
				//Sare peste santinela
				i = i->next;
			}
		} while (i != p);
		fprintf(fout, "\n");
		fprintf(fout, "%s\n", b->current->currentPage->description);
	} else
		fprintf(fout, "403 Forbidden\n");
}

// Implementarea operatiei CLOSE
//Inchide tabul curent si seteaza ca tab curent tabul din stanga
//Nu permite inchiderea tabului cu id = 0
void CLOSE(browser *b)
{
	tab_nod *primul_tab = cautare(b);
	if (!primul_tab) {
		return;
	}
	if (primul_tab->data->id == 0) {
		fprintf(fout, "403 Forbidden\n");
		return;
	}

	tab_nod *left_tab = primul_tab->prev;
	tab_nod *right_tab = primul_tab->next;
	if (left_tab == b->list.santinela) {
		//Sarim peste santinela
		left_tab = left_tab->prev;
	}
	//Seteaza tabul din stanga ca tab curent
	b->current = left_tab->data;
	//Elimina tabul curent din lista
	left_tab->next = right_tab;
	right_tab->prev = left_tab;

	//Elibereaza memoria stivei forward
	stack_nod *tmp = primul_tab->data->forwardStack->top;
	while (tmp) {
		stack_nod *aux = tmp;
		tmp = tmp->next;
		if (aux->object->description) {
			free(aux->object->description);
			aux->object->description = NULL;
		}
		if (aux->object) {
			free(aux->object);
			aux->object = NULL;
		}
		if (aux) {
			free(aux);
			aux = NULL;
		}
	}
	if (tmp) {
		free(tmp);
		tmp = NULL;
	}

	//Elibereaza memoria stivei backward
	tmp = primul_tab->data->backwardStack->top;
	while (tmp) {
		stack_nod *aux = tmp;
		tmp = tmp->next;
		if (aux->object->description) {
			free(aux->object->description);
			aux->object->description = NULL;
		}
		if (aux->object) {
			free(aux->object);
			aux->object = NULL;
		}
		if (aux) {
			free(aux);
			aux = NULL;
		}
	}
	if (tmp) {
		free(tmp);
		tmp = NULL;
	}

	//Elibereaza memoria paginii curente
	if (primul_tab->data->currentPage->description) {
		free(primul_tab->data->currentPage->description);
		primul_tab->data->currentPage->description = NULL;
	}
	if (primul_tab->data->currentPage) {
		free(primul_tab->data->currentPage);
		primul_tab->data->currentPage = NULL;
	}

	//Elibereaza memoria stivelor si tabului
	if (primul_tab->data->forwardStack) {
		free(primul_tab->data->forwardStack);
		primul_tab->data->forwardStack = NULL;
	}
	if (primul_tab->data->backwardStack) {
		free(primul_tab->data->backwardStack);
		primul_tab->data->backwardStack = NULL;
	}
	if (primul_tab->data) {
		free(primul_tab->data);
		primul_tab->data = NULL;
	}
	if (primul_tab) {
		free(primul_tab);
		primul_tab = NULL;
	}
}

//Implementarea operatiei OPEN
//Deschide tabul cu id-ul specificat si il seteaza ca tab curent
void OPEN(browser *b, int id)
{
	tab_nod *start = b->list.santinela;
	tab_nod *found_nod = NULL;
	for (tab_nod *i = start->next; i != start; i = i->next) {
		if (i->data->id == id) {
			found_nod = i;
			break;
		}
	}
	if (found_nod) {
		//Seteaza tabul curent ca tab gasit
		b->current = found_nod->data;
	} else {
		//In cazul in care tabul nu exista, se afiseaza un mesaj de eroare
		fprintf(fout, "403 Forbidden\n");
	}
}

//Implementarea operatiei NEXT
//Deschide tabul urmator in lista si il seteaza ca tab curent
void NEXT(browser *b)
{
	tab_nod *nod_cautat = cautare(b);
	tab_nod *nod_next = nod_cautat->next;
	if (nod_next == b->list.santinela) {
		//Sarim peste santinela
		nod_next = nod_next->next;
	}
	//Seteaza tabul urmatorca tab curent
	b->current = nod_next->data;
}

//Implementarea operatiei PREV
//Deschide tabul anterior in lista si il seteaza ca tab curent
void PREV(browser *b)
{
	tab_nod *nod_cautat = cautare(b);
	tab_nod *nod_prev = nod_cautat->prev;
	if (nod_prev == b->list.santinela) {
		//Sarim peste santinela
		nod_prev = nod_prev->prev;
	}
	//Seteaza tabul anterior ca tab curent
	b->current = nod_prev->data;
}

//Functie pentru cautarea unei pagini dupa id in vectorul de pagini
//Marcheaza pagina ca folosita prin array-ul freed
page *pagina_cautata(page *v[], int nr, int id, int *freed)
{
	int i = 0;
	while (i != nr) {
		if (v[i]->id == id) {
			//Marcheaza pagina ca folosita
			freed[i] = 1;
			return v[i];
		}
		i++;
	}
	return NULL;
}

//Functie pentru adaugarea unei pagini in stiva
void adaugare_stiva(stack *s, page *p)
{
	stack_nod *nod_nou = (stack_nod *)malloc(sizeof(stack_nod));
	nod_nou->object = p;
	//Adaugam la inceputul stivei
	nod_nou->next = s->top;
	s->top = nod_nou;
}

//Functie pentru stergerea tuturor elementelor din stiva
void stergere_stiva(stack *s)
{
	while (s->top) {
		stack_nod *tmp = s->top;
		s->top = s->top->next;
		if (tmp) {
			//Eliberam memoria elementului pe care il stergem
			free(tmp);
			tmp = NULL;
		}
	}
}

//Implementarea operatiei PAGE
//Deschide o pagina cu id-ul specificat in tabul curent
void PAGE(browser *b, page *v[], int nr, int id, int *freed)
{
	page *p = pagina_cautata(v, nr, id, freed);
	if (!p) {
		//Daca pagina nu exista, afisam un mesaj de eroare
		fprintf(fout, "403 Forbidden\n");
		return;
	}
	//Adaugam pagina curenta in stiva backward
	adaugare_stiva(b->current->backwardStack, b->current->currentPage);
	//Goleste stiva forward
	stergere_stiva(b->current->forwardStack);
	//Seteaza noua pagina ca pagina curenta
	b->current->currentPage = p;
}

//Functie pentru extragerea unui element din stiva
page *extrage_element_stiva(stack *s)
{
	if (!s->top) {
		return NULL;
	}
	page *p = s->top->object;
	stack_nod *tmp = s->top;
	//Muta top la elementul urmator
	s->top = s->top->next;
	if (tmp) {
		free(tmp);
		tmp = NULL;
	}
	return p;
}

//Implementarea operatiei BACkWARD
//Navigheaza la pagina anterioara din stiva backward
void BACKWARD(browser *b)
{
	if (!b->current->backwardStack->top) {
		//Daca stiva backward este goala, afisam un mesaj de eroare
		fprintf(fout, "403 Forbidden\n");
		return;
	}
	page *page_prev = extrage_element_stiva(b->current->backwardStack);
	//Adauga pagina curenta in stiva forward
	adaugare_stiva(b->current->forwardStack, b->current->currentPage);
	//Seteaza pagina extrasa ca pagina curenta
	b->current->currentPage = page_prev;
}

//Implementarea operatiei FORWARD
//Navigheaza la pagina urmatoare din stiva forward
void FORWARD(browser *b)
{
	if (!b->current->forwardStack->top) {
		//Daca stiva forward este goala, afisam un mesaj de eroare
		fprintf(fout, "403 Forbidden\n");
		return;
	}
	page *page_next = extrage_element_stiva(b->current->forwardStack);
	//Adauga pagina curenta in stiva backward
	adaugare_stiva(b->current->backwardStack, b->current->currentPage);
	//Seteaza pagina extrasa ca pagina curenta
	b->current->currentPage = page_next;
}

//Implementarea operatiei PRINT_HISTORY
//Afiseaza istoricul de navigare pentru un tab specificat
void PRINT_HISTORY(browser *b, int id)
{
	tab_nod *start = b->list.santinela;
	tab_nod *tab_gasit = NULL;
	tab_nod *i = start;

	//Gasim tabul cu id-ul specificat
	for (i = start->next; i != start; i = i->next) {
		if (i->data->id == id) {
			tab_gasit = i;
			break;
		}
	}

	if (!tab_gasit) {
		//Daca tabul nu exista, se afiseaza un mesaj de eroarfe
		fprintf(fout, "403 Forbidden\n");
		return;
	}

	//Pentru a afisa corect stiva forward C.n ordinea adaugarii
	//trebuie sa o inversam mai intai
	stack *stiva_temp = initializare_stiva();
	stack_nod *nod_curent = tab_gasit->data->forwardStack->top;

	// Copiem elementele C.n stiva temporara (se vor inversa)
	while (nod_curent) {
		adaugare_stiva(stiva_temp, nod_curent->object);
		nod_curent = nod_curent->next;
	}

	//Inversam din nou pentru a avea ordinea corecta
	stack *stiva_afisare = initializare_stiva();
	nod_curent = stiva_temp->top;

	while (nod_curent) {
		adaugare_stiva(stiva_afisare, nod_curent->object);
		nod_curent = nod_curent->next;
	}

	// Afisam elementele din stiva forward (de la primul adaugat)
	stack_nod *j = stiva_afisare->top;
	while (j) {
		fprintf(fout, "%s ", j->object->url);
		j = j->next;
	}
	fprintf(fout, "\n");

	//Afisam pagina curenta
	fprintf(fout, "%s\n", tab_gasit->data->currentPage->url);

	//Afisam stiva backward
	stack_nod *p = tab_gasit->data->backwardStack->top;
	while (p) {
		fprintf(fout, "%s ", p->object->url);
		p = p->next;
	}
	fprintf(fout, "\n");

	//Eliberam memoria stivelor temporare
	stergere_stiva(stiva_temp);
	if (stiva_temp) {
		free(stiva_temp);
		stiva_temp = NULL;
	}
	stergere_stiva(stiva_afisare);
	if (stiva_afisare) {
		free(stiva_afisare);
		stiva_afisare = NULL;
	}
}

//Functie pentru eliberarea completa a memoriei folosita in browser
//Parcurge toate taburile si elibereaza memoria asociata acestora
void free_browser(browser *b)
{
	if (!b) {
		return;
	}
	tab_nod *tab_curent = b->list.santinela->next;
	while (tab_curent != b->list.santinela) {
		tab_nod *next = tab_curent->next;

		//Elibereaza memoria stivei backward
		while (tab_curent->data->backwardStack->top) {
			stack_nod *tmp = tab_curent->data->backwardStack->top;
			tab_curent->data->backwardStack->top = tmp->next;

			if (tmp->object->description) {
				free(tmp->object->description);
				tmp->object->description = NULL;
			}
			if (tmp->object) {
				free(tmp->object);
				tmp->object = NULL;
			}

			if (tmp) {
				free(tmp);
				tmp = NULL;
			}
		}
		if (tab_curent->data->backwardStack) {
			free(tab_curent->data->backwardStack);
			tab_curent->data->backwardStack = NULL;
		}
		//Elibereaza memoria stivei forward
		while (tab_curent->data->forwardStack->top) {
			stack_nod *tmp = tab_curent->data->forwardStack->top;
			tab_curent->data->forwardStack->top = tmp->next;

			if (tmp->object->description) {
				free(tmp->object->description);
				tmp->object->description = NULL;
			}
			if (tmp->object) {
				free(tmp->object);
				tmp->object = NULL;
			}

			if (tmp) {
				free(tmp);
				tmp = NULL;
			}
		}
		if (tab_curent->data->forwardStack) {
			free(tab_curent->data->forwardStack);
			tab_curent->data->forwardStack = NULL;
		}
		//Elibereaza memoria paginii curente
		if (tab_curent->data->currentPage->description) {
			free(tab_curent->data->currentPage->description);
			tab_curent->data->currentPage->description = NULL;
		}
		if (tab_curent->data->currentPage) {
			free(tab_curent->data->currentPage);
			tab_curent->data->currentPage = NULL;
		}

		//Elibereaza memoria tabului
		if (tab_curent->data) {
			free(tab_curent->data);
			tab_curent->data = NULL;
		}
		if (tab_curent) {
			free(tab_curent);
			tab_curent = NULL;
		}

		tab_curent = next;
	}
	//Elibereaza memoria santinelei si a browserului
	if (b->list.santinela) {
		free(b->list.santinela);
		b->list.santinela = NULL;
	}
	if (b) {
		free(b);
		b = NULL;
	}
}

int main(void)
{
	FILE *fin = fopen("tema1.in", "r");
	fout = fopen("tema1.out", "w");
	int nr_pages;
	fscanf(fin, "%d", &nr_pages);

	//Cream vectorul de pagini
	page **v = (page **)malloc((nr_pages + 1) * sizeof(page *));
	//Initializam vectorul cu pagina implicita
	v[0] = initializare_pagina();
	for (int i = 1; i <= nr_pages; i++) {
		v[i] = (page *)malloc(sizeof(page));
		fscanf(fin, "%d", &v[i]->id);
		fscanf(fin, "%s", v[i]->url);

		char tmp[256];
		fgets(tmp, sizeof(tmp), fin);
		fgets(tmp, sizeof(tmp), fin);
		int k = strlen(tmp);
		v[i]->description = (char *)malloc((k + 1) * sizeof(char));
		strcpy(v[i]->description, tmp);
	}

	//Array-ul pentru a marca paginile care au fost folosite
	int *freed = calloc(nr_pages + 1, sizeof(int));

	browser *br = initializare_browser();
	int id_next = 1;
	int nr_operatii;
	fscanf(fin, "%d", &nr_operatii);

	//Executa operatiile
	for (int i = 0; i < nr_operatii; i++) {
		char opr[15];
		fscanf(fin, "%s", opr);

		if (strcmp(opr, "NEW_TAB") == 0) {
			NEW_TAB(br, &id_next);
		} else if (strcmp(opr, "CLOSE") == 0) {
			CLOSE(br);
		} else if (strcmp(opr, "OPEN") == 0) {
			int id;
			fscanf(fin, "%d", &id);
			OPEN(br, id);
		} else if (strcmp(opr, "NEXT") == 0) {
			NEXT(br);
		} else if (strcmp(opr, "PREV") == 0) {
			PREV(br);
		} else if (strcmp(opr, "PAGE") == 0) {
			int id;
			fscanf(fin, "%d", &id);
			PAGE(br, v, nr_pages + 1, id, freed);
		} else if (strcmp(opr, "BACKWARD") == 0) {
			BACKWARD(br);
		} else if (strcmp(opr, "FORWARD") == 0) {
			FORWARD(br);
		} else if (strcmp(opr, "PRINT") == 0) {
			PRINT(br);
		} else if (strcmp(opr, "PRINT_HISTORY") == 0) {
			int id;
			fscanf(fin, "%d", &id);
			PRINT_HISTORY(br, id);
		}
	}

	//Eliberam toata memoria
	free_browser(br);
	for (int i = 0; i <= nr_pages; i++) {
		if (!freed[i]) {
			//Eliberam paginile care nu au fost marcate ca folosite
			if (v[i]->description) {
				free(v[i]->description);
			}
			if (v[i]) {
				free(v[i]);
			}
		}
	}
	if (v) {
		free(v);
		v = NULL;
	}
	free(freed);
	fclose(fin);
	fclose(fout);

	return 0;
}
