#ifndef ENEMIGOS_LIBRERIA_H
#define ENEMIGOS_LIBRERIA_H

#include <math.h>
#include <stdlib.h>
#include "raylib.h"
#include "mi_libreria_general.h"

#define MAX_PARTICULAS 150

struct sTparticula
{
    Vector2 pos;
    Vector2 vel;
    float vida;
    float vida_max;
    float tam;
    Color color;
    bool activa;
};

sTparticula particulas[MAX_PARTICULAS];
Vector2 onda_pos = {0, 0};
float onda_t = 0;   // 0 = apagada, mayor a 0 = expandiendose
float destello = 0; // brillo blanco de la pantalla
float temblor = 0;  // tiempo que falta de temblor

void iniciar_enemigos(sTrecur &recursos);
void generar_enemigo(sTrecur &recursos, int ancho, int alto);
void mover_enemigos(sTrecur &recursos);
void d_enemigos(sTrecur &recursos);
void detectar_colisiones(sTrecur &recursos, pantalla_juego &pantalla);
void crear_explosion(float x, float y);
void actualizar_particulas();
void d_particulas();
Vector2 obtener_temblor();
void dis_pro_ene(sTrecur &recursos);
void mover_proye_ene(sTrecur &recursos);
void d_pro_ene(sTrecur &recursos);

void iniciar_enemigos(sTrecur &recursos)
{
    int i, j;

    recursos.temp_gene = 0;
    recursos.inter_gene = 1.0f;

    for (i = 0; i < MAX_ENEMIGOS; i++)
    {
        recursos.enemigos[i].posicion = {0, 0};
        recursos.enemigos[i].velo = 0;
        recursos.enemigos[i].activo = false;
        recursos.enemigos[i].tipo = ene_basico;
        recursos.enemigos[i].resistencia = 0;
        recursos.enemigos[i].area_colision = {0, 0, 0, 0};
        recursos.enemigos[i].temp_pro = 0;
        recursos.enemigos[i].iter_pro = 0;

        for (j = 0; j < 10; j++)
        {
            recursos.enemigos[i].pro_ene[j].posicion = {0, 0};
            recursos.enemigos[i].pro_ene[j].velo = 0;
            recursos.enemigos[i].pro_ene[j].activo = false;
            recursos.enemigos[i].pro_ene[j].area_colision = {0, 0, 0, 0};
        }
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

                int zona_hud = 175;
                int pos_y = zona_hud + rand() % (alto - zona_hud - 140);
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

                    recursos.enemigos[i].posicion.x = ancho + 150;

                    recursos.enemigos[i].posicion.y = pos_y;
                    recursos.enemigos[i].tipo = (tipo_enemigo)(rand() % 5);

                    switch (recursos.enemigos[i].tipo)
                    {
                    case ene_basico:
                        recursos.enemigos[i].velo = 350 * recursos.dificultad_nivel;
                        recursos.enemigos[i].resistencia = 1;
                        recursos.enemigos[i].iter_pro = 2.0;
                        break;

                    case ene_rapido:
                        recursos.enemigos[i].velo = 550 * recursos.dificultad_nivel;
                        recursos.enemigos[i].resistencia = 1;
                        recursos.enemigos[i].iter_pro = 0.0;

                        break;

                    case ene_roca:
                        recursos.enemigos[i].velo = 250 * recursos.dificultad_nivel;
                        recursos.enemigos[i].resistencia = 2;
                        recursos.enemigos[i].iter_pro = 0.0;

                        break;

                    case ene_resis:
                        recursos.enemigos[i].velo = 420 * recursos.dificultad_nivel;
                        recursos.enemigos[i].resistencia = 2;
                        recursos.enemigos[i].iter_pro = 2.0;

                        break;

                    case ene_franco:
                        recursos.enemigos[i].velo = 350 * recursos.dificultad_nivel;
                        recursos.enemigos[i].resistencia = 2;
                        recursos.enemigos[i].iter_pro = 1.5;

                        break;
                    }
                    recursos.enemigos[i].temp_pro = 0;

                    recursos.enemigos[i].activo = true;

                    recursos.enemigos[i].area_colision = {
                        recursos.enemigos[i].posicion.x + 5,
                        recursos.enemigos[i].posicion.y + 5,
                        110,
                        110};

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

            recursos.enemigos[i].area_colision.x = recursos.enemigos[i].posicion.x + 5;
            recursos.enemigos[i].area_colision.y = recursos.enemigos[i].posicion.y + 5;

            if (recursos.enemigos[i].posicion.x + 120 < 0)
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

            DrawTexturePro(imagen, {0, 0, (float)imagen.width, (float)imagen.height}, {recursos.enemigos[i].posicion.x, recursos.enemigos[i].posicion.y, 120, 120}, {0, 0}, 0, WHITE);
        }
    }
}

