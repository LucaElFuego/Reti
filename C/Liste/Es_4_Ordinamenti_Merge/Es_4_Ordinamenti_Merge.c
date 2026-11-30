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
void Swap_Nodes(Dipendenti** testa, int* x, int* y);
Dipendenti* Posiziona_Nodo(Dipendenti* testa, int pos);
Dipendenti* Ordina_Selezione_Cognome(Dipendenti* testa);
Dipendenti* Merge_Liste(Dipendenti* l1, Dipendenti* l2);
Dipendenti* Sposta_Dipenteti_Eta_Maggiore(Dipendenti **lista_principale, int soglia_eta);

int main (void) {
    srand(time(NULL));

    Dipendenti* testa = NULL;

    //Inserimento in testa
    testa = Aggiungi_in_Coda("Rossi", 34, testa, 2);
    testa = Aggiungi_in_Coda("Bianchi", 18, testa, -10);
    testa = Aggiungi_in_Coda("Gialli", 69, testa, 2);
    testa = Aggiungi_in_Coda("Verdi", 43, testa, 20);

    Stampa_Lista(testa);
    testa = Ordina_Selezione_Cognome(testa);
    Stampa_Lista(testa);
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

void Swap_Nodes(Dipendenti** testa, int* x, int* y) {
    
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
            //swap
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