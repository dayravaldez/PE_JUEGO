
// FECHA: 07 DICIEMBRE 2026
// nreg.cpp

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id_pregunta;
    char nombre_audio[50];
} sTaudio;

int main(int arg, char *args[])
{
    FILE *arch;
    long peso, peso_sTaudio, m = 0;
    arch = fopen(args[1], "rb");
    if (arch)
    {
        fseek(arch, 0, SEEK_END);
        peso = ftell(arch);

        peso_sTaudio= sizeof(sTaudio);
        m = (peso / peso_sTaudio);
        fclose(arch);
    }
    return m;
}