void detectar_colisiones(sTrecur &recursos, pantalla_juego &pantalla)
{
    int i, j, k;
    for (i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (recursos.enemigos[i].activo == true)
        {
            if (CheckCollisionRecs(recursos.enemigos[i].area_colision, recursos.nave.area_colision))
            {
                // el choque se dibuja en el centro de la zona donde se tocan
                Rectangle choque = GetCollisionRec(recursos.enemigos[i].area_colision, recursos.nave.area_colision);

                crear_explosion(choque.x + choque.width / 2, choque.y + choque.height / 2);
                PlaySound(recursos.sonidos.colision);
                recursos.enemigos[i].activo = false;

                if (recursos.progreso.vidas > 0)
                {
                    recursos.progreso.vidas--;
                    PlaySound(recursos.sonidos.pierde_vida);
                }
            }
        }

        for (j = 0; j < 10; j++)
        {
            if (recursos.enemigos[i].pro_ene[j].activo == true)
            {
                if (CheckCollisionRecs(recursos.enemigos[i].pro_ene[j].area_colision, recursos.nave.area_colision))
                {
                    Rectangle choque = GetCollisionRec(recursos.enemigos[i].pro_ene[j].area_colision, recursos.nave.area_colision);

                    crear_explosion(choque.x + choque.width / 2, choque.y + choque.height / 2);
                    PlaySound(recursos.sonidos.colision);

                    recursos.enemigos[i].pro_ene[j].activo = false;

                    if (recursos.progreso.vidas > 0)
                    {
                        recursos.progreso.vidas--;
                        PlaySound(recursos.sonidos.pierde_vida);
                    }
                }
            }
        }

        for (k = 0; k < 5; k++)
        {
            if (recursos.enemigos[i].activo == true)
            {
                if (recursos.nave.pro_nave[k].activo == true)
                {
                    if (CheckCollisionRecs(recursos.nave.pro_nave[k].area_colision, recursos.enemigos[i].area_colision))
                    {
                        Rectangle choque = GetCollisionRec(recursos.nave.pro_nave[k].area_colision, recursos.enemigos[i].area_colision);

                        crear_explosion(choque.x + choque.width / 2, choque.y + choque.height / 2);
                        PlaySound(recursos.sonidos.colision);

                        recursos.nave.pro_nave[k].activo = false;

                        recursos.enemigos[i].resistencia--;

                        if (recursos.enemigos[i].resistencia <= 0)
                        {
                            crear_explosion(choque.x + choque.width / 2, choque.y + choque.height / 2);
                            PlaySound(recursos.sonidos.colision);

                            recursos.enemigos[i].activo = false;
                            recursos.progreso.puntuacion += 10;
                            recursos.puntos_n[recursos.progreso.nivel_actual] += 10;
                        }
                    }
                }
            }
        }

        // COLISION ENTRE PROYECTILES DE LA NAVE Y PROYECTILES ENEMIGOS
        for (j = 0; j < 10; j++)
        {
            if (recursos.enemigos[i].pro_ene[j].activo == true)
            {
                for (k = 0; k < 5; k++)
                {
                    if (recursos.nave.pro_nave[k].activo == true)
                    {
                        if (CheckCollisionRecs(
                                recursos.enemigos[i].pro_ene[j].area_colision,
                                recursos.nave.pro_nave[k].area_colision))
                        {
                            Rectangle choque = GetCollisionRec(
                                recursos.enemigos[i].pro_ene[j].area_colision,
                                recursos.nave.pro_nave[k].area_colision);

                            crear_explosion(
                                choque.x + choque.width / 2,
                                choque.y + choque.height / 2);
                            PlaySound(recursos.sonidos.colision);

                            recursos.enemigos[i].pro_ene[j].activo = false;
                            recursos.nave.pro_nave[k].activo = false;
                        }
                    }
                }
            }
        }
    }
}

