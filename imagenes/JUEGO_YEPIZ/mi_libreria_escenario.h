#ifndef ESCENARIO_LIBRERIA_H
#define ESCENARIO_LIBRERIA_H

#include "raylib.h"
#include "mi_libreria_general.h"

void iniciar_escenario(sTrecur &recursos, int nivel);
void configurar_escenario(sTrecur &recursos, int nivel);
void mover_escenario(sTrecur &recursos);
void d_escenario(sTrecur &recursos, int ancho, int alto);

void iniciar_escenario(sTrecur &recursos, int nivel)
{
    recursos.escenario.despla = 0;

    configurar_escenario(recursos, nivel);
    recursos.escenario.fondo = recursos.imagenes.juego;
}

void configurar_escenario(sTrecur &recursos, int nivel)
{
    switch (nivel)
    {
    case 1:
        recursos.escenario.velo_base = 100;
        break;

    case 2:
        recursos.escenario.velo_base = 120;
        break;

    case 3:
        recursos.escenario.velo_base = 140;
        break;

    case 4:
        recursos.escenario.velo_base = 160;
        break;

    case 5:
        recursos.escenario.velo_base = 180;
        break;

    case 6:
        recursos.escenario.velo_base = 200;
        break;

    case 7:
        recursos.escenario.velo_base = 220;
        break;

    case 8:
        recursos.escenario.velo_base = 240;
        break;

    default:
        recursos.escenario.velo_base = 100;
        break;
    }

    recursos.escenario.velo = recursos.escenario.velo_base;
}

void mover_escenario(sTrecur &recursos)
{
    float tiempo = GetFrameTime();

    recursos.escenario.despla += recursos.escenario.velo * tiempo;
}

void d_escenario(sTrecur &recursos, int ancho, int alto)
{
    float desplazamiento = recursos.escenario.despla;

    while (desplazamiento >= ancho)
    {
        desplazamiento -= ancho;
    }

    DrawTexturePro(
        recursos.escenario.fondo,
        {0, 0, (float)recursos.escenario.fondo.width, (float)recursos.escenario.fondo.height},
        {-desplazamiento, 0, (float)ancho, (float)alto},
        {0, 0},
        0,
        WHITE);

    DrawTexturePro(
        recursos.escenario.fondo,
        {0, 0, (float)recursos.escenario.fondo.width, (float)recursos.escenario.fondo.height},
        {ancho - desplazamiento, 0, (float)ancho, (float)alto},
        {0, 0},
        0,
        WHITE);
}

#endif