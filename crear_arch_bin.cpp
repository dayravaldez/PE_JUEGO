
#include <stdio.h>

typedef struct
{
    int id_pregunta;
    char nombre_audio[50];
} sTaudio;

void generar_archivo();
void binario_a_texto();
void texto_a_binario();

int main()
{
    // generar_archivo();
      binario_a_texto();
    //texto_a_binario();

    return 0;
}

void generar_archivo()
{
    FILE *arch = fopen("audios.dat", "wb");

    if (arch)
    {
        int cantidad;
        sTaudio registro;

        printf("CANTIDAD DE AUDIOS: ");
        scanf("%d", &cantidad);

        for (int i = 0; i < cantidad; i++)
        {
            printf("\nPREGUNTA %d\n", i + 1);

            printf("ID de la pregunta: ");
            scanf("%d", &registro.id_pregunta);

            printf("Nombre del audio: ");
            scanf("%49s", registro.nombre_audio);

            fwrite(&registro, sizeof(sTaudio), 1, arch);
        }

        fclose(arch);

        printf("\nArchivo audios.dat generado correctamente.\n");
    }
    else
    {
        printf("Error al crear el archivo binario.\n");
    }
}

void binario_a_texto()
{
    FILE *archBin = fopen("audios.dat", "rb");
    FILE *archTxt = fopen("audios.txt", "w");

    if (archBin && archTxt)
    {
        sTaudio registro;

        while (fread(&registro, sizeof(sTaudio), 1, archBin) == 1)
        {
            fprintf(archTxt, "%d %s\n",
                    registro.id_pregunta,
                    registro.nombre_audio);
        }

        fclose(archBin);
        fclose(archTxt);

        printf("Archivo de texto generado correctamente.\n");
    }
    else
    {
        printf("Error al abrir los archivos.\n");

        if (archBin)
            fclose(archBin);

        if (archTxt)
            fclose(archTxt);
    }
}

void texto_a_binario()
{
    FILE *archTxt = fopen("audios.txt", "r");
    FILE *archBin = fopen("audios.dat", "wb");

    if (archTxt && archBin)
    {
        sTaudio registro;

        while (fscanf(archTxt, "%d %49s",
                      &registro.id_pregunta,
                      registro.nombre_audio) == 2)
        {
            fwrite(&registro, sizeof(sTaudio), 1, archBin);
        }

        fclose(archTxt);
        fclose(archBin);

        printf("Archivo binario generado correctamente.\n");
    }
    else
    {
        printf("Error al abrir los archivos.\n");

        if (archTxt)
            fclose(archTxt);

        if (archBin)
            fclose(archBin);
    }
}