void crear_explosion(float x, float y)
{
    Color colores[4] = {
        {248, 85, 28, 255},  // rojo
        {251, 146, 20, 255}, // naranja
        {255, 202, 2, 255},  // amarillo
        {255, 248, 220, 255} // crema
    };

    int creadas = 0;

    for (int i = 0; i < MAX_PARTICULAS && creadas < 60; i++)
    {
        if (particulas[i].activa == false)
        {
            float angulo = GetRandomValue(0, 359) * DEG2RAD;
            float rapidez = GetRandomValue(150, 500);

            particulas[i].pos = {x, y};
            particulas[i].vel = {cosf(angulo) * rapidez, sinf(angulo) * rapidez};
            particulas[i].vida_max = GetRandomValue(40, 90) / 100.0f;
            particulas[i].vida = particulas[i].vida_max;
            particulas[i].tam = GetRandomValue(2, 5) * 4;
            particulas[i].color = colores[GetRandomValue(0, 3)];
            particulas[i].activa = true;

            creadas++;
        }
    }

    onda_pos = {x, y};
    onda_t = 0.001f;
    destello = 0.6f;
    temblor = 0.35f;
}

void actualizar_particulas()
{
    float tiempo = GetFrameTime();

    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (particulas[i].activa)
        {
            particulas[i].pos.x += particulas[i].vel.x * tiempo;
            particulas[i].pos.y += particulas[i].vel.y * tiempo;

            // se frenan poco a poco
            particulas[i].vel.x *= (1.0f - 2.0f * tiempo);
            particulas[i].vel.y *= (1.0f - 2.0f * tiempo);

            particulas[i].vida -= tiempo;

            if (particulas[i].vida <= 0)
            {
                particulas[i].activa = false;
            }
        }
    }

    if (onda_t > 0)
    {
        onda_t += tiempo;
        if (onda_t > 0.4f)
        {
            onda_t = 0;
        }
    }

    if (destello > 0)
    {
        destello -= tiempo * 2.5f;
        if (destello < 0)
        {
            destello = 0;
        }
    }

    if (temblor > 0)
    {
        temblor -= tiempo;
        if (temblor < 0)
        {
            temblor = 0;
        }
    }
}

// Devuelve cuanto se mueve la pantalla en este momento (0,0 si no hay temblor)
Vector2 obtener_temblor()
{
    Vector2 mov = {0, 0};

    if (temblor > 0)
    {
        // la fuerza baja poco a poco hasta que termina el temblor
        float fuerza = 10.0f * (temblor / 0.35f);

        mov.x = (float)GetRandomValue(-100, 100) / 100.0f * fuerza;
        mov.y = (float)GetRandomValue(-100, 100) / 100.0f * fuerza;
    }

    return mov;
}

