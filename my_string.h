// DAYRA VALDEZ MORALES: 379231
// PAOLA BERENICE HIGUERA SANTIAGO: 382774
// JUEGO PROYECTO FINAL
//my_string.h

#include <stdio.h>
#include <stdlib.h>

//*** PROTOTIPOS DE FUNCIONES  ******

void cad_mayus(char cad[]);
void cad_minus(char cad[]);
void cad_capital(char cad[]);
int conteo_car(char cad[]);
void invert_cad(char cad[], char new_cad[]);
void cad_sin_esp(char cad[], char new_cad_sin_esp[40]);
void copiar(const char cad1[], char cad2[]);
int comparar(char cad1[], const char cad2[], int inicio);
void copiar_3_cad(char cad_final[], char cad1[], char cad2[], char cad3[]);
void copiar_indice(char cad1[], char cad2[], int indice);
void concatenar(const char cadena1[], char cadena2[], char resultado[]);

//  *** DESARROLLO DE LAS FUNCIONES  ******

void cad_mayus(char cad[])
{
    int i = 0;

    for (i = 0; cad[i] != '\0'; i++)
    {
        if (cad[i] >= 97)
        {
            if (cad[i] <= 122)
            {
                cad[i] = cad[i] - 32;
            }
        }
    }
}

void cad_minus(char cad[])
{
    int i = 0;
    for (i = 0; cad[i] != '\0'; i++)
    {
        if (cad[i] >= 65)
        {
            if (cad[i] <= 90)
            {
                cad[i] = cad[i] + 32;
            }
        }
    }
}

void cad_capital(char cad[])
{
    int i = 0;

    for (i = 0; cad[i] != '\0'; i++)
    {
        if (i == 0)
        {
            if (cad[i] >= 97)
            {
                if (cad[i] <= 122)
                {
                    cad[i] = cad[i] - 32;
                }
            }
        }
        else
        {
            if (cad[i] == ' ')
            {
                if (cad[i + 1] >= 97)
                {
                    if (cad[i + 1] <= 122)
                    {
                        cad[i + 1] = cad[i + 1] - 32;
                        i++;
                    }
                }
            }
            else
            {
                if (cad[i] >= 65)
                {
                    if (cad[i] <= 90)
                    {
                        cad[i] = cad[i] + 32;
                    }
                }
            }
        }
    }
}

int conteo_car(char cad[])
{
    int i = 0;

    while (cad[i] != '\0')
    {

        i++;
    }
    return i;
}

void invert_cad(char cad[], char new_cad[])
{
    int total, i;

    total = conteo_car(cad);

    for (i = 0; i <= total - 1; i++)
    {
        new_cad[i] = cad[total - 1 - i];
    }

    new_cad[total] = '\0';
}

void cad_sin_esp(char cad[], char new_cad_sin_esp[])
{
    int total, i, j = 0;

    total = conteo_car(cad);

    for (i = 0; i <= total - 1; i++)
    {
        if (cad[i] != ' ')
        {
            new_cad_sin_esp[j] = cad[i];
            j++;
        }
    }

    new_cad_sin_esp[j] = '\0';
}

void copiar(const char cad1[], char cad2[])
{
    int i = 0;

    while (cad1[i] != '\0')
    {
        cad2[i] = cad1[i];
        i++;
    }

    cad2[i] = '\0';
}

int comparar(char cad1[], const char cad2[], int inicio)
{
    int i = 0;
    int j = inicio;
    int k = 0;

    while (cad1[j] != ' ' && cad1[j] != '\0')
    {

        j++;
    }

    for (i = inicio; i < j; i++)
    {

        if (cad1[i] == cad2[i - inicio])
        {
            k++;
        }
    }

    if (k == j - inicio)
    {
        if (cad2[j - inicio] == '\0')
        {

            return 1;
        }
    }

    return 0;
}

void concatenar(const char cadena1[], char cadena2[], char resultado[])
{
    int i = 0, j = 0;

    while (cadena1[i] != '\0')
    {
        resultado[i] = cadena1[i];
        i++;
    }

    while (cadena2[j] != '\0')
    {
        resultado[i] = cadena2[j];
        i++;
        j++;
    }

    resultado[i] = '\0';
}