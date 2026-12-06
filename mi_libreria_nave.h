#ifndef NAVE_LIBRERIA_H
#define NAVE_LIBRERIA_H

#include "raylib.h"
#include "mi_libreria_general.h"

void iniciar_nave(sTrecur &recursos, int ancho, int alto);
void d_nave(sTrecur &recursos);
void mover_nave(sTrecur &recursos, int ancho, int alto);

void iniciar_nave(sTrecur &recursos, int ancho, int alto)
{
    recursos.nave.posicion.x = ancho * 0.15f;
    recursos.nave.posicion.y = alto / 2.0f;

    recursos.nave.velo = 400;

    recursos.nave.area_colision = {
        recursos.nave.posicion.x + 25,
        recursos.nave.posicion.y + 25,
        100,
        100};
}

void d_nave(sTrecur &recursos)
{
    DrawTexturePro(
        recursos.imagenes.nave,
        {0, 0, (float)recursos.imagenes.nave.width, (float)recursos.imagenes.nave.height},
        {recursos.nave.posicion.x,
         recursos.nave.posicion.y,
         150,
         150},
        {0, 0},
        0,
        WHITE);
}

void mover_nave(sTrecur &recursos, int ancho, int alto)
{
    float tiempo = GetFrameTime();

    if (IsKeyDown(KEY_RIGHT))
    {
        recursos.nave.posicion.x += recursos.nave.velo * tiempo;
    }

    if (IsKeyDown(KEY_LEFT))
    {
        recursos.nave.posicion.x -= (recursos.nave.velo * 0.5f) * tiempo;
    }

    if (IsKeyDown(KEY_UP))
    {
        recursos.nave.posicion.y -= recursos.nave.velo * tiempo;
    }

    if (IsKeyDown(KEY_DOWN))
    {
        recursos.nave.posicion.y += recursos.nave.velo * tiempo;
    }

    if (recursos.nave.posicion.x < 0)
    {
        recursos.nave.posicion.x = 0;
    }

    if (recursos.nave.posicion.x + recursos.nave.area_colision.width > ancho)
    {
        recursos.nave.posicion.x = ancho - recursos.nave.area_colision.width;
    }

    if (recursos.nave.posicion.y < 0)
    {
        recursos.nave.posicion.y = 0;
    }

    if (recursos.nave.posicion.y + recursos.nave.area_colision.height > alto)
    {
        recursos.nave.posicion.y = alto - recursos.nave.area_colision.height;
    }

    recursos.nave.area_colision.x = recursos.nave.posicion.x + 25;
    recursos.nave.area_colision.y = recursos.nave.posicion.y + 25;
}

#endif