
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct _Artikl* PositionA;

typedef struct _Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    PositionA next;
} Artikl;


typedef struct _Racun* PositionR;

typedef struct _Racun {
    char datum[11];
    PositionA artikli;
    PositionR next;
} Racun;



int insertArtikl(PositionA head, char* naziv, int kolicina, float cijena)
{
    PositionA novi = malloc(sizeof(Artikl));

    if (novi == NULL)
        return -1;

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;

    PositionA p = head;

    while (p->next != NULL && strcmp(p->next->naziv, naziv) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;

    return 0;
}



int insertRacun(PositionR head, char* datum, PositionA artikli)
{
    PositionR novi = malloc(sizeof(Racun));

    if (novi == NULL)
        return -1;

    strcpy(novi->datum, datum);
    novi->artikli = artikli;

    PositionR p = head;

    while (p->next != NULL && strcmp(p->next->datum, datum) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;

    return 0;
}



int readRacun(PositionR head, char* imeDatoteke)
{
    FILE* fp = fopen(imeDatoteke, "r");

    if (fp == NULL) {
        printf("Greska pri otvaranju %s\n", imeDatoteke);
        return -1;
    }

    char datum[11];
    char red[150];
    char naziv[50];

    int kolicina;
    float cijena;

    
    if (fgets(datum, sizeof(datum), fp) == NULL) {
        fclose(fp);
        return -1;
    }

    datum[strcspn(datum, "\r\n")] = '\0';


    Artikl artikli;
    artikli.next = NULL;


    while (fgets(red, sizeof(red), fp) != NULL) {

        if (sscanf(red, " %49[^,], %d, %f", naziv, &kolicina, &cijena) == 3) {

            if (insertArtikl(&artikli, naziv, kolicina, cijena) != 0) {
                fclose(fp);
                return -1;
            }
        }
    }

    fclose(fp);


    if (insertRacun(head, datum, artikli.next) != 0)
        return -1;

    return 0;
}


int readAll(PositionR head)
{
    FILE* fp = fopen("racuni.txt", "r");

    if (fp == NULL) {
        printf("Greska pri otvaranju racuni.txt\n");
        return -1;
    }

    char imeDatoteke[100];

    while (fgets(imeDatoteke, sizeof(imeDatoteke), fp) != NULL) {

        imeDatoteke[strcspn(imeDatoteke, "\r\n")] = '\0';

        if (strlen(imeDatoteke) == 0)
            continue;

        if (readRacun(head, imeDatoteke) != 0) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);

    return 0;
}


void printList(PositionR head)
{
    PositionR r = head->next;

    while (r != NULL) {

        printf("\nDatum: %s\n", r->datum);

        PositionA a = r->artikli;

        while (a != NULL) {
            printf("%s, %d, %.2f\n", a->naziv, a->kolicina, a->cijena);

            a = a->next;
        }

        r = r->next;
    }
}


void searchArtikl(PositionR head)
{
    char naziv[50];
    char datumOd[11];
    char datumDo[11];

    int ukupnaKolicina = 0;
    float ukupnaCijena = 0;

    printf("\nUnesite naziv artikla: ");
    scanf(" %49[^\n]", naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%10s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%10s", datumDo);

    PositionR r = head->next;

    while (r != NULL) {

        if (strcmp(r->datum, datumOd) >= 0 && strcmp(r->datum, datumDo) <= 0) {

            PositionA a = r->artikli;

            while (a != NULL) {

                if (strcmp(a->naziv, naziv) == 0) {

                    ukupnaKolicina += a->kolicina;

                    ukupnaCijena += a->kolicina * a->cijena;
                }

                a = a->next;
            }
        }

        r = r->next;
    }

    printf("\n--- REZULTAT PRETRAGE ---\n");
    printf("Artikl: %s\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f EUR\n", ukupnaCijena);
}


void freeArtikli(PositionA head)
{
    PositionA temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


void freeRacuni(PositionR head)
{
    PositionR temp;

    while (head != NULL) {
        temp = head;
        head = head->next;

        freeArtikli(temp->artikli);

        free(temp);
    }
}


int main()
{
    Racun head;
    head.next = NULL;

    if (readAll(&head) != 0) {
        freeRacuni(head.next);
        return 1;
    }

    printf("Ucitani racuni:\n");

    printList(&head);


    searchArtikl(&head);

    freeRacuni(head.next);

    return 0;
}
