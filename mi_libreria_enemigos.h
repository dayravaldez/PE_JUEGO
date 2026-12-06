#ifndef ENEMIGOS_LIBRERIA_H
#define ENEMIGOS_LIBRERIA_H

#include "raylib.h"
#include "mi_libreria_general.h"

void iniciar_enemigos(sTrecur &recursos);
void generar_enemigo(sTrecur &recursos, int ancho, int alto);
void mover_enemigos(sTrecur &recursos);
void d_enemigos(sTrecur &recursos);
void detectar_colisiones(sTrecur &recursos);

void iniciar_enemigos(sTrecur &recursos)
{

    recursos.temp_gene = 0;
    recursos.inter_gene = 1.0f;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        recursos.enemigos[i].posicion = {0, 0};
        recursos.enemigos[i].velo = 0;
        recursos.enemigos[i].activo = false;
        recursos.enemigos[i].tipo = ene_basico;
        recursos.enemigos[i].resistencia = 0;
        recursos.enemigos[i].area_colision = {0, 0, 0, 0};
        recursos.enemigos[i].temp_pro = 0;
        recursos.enemigos[i].iter_pro = 0;
    }
}

void generar_enemigo(sTrecur &recursos, int ancho, int alto)
{

    float tiempo = GetFrameTime();

    recursos.temp_gene += tiempo;

    if (recursos.temp_gene >= recursos.inter_gene)
    {
        recursos.temp_gene = 0;

        for (int i = 0; i < MAX_ENEMIGOS; i++)
        {
            if (recursos.enemigos[i].activo == false)
            {

                int pos_y = 50 + rand() % (alto - 200);
                int esp_dispo = 1;

                for (int j = 0; j < MAX_ENEMIGOS; j++)
                {
                    if (recursos.enemigos[j].activo == true)
                    {
                        if (recursos.enemigos[j].posicion.y > pos_y - 160)
                        {
                            if (recursos.enemigos[j].posicion.y < pos_y + 160)
                            {
                                esp_dispo = 0;
                                break;
                            }
                        }
                    }
                }

                if (esp_dispo == 1)
                {
                    recursos.enemigos[i].posicion.x = ancho;
                    recursos.enemigos[i].posicion.y = 50 + rand() % (alto - 160);

                    recursos.enemigos[i].tipo = (tipo_enemigo)(rand() % 5);

                    switch (recursos.enemigos[i].tipo)
                    {
                    case ene_basico:
                        recursos.enemigos[i].velo = 350;
                        recursos.enemigos[i].resistencia = 1;
                        recursos.enemigos[i].iter_pro = 3.0;
                        break;

                    case ene_rapido:
                        recursos.enemigos[i].velo = 550;
                        recursos.enemigos[i].resistencia = 1;
                        recursos.enemigos[i].iter_pro = 0.0;

                        break;

                    case ene_roca:
                        recursos.enemigos[i].velo = 250;
                        recursos.enemigos[i].resistencia = 3;
                        recursos.enemigos[i].iter_pro = 0.0;

                        break;

                    case ene_resis:
                        recursos.enemigos[i].velo = 420;
                        recursos.enemigos[i].resistencia = 4;
                        recursos.enemigos[i].iter_pro = 2.0;

                        break;

                    case ene_franco:
                        recursos.enemigos[i].velo = 350;
                        recursos.enemigos[i].resistencia = 2;
                        recursos.enemigos[i].iter_pro = 1.5;

                        break;
                    }

                    recursos.enemigos[i].activo = true;

                    recursos.enemigos[i].area_colision = {
                        recursos.enemigos[i].posicion.x + 15,
                        recursos.enemigos[i].posicion.y + 15,
                        60,
                        60};

                    break;
                }
            }
        }
    }
}

void mover_enemigos(sTrecur &recursos)
{
    float tiempo = GetFrameTime();

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (recursos.enemigos[i].activo == true)
        {
            recursos.enemigos[i].posicion.x -= recursos.enemigos[i].velo * tiempo;

            recursos.enemigos[i].area_colision.x = recursos.enemigos[i].posicion.x + 15;
            recursos.enemigos[i].area_colision.y = recursos.enemigos[i].posicion.y + 15;

            if (recursos.enemigos[i].posicion.x + recursos.enemigos[i].area_colision.width < 0)
            {
                recursos.enemigos[i].activo = false;
            }
        }
    }
}

void d_enemigos(sTrecur &recursos)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (recursos.enemigos[i].activo == true)
        {
            Texture2D imagen;

            switch (recursos.enemigos[i].tipo)
            {
            case ene_basico:
                imagen = recursos.imagenes.ene_basico;
                break;

            case ene_rapido:
                imagen = recursos.imagenes.ene_rapido;
                break;

            case ene_roca:
                imagen = recursos.imagenes.ene_roca;
                break;

            case ene_resis:
                imagen = recursos.imagenes.ene_resis;
                break;

            case ene_franco:
                imagen = recursos.imagenes.ene_franco;
                break;

            default:
                continue;
            }

            DrawTexturePro(
                imagen,
                {0, 0, (float)imagen.width, (float)imagen.height},
                {recursos.enemigos[i].posicion.x,
                 recursos.enemigos[i].posicion.y,
                 120,
                 120},
                {0, 0},
                0, WHITE);
        }
    }
}

void detectar_colisiones(sTrecur &recursos)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (recursos.enemigos[i].activo == true)
        {
            if (CheckCollisionRecs(
                    recursos.enemigos[i].area_colision,
                    recursos.nave.area_colision))
            {
                recursos.enemigos[i].activo = false;

                if (recursos.progreso.vidas > 0)
                {
                    recursos.progreso.vidas--;
                }
            }
        }
    }
}

#endif