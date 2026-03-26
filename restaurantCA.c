#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct restaurant{
    int rezervat, h1, m1, h2, m2, dataa;
    char ora1[10], ora2[10], data[20], nume[50];
}masa[101];
void salvare_date()
{
    FILE* f = fopen("rezervari.txt", "w");
    int i;
    for(i=1; i<=100; i++)
    {
        if(masa[i].rezervat>0)
        {
            fprintf(f, "%d\n%d\n%s\n%s\n%s\n%s\n\n", i, masa[i].rezervat, masa[i].ora1, masa[i].ora2, masa[i].data, masa[i].nume);
        }
    }
    fprintf(f, "0");
    fclose(f);
}
void incarca_date()
{
    FILE* f = fopen("rezervari.txt", "r");
    if(f==NULL) return;
    int i;
    while(fscanf(f, "%d", &i)==1 && i!=0)
    {
        fscanf(f, "%d", &masa[i].rezervat);
        fscanf(f, "%s", masa[i].ora1);
        fscanf(f, "%s", masa[i].ora2);
        fscanf(f, "%s", masa[i].data);
        fscanf(f, " %[^\n]", masa[i].nume);
    }
    fclose(f);
}
void sterge_ecran()
{
    getchar(); getchar();
    system("cls");
}
void rezervare()
{
    int loc;
    printf("Ce masa doriti sa rezervati ? Tastati un numar de la 1 la 100.\n");
    scanf("%d", &loc);
    if(masa[loc].rezervat==0)
        {
            printf("Cati vor sta la aceasta masa ? Tastati un numar de la 1 la 6.\n");
            while(masa[loc].rezervat<1 || masa[loc].rezervat>6)
                {
                    scanf("%d", &masa[loc].rezervat);
                    if(masa[loc].rezervat<1 || masa[loc].rezervat>6)
                        printf("Nu este posibil acest numar de locuri. Alegeti un alt numar.\n");
                }
            printf("Alegeti ora de inceput, ora de sfarsit si data in urmatoarele formate: HH:MM, HH:MM, DD/MM/YYYY.\n");
            scanf("%s", masa[loc].ora1);
            scanf("%s", masa[loc].ora2);
            scanf("%s", masa[loc].data);
            printf("Ultimul pas: Care e numele dumneavoastra ?\n");
            scanf(" %[^\n]", masa[loc].nume);
            printf("Atat. Apasa Enter pentru a merge inapoi.\n");
            salvare_date();
        }else printf("Aceasta masa nu este disponibila. Apasa Enter pentru a merge inapoi.\n\n");
        sterge_ecran();
}
void afisare()
{
    int i;
    for(i=1; i<=100; i++)
        {
            if(masa[i].rezervat!=0)
            {
                printf("Masa %d\n Rezervat de: %s\n Numar locuri: %d\n Data: %s\n Ora de inceput: %s\n Ora de final: %s\n\n", i,  masa[i].nume, masa[i].rezervat, masa[i].data, masa[i].ora1, masa[i].ora2);
            }
        }
        printf("Apasa Enter pentru a merge inapoi.");
        sterge_ecran();
}
void anulare()
{
    char nume1[101]; int numar;
    printf("Ce rezervare doriti sa anulati ? Tastati numarul:\n");
    scanf("%d", &numar);
    if(masa[numar].rezervat==0)
        printf("Nu exista rezervare la aceasta masa. Apasa Enter pentru a merge inapoi.");
    else{
        masa[numar].rezervat = 0;
        salvare_date();
        printf("Rezervare anulata cu succes. Apasa Enter pentru a merge inapoi.\n\n");
    }
    sterge_ecran();
}
int main()
{
    int ok=1, i;
    for(i=1; i<=100; i++)
    {
        masa[i].rezervat=0;
    }
    incarca_date();
    while(ok==1)
    {
        printf("Ce doriti sa faceti in acest restaurant ? \n 1. Rezervare noua;\n 2. Rezervari facute;\n 3. Anulari rezervare;\n 0. Iesire.\n");
        int optiune; scanf("%d", &optiune);
        system("cls");
        switch(optiune){
            case 1:{
            rezervare();
            break;
            }
            case 2:{
            afisare();
            break;
            }
            case 3:{
            anulare();
            break;
            }
            case 0:{
            ok=0;
            break;
            }
            default:{
                printf("Optiune invalida. Apasa Enter pentru a merge inapoi.");
                sterge_ecran();
                break;
            }
        }
    }
    return 0;
}