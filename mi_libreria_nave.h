#ifndef NAVE_LIBRERIA_H
#define NAVE_LIBRERIA_H

#include "raylib.h"
#include "mi_libreria_general.h"

Texture2D frames_nave[4];
void iniciar_nave(sTrecur &recursos, int ancho, int alto);
void d_nave(sTrecur &recursos);
void mover_nave(sTrecur &recursos, int ancho, int alto);
void dis_pro_nave(sTrecur &recursos);
void move_pro_nave(sTrecur &recursos, int ancho);

void iniciar_nave(sTrecur &recursos, int ancho, int alto)
{
    frames_nave[0] = LoadTexture("imagenes/nave_frame1.png");
    frames_nave[1] = LoadTexture("imagenes/nave_frame2.png");
    frames_nave[2] = LoadTexture("imagenes/nave_frame3.png");
    frames_nave[3] = LoadTexture("imagenes/nave_frame4.png");

    for (int i = 0; i < 4; i++)
    {
        SetTextureFilter(frames_nave[i], TEXTURE_FILTER_POINT);
    }

    recursos.nave.posicion.x = ancho * 0.15f;
    recursos.nave.posicion.y = alto / 2.0f;

    recursos.nave.velo = 400;

    recursos.nave.temp_pro = 0;
    recursos.nave.iter_pro = 0.5f;

    for (int i = 0; i < 5; i++)
    {
        recursos.nave.pro_nave[i].activo = false;
        recursos.nave.pro_nave[i].velo = 700;

        recursos.nave.pro_nave[i].area_colision = {0, 0, 15, 15};
    }

    recursos.nave.area_colision = {
        recursos.nave.posicion.x + 25,
        recursos.nave.posicion.y + 25,
        100,
        100};
}

void d_nave(sTrecur &recursos)
{
    int secuencia[6] = {0, 1, 2, 3, 2, 1};
    int i, frame = secuencia[(int)(GetTime() * 10) % 6];

    Texture2D img = frames_nave[frame];

    DrawTexturePro(img, {0, 0, (float)img.width, (float)img.height},
                   {recursos.nave.posicion.x, recursos.nave.posicion.y, 150, 150},
                   {0, 0}, 0, WHITE);

    for (i = 0; i < 5; i++)
    {
        if (recursos.nave.pro_nave[i].activo == true)
        {
            DrawRectangleRec(
                recursos.nave.pro_nave[i].area_colision,
                YELLOW);
        }
    }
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

void dis_pro_nave(sTrecur &recursos)
{
    float tiempo = GetFrameTime();
    int i;

    recursos.nave.temp_pro += tiempo;

    if (IsKeyPressed(KEY_SPACE))
    {
        if (recursos.nave.temp_pro >= recursos.nave.iter_pro)
        {
            for (i = 0; i < 5; i++)
            {
                if (recursos.nave.pro_nave[i].activo == false)
                {
                    recursos.nave.pro_nave[i].posicion = {recursos.nave.posicion.x + 150, recursos.nave.posicion.y + 65};

                    recursos.nave.pro_nave[i].area_colision = {recursos.nave.pro_nave[i].posicion.x, recursos.nave.pro_nave[i].posicion.y, 15, 15};

                    recursos.nave.pro_nave[i].activo = true;
                    recursos.nave.temp_pro = 0;

                    break;
                }
            }
        }
    }
}

void move_pro_nave(sTrecur &recursos, int ancho)
{
    float tiempo = GetFrameTime();
    int i;

    for (i = 0; i < 5; i++)
    {
        if (recursos.nave.pro_nave[i].activo == true)
        {
            recursos.nave.pro_nave[i].posicion.x += recursos.nave.pro_nave[i].velo * tiempo;

            recursos.nave.pro_nave[i].area_colision.x = recursos.nave.pro_nave[i].posicion.x;

            if (recursos.nave.pro_nave[i].posicion.x > ancho)
            {
                recursos.nave.pro_nave[i].activo = false;
            }
        }
    }
}

#endif