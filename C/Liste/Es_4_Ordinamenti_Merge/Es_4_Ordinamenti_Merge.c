#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct dipendente
{
    char matricola[5];
    char cognome[MAX];
    int eta;
    struct dipendente *next; //Puntatore al nodo successivo
} Dipendenti;

Dipendenti* Crea_Dipendente(char cogn[MAX], int eta);
void Stampa_Lista(Dipendenti* head);
int Conta_Nodi(Dipendenti* head);
void Free_List(Dipendenti** testa);

Dipendenti* Aggiungi_in_Coda(char cogn[MAX], int eta, Dipendenti* testa);

//NUOVI
Dipendenti* Aggiungi_Ordinato(Dipendenti* testa, char cogn[], int eta);
void Swap_Nodes(Dipendenti** testa, Dipendenti* x, Dipendenti* y);
Dipendenti* Posiziona_Nodo(Dipendenti* testa, int pos);
Dipendenti* Ordina_Selezione_Cognome(Dipendenti* testa);
Dipendenti* Merge_Liste(Dipendenti* l1, Dipendenti* l2);
Dipendenti* Sposta_Dipenteti_Eta_Maggiore(Dipendenti **lista_principale, int soglia_eta);

int main (void) {
    srand(time(NULL));

    Dipendenti* list1 = NULL;

    //Inserimento in testa
    list1 = Aggiungi_in_Coda("Rossi", 34, list1);
    list1 = Aggiungi_in_Coda("Bianchi", 18, list1);
    list1 = Aggiungi_in_Coda("Gialli", 69, list1);
    list1 = Aggiungi_in_Coda("Verdi", 43, list1);

    Stampa_Lista(list1);
    list1 = Ordina_Selezione_Cognome(list1);
    Stampa_Lista(list1);

    //Lista 2
    Dipendenti* list2;
    list2 = Aggiungi_Ordinato(list2, "Marino", 33);
    list2 = Aggiungi_Ordinato(list2, "Conti", 25);
    list2 = Aggiungi_Ordinato(list2, "Russo", 64);
    list2 = Aggiungi_Ordinato(list2, "Esposito", 48);
    printf("\nLista 2 Ordinata\n");
    Stampa_Lista(list2);

    //Merge: List1 e List2 si svuotano, i loro nodi passano a lista merge
    Dipendenti* lista_merge = Merge_Liste(list1, list2);
    list1 = NULL;
    list2 = NULL;
    printf("\nLista Merge\n");
    Stampa_Lista(lista_merge);

    Dipendenti* lista_eta = Sposta_Dipenteti_Eta_Maggiore(&lista_merge, 50);
    printf("\nLista età maggiore di 50\n");
    Stampa_Lista(lista_merge);
    Stampa_Lista(lista_eta);
    Free_List(lista_merge);
    Free_List(lista_eta);
    return 0;
}

Dipendenti* Crea_Dipendente(char cogn[MAX], int eta) {
    Dipendenti* nodo = (Dipendenti*) malloc(sizeof(Dipendenti));
    char matr[5];
    int i;

    //Carico casualmente matricola
    //Es. AZ09
    for (i = 0; i < 2; i++) {
        matr[i] = 'A' + (rand() % ('Z' - 'A' + 1));
    }

    for (i = 2; i < 4; i++) {
        matr[i] = '0' + (rand() % 10);
    }

    matr[4] ='\0';

    strcpy(nodo->matricola, matr);
    strcpy(nodo->cognome, cogn);
    nodo->eta = eta;
    nodo->next = NULL;
    return nodo;
}

void Stampa_Lista(Dipendenti* head) {
    Dipendenti* lista = head;

    if(head == NULL)
        printf("Lista VUOTA\n");
    else
    {
        printf("\nLista dipendenti\n");
        printf("Matr.\tCognome\t\tEta'\n");
        while(lista != NULL)
        {
            printf("%s\t%s\t\t%d\n", 
                    lista->matricola, lista->cognome, lista->eta);
            lista = lista->next;
        }
    }
}

int Conta_Nodi(Dipendenti* head) {
    int cont = 0;

    while(head != NULL)
    {
        cont++;
        head = head->next;
    }

    return cont;
}

