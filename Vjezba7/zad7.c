
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory* dirPosition;

typedef struct directory {
    char* name;
    dirPosition next;
    dirPosition subDir;
} dir;


dirPosition createDir(char* name)
{
    dirPosition newDir;

    newDir = (dirPosition)malloc(sizeof(dir));

    if (newDir == NULL)
        return NULL;

    newDir->name = (char*)malloc(strlen(name) + 1);

    if (newDir->name == NULL) {
        free(newDir);
        return NULL;
    }

    strcpy(newDir->name, name);

    newDir->next = NULL;
    newDir->subDir = NULL;

    return newDir;
}


int insertDir(dirPosition current, char* name)
{
    dirPosition newDir;
    dirPosition p;

    p = current->subDir;

    while (p != NULL) {
        if (strcmp(p->name, name) == 0) {
            printf("Direktorij vec postoji!\n");
            return 0;
        }

        p = p->next;
    }

    newDir = createDir(name);

    if (newDir == NULL)
        return -1;

    newDir->next = current->subDir;
    current->subDir = newDir;

    printf("Direktorij je kreiran!\n");

    return 0;
}


int printDir(dirPosition current)
{
    dirPosition p;

    printf("\nSadrzaj direktorija %s:\n", current->name);

    if (current->subDir == NULL) {
        printf("Direktorij je prazan.\n");
        return;
    }

    p = current->subDir;

    while (p != NULL) {
        printf("%s\n", p->name);
        p = p->next;
    }
    return 0;
}


dirPosition findParent(dirPosition root, dirPosition current)
{
    dirPosition p;
    dirPosition result;

    p = root->subDir;

    while (p != NULL) {

        if (p == current)
            return root;

        result = findParent(p, current);

        if (result != NULL)
            return result;

        p = p->next;
    }

    return NULL;
}


void freeTree(dirPosition root)
{
    dirPosition p;
    dirPosition temp;

    p = root->subDir;

    while (p != NULL) {
        temp = p->next;

        freeTree(p);

        free(p->name);
        free(p);

        p = temp;
    }
}


int main()
{
    int izbor;
    char ime[50];

    dirPosition root;
    dirPosition current;
    dirPosition p;

    root = createDir("C:");

    if (root == NULL)
        return 1;

    current = root;

    do {
        printf("\nTrenutni direktorij: %s\n", current->name);

        printf("\n1 - md");
        printf("\n2 - cd dir");
        printf("\n3 - cd..");
        printf("\n4 - dir");
        printf("\n5 - izlaz");

        printf("\nOdabir: ");
        scanf("%d", &izbor);

        switch (izbor) {

            case 1:
                printf("Ime novog direktorija: ");
                scanf("%s", ime);

                insertDir(current, ime);
                break;


            case 2:
                printf("Ime direktorija: ");
                scanf("%s", ime);

                p = current->subDir;

                while (p != NULL &&
                       strcmp(p->name, ime) != 0) {
                    p = p->next;
                }

                if (p != NULL) {
                    current = p;
                }
                else {
                    printf("Direktorij ne postoji!\n");
                }

                break;


            case 3:
                if (current != root) {
                    current = findParent(root, current);
                }
                else {
                    printf("Vec si u glavnom direktoriju!\n");
                }

                break;


            case 4:
                printDir(current);
                break;


            case 5:
                printf("Izlaz iz programa.\n");
                break;


            default:
                printf("Pogresan odabir!\n");
        }

    } while (izbor != 5);


    freeTree(root);
    free(root->name);
    free(root);

    return 0;
}