void d_particulas()
{
    // anillo de onda expansiva
    if (onda_t > 0)
    {
        float avance = onda_t / 0.4f;
        DrawCircleLines(onda_pos.x, onda_pos.y, 20 + avance * 130, Fade(WHITE, 1.0f - avance));
        DrawCircleLines(onda_pos.x, onda_pos.y, 14 + avance * 100, Fade({255, 202, 2, 255}, 1.0f - avance));
    }

    // cuadritos de la explosion
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (particulas[i].activa)
        {
            float vida = particulas[i].vida / particulas[i].vida_max;
            int lado = (int)(particulas[i].tam * (0.4f + 0.6f * vida));

            // se ajusta a una cuadricula de 4 px para que se vea pixelado
            int px = ((int)particulas[i].pos.x / 4) * 4;
            int py = ((int)particulas[i].pos.y / 4) * 4;

            DrawRectangle(px, py, lado, lado, Fade(particulas[i].color, vida));
        }
    }

    // destello blanco (un poco mas grande que la pantalla para que el temblor no deje bordes)
    if (destello > 0)
    {
        DrawRectangle(-20, -20, GetScreenWidth() + 40, GetScreenHeight() + 40, Fade(WHITE, destello * 0.5f));
    }
}

void dis_pro_ene(sTrecur &recursos)
{
    float tiempo = GetFrameTime();
    int i, j;

    for (i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (recursos.enemigos[i].activo == true)
        {
            if (recursos.enemigos[i].iter_pro > 0)
            {
                recursos.enemigos[i].temp_pro += tiempo;

                if (recursos.enemigos[i].temp_pro >= recursos.enemigos[i].iter_pro)
                {
                    for (j = 0; j < 10; j++)
                    {
                        if (recursos.enemigos[i].pro_ene[j].activo == false)
                        {
                            float pico_x = 0;
                            float pico_y = 52;

                            switch (recursos.enemigos[i].tipo)
                            {
                            case ene_basico:
                                pico_x = -7;
                                pico_y = 52;
                                break;

                            case ene_resis:
                                pico_x = -12;
                                pico_y = 50;
                                break;

                            case ene_franco:
                                pico_x = 2;
                                pico_y = 55;
                                break;

                            default:
                                break;
                            }

                            recursos.enemigos[i].pro_ene[j].posicion =
                                {
                                    recursos.enemigos[i].posicion.x + pico_x,
                                    recursos.enemigos[i].posicion.y + pico_y};

                            recursos.enemigos[i].pro_ene[j].velo = 600 * recursos.dificultad_nivel;

                            recursos.enemigos[i].pro_ene[j].area_colision =
                                {
                                    recursos.enemigos[i].pro_ene[j].posicion.x,
                                    recursos.enemigos[i].pro_ene[j].posicion.y,
                                    15,
                                    15};

                            recursos.enemigos[i].pro_ene[j].activo = true;
                            PlaySound(recursos.sonidos.pro_enemigos);
                            recursos.enemigos[i].temp_pro = 0;

                            break;
                        }
                    }
                }
            }
        }
    }
}

void mover_proye_ene(sTrecur &recursos)
{
    float tiempo;
    int i, j;
    tiempo = GetFrameTime();

    for (i = 0; i < MAX_ENEMIGOS; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (recursos.enemigos[i].pro_ene[j].activo == true)
            {
                recursos.enemigos[i].pro_ene[j].posicion.x -= recursos.enemigos[i].pro_ene[j].velo * tiempo;

                recursos.enemigos[i].pro_ene[j].area_colision.x = recursos.enemigos[i].pro_ene[j].posicion.x;

                recursos.enemigos[i].pro_ene[j].area_colision.y = recursos.enemigos[i].pro_ene[j].posicion.y;

                if (recursos.enemigos[i].pro_ene[j].posicion.x + recursos.enemigos[i].pro_ene[j].area_colision.width < 0)
                {
                    recursos.enemigos[i].pro_ene[j].activo = false;
                }
            }
        }
    }
}

void d_pro_ene(sTrecur &recursos)
{

    int i, j;

    for (i = 0; i < MAX_ENEMIGOS; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (recursos.enemigos[i].pro_ene[j].activo == true)
            {
                DrawRectangleRec(
                    recursos.enemigos[i].pro_ene[j].area_colision, RED);
            }
        }
    }
}

#endif