Dipendenti* Aggiungi_in_Coda(char cogn[MAX], int eta, Dipendenti* testa) {
    Dipendenti* new = Crea_Dipendente(cogn, eta);
    if (testa == NULL) {
        testa = new;
    }
    else
    {
        Dipendenti* aus = testa;
        while (aus->next != NULL)
        {
            aus = aus->next;
        }
        aus->next = new;
    }
    return testa;
}

void Free_List(Dipendenti** testa) {
    Dipendenti* aus;
    while (*testa != NULL)
    {
        aus = (*testa)->next;
        free(*testa);
        *testa = aus;
    }
    testa = NULL;
}

Dipendenti* Ordina_Selezione_Cognome(Dipendenti* testa){
    Dipendenti* pos_min, *ni, *nj;
    int len = Conta_Nodi(testa);
    for (int i = 0; i <= len -2; i++)
    {
        ni = Posiziona_Nodo(testa, i);
        pos_min = ni;
        for (int j = 0; j <= len - 1; j++)
        {
            nj = Posiziona_Nodo(testa, j);
            if(strcmp(pos_min->cognome, nj->cognome)) {
                pos_min = nj;
            }
        }
        if(pos_min != ni) {
            Swap_Nodes(&testa, ni, pos_min);
        }
    }
    return testa;
}

Dipendenti* Posiziona_Nodo(Dipendenti* testa, int pos) {
    for (int i = 0; i < pos; i++)
    {
        testa = testa->next;
    }
    return testa;
}

void Swap_Nodes(Dipendenti** testa, Dipendenti* x, Dipendenti* y) {
    Dipendenti* prevx = NULL, *currx = *testa;
    Dipendenti* prevy = NULL, *curry = *testa;
    Dipendenti* aus;

    //Posiziono x
    while (currx != NULL && currx != x)
    {
        prevx = currx;
        currx = currx->next;
    }
    
    //Posiziono y
    while (curry != NULL && curry != y)
    {
        prevy = curry;
        curry = curry->next;
    }

    //Se x è la testa y diventa la nuova testa
    if(prevx != NULL) {
        prevx->next = curry;
    }
    else {
        *testa = curry;
    }

    if(prevy != NULL) {
        prevy->next = currx;
    }
    else
    {
        *testa = currx;
    }
    
    //Scambio
    aus = curry->next;
    curry->next = currx->next;
    currx->next = aus;
}

Dipendenti* Aggiungi_Ordinato(Dipendenti* testa, char cogn[], int eta) {
    Dipendenti* new = Crea_Dipendente(cogn, eta);
    if (testa == NULL) {
        testa = new;
    }
    else
    {
        if (strcmp(testa->cognome, new->cognome)) {
            new->next = testa;
            testa = new;
        }
        else {
            Dipendenti* aus = testa;
            Dipendenti* previous;
            while (aus != NULL && strcmp(new->cognome, aus->cognome) > 0)
            {
                previous = aus;
                aus = aus->next;
            }
            previous->next = new;
            new->next = aus;
        }
    }
    
    return testa;
}

Dipendenti* Merge_Liste(Dipendenti* l1, Dipendenti* l2) {
    Dipendenti* testa;
    Dipendenti* nodo;
    Dipendenti* coda = NULL;
    Dipendenti* resto;

    while (l1 != NULL && l2 != NULL)
    {
        if (strcmp(l1->cognome, l2->cognome) <= 0) {
            nodo = l1;
            l1 = l1->next;
        }
        else {
            nodo = l2;
            l2 = l2->next;
        }
        nodo->next = NULL;

        if (testa == NULL) {
            testa = nodo;
        }
        else {
            coda->next = nodo;
        }
        //Addontail più semplice
        coda = nodo;
    }
    //Una delle 2 liste è finita quindi accodo il resto (siccome sono già ordinate)
    if(l1 != NULL) {
        resto = l1;
    }
    else {
        resto = l2;
    }
    if(testa == NULL) {
        testa = resto;
    }
    else
    {
        coda->next = resto;
    }
    
    return testa;
}

Dipendenti* Sposta_Dipenteti_Eta_Maggiore(Dipendenti **lista_principale, int soglia_eta) {
    
}