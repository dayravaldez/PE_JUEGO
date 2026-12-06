#ifndef PREGUNTAS_LIBRERIA_H
#define PREGUNTAS_LIBRERIA_H

#include "raylib.h"
#include "mi_libreria_general.h"

#define MAX_PREGUNTAS 6
#define MAX_NIVELES 8

#include "my_string.h"

void cargar_preguntas(sTrecur &recursos);
void seleccionar_preguntas(sTrecur &recursos);
sTpregunta obtener_pregunta(sTrecur &recursos, int numero);
void d_pregunta(sTrecur &recursos, int ancho, int alto);
void iniciar_respuestas_pregunta(sTrecur &recursos, int ancho, int alto);
void actualizar_respuestas_pregunta(sTrecur &recursos);
void reiniciar_pregunta(sTrecur &recursos, int ancho, int alto);

void d_desafio(sTrecur &recursos, pantalla_juego &pantalla, int ancho, int alto);
void generar_respuestas_desafio(sTrecur &recursos);
void actualizar_desafio(sTrecur &recursos, pantalla_juego &pantalla);

void cargar_preguntas(sTrecur &recursos)
{
    // NEPTUNO

    // PREGUNTA 1
    copiar("¿CUAL ES EL PLANETA MAS ALEJADO DEL SOL?",
           recursos.preguntas[0][0].pregunta);

    copiar("NEPTUNO", recursos.preguntas[0][0].respuestas[0]);
    copiar("URANO", recursos.preguntas[0][0].respuestas[1]);
    copiar("SATURNO", recursos.preguntas[0][0].respuestas[2]);

    recursos.preguntas[0][0].respuesta_correcta = 0;

    // PREGUNTA 2
    copiar("¿DE QUE COLOR SE OBSERVA PRINCIPALMENTE NEPTUNO?",
           recursos.preguntas[0][1].pregunta);

    copiar("ROJO", recursos.preguntas[0][1].respuestas[0]);
    copiar("AZUL", recursos.preguntas[0][1].respuestas[1]);
    copiar("AMARILLO", recursos.preguntas[0][1].respuestas[2]);

    recursos.preguntas[0][1].respuesta_correcta = 1;

    // PREGUNTA 3
    copiar("¿QUE TIPO DE PLANETA ES NEPTUNO?",
           recursos.preguntas[0][2].pregunta);

    copiar("PLANETA ROCOSO", recursos.preguntas[0][2].respuestas[0]);
    copiar("GIGANTE GASEOSO", recursos.preguntas[0][2].respuestas[1]);
    copiar("GIGANTE HELADO", recursos.preguntas[0][2].respuestas[2]);

    recursos.preguntas[0][2].respuesta_correcta = 2;

    // PREGUNTA 4
    copiar("¿CUANTO TARDA NEPTUNO EN DAR UNA VUELTA AL SOL?",
           recursos.preguntas[0][3].pregunta);

    copiar("165 AÑOS TERRESTRES", recursos.preguntas[0][3].respuestas[0]);
    copiar("365 DIAS", recursos.preguntas[0][3].respuestas[1]);
    copiar("12 AÑOS TERRESTRES", recursos.preguntas[0][3].respuestas[2]);

    recursos.preguntas[0][3].respuesta_correcta = 0;

    // PREGUNTA 5
    copiar("¿CUAL ES LA LUNA MAS GRANDE DE NEPTUNO?",
           recursos.preguntas[0][4].pregunta);

    copiar("EUROPA", recursos.preguntas[0][4].respuestas[0]);
    copiar("TITAN", recursos.preguntas[0][4].respuestas[1]);
    copiar("TRITON", recursos.preguntas[0][4].respuestas[2]);

    recursos.preguntas[0][4].respuesta_correcta = 2;

    // PREGUNTA 6
    copiar("¿EN QUE AÑO FUE DESCUBIERTO NEPTUNO?",
           recursos.preguntas[0][5].pregunta);

    copiar("1781", recursos.preguntas[0][5].respuestas[0]);
    copiar("1846", recursos.preguntas[0][5].respuestas[1]);
    copiar("1930", recursos.preguntas[0][5].respuestas[2]);

    recursos.preguntas[0][5].respuesta_correcta = 1;
}

void seleccionar_preguntas(sTrecur &recursos)
{
    int cantidad = 0;

    while (cantidad < 3)
    {
        int aleatoria = rand() % 6;
        int repetida = 0;

        for (int i = 0; i < cantidad; i++)
        {
            if (recursos.progreso.preguntas_seleccionadas[i] == aleatoria)
            {
                repetida = 1;
            }
        }

        if (repetida == 0)
        {
            recursos.progreso.preguntas_seleccionadas[cantidad] = aleatoria;
            cantidad++;
        }
    }
}

sTpregunta obtener_pregunta(sTrecur &recursos, int numero)
{
    int indice;
    indice = recursos.progreso.preguntas_seleccionadas[numero];

    return recursos.preguntas[recursos.progreso.nivel_actual][indice];
}

void d_pregunta(sTrecur &recursos, int ancho, int alto)
{
    sTpregunta pregunta = obtener_pregunta(
        recursos,
        recursos.progreso.preguntas_completadas);

    // DIBUJAR EL ENUNCIADO
    DrawText(
        pregunta.pregunta,
        (ancho - MeasureText(pregunta.pregunta, 30)) / 2,
        40,
        30,
        WHITE);

    // DIBUJAR LAS TRES RESPUESTAS
    for (int i = 0; i < 3; i++)
    {
        if (recursos.respuestas_pregunta[i].activo == 1)
        {
            Rectangle area =
                recursos.respuestas_pregunta[i].area_colision;

            DrawRectangleRec(area, DARKBLUE);
            DrawRectangleLinesEx(area, 3, WHITE);

            DrawText(
                pregunta.respuestas[i],
                area.x + 15,
                area.y + (area.height - 22) / 2,
                22,
                WHITE);
        }
    }
}

void iniciar_respuestas_pregunta(sTrecur &recursos, int ancho, int alto)
{
    sTpregunta pregunta = obtener_pregunta(
        recursos,
        recursos.progreso.preguntas_completadas);

    int ancho_maximo = 0, ancho_rectangulo, ancho_texto, i;

    // CALCULAR EL ANCHO DE LA RESPUESTA MAS LARGA
    for (i = 0; i < 3; i++)
    {
        ancho_texto = MeasureText(pregunta.respuestas[i], 22);

        if (ancho_texto > ancho_maximo)
        {
            ancho_maximo = ancho_texto;
        }
    }

    ancho_rectangulo = ancho_maximo + 30;

    // INICIALIZAR LAS TRES RESPUESTAS
    for (int i = 0; i < 3; i++)
    {
        recursos.respuestas_pregunta[i].posicion.x = ancho;

        recursos.respuestas_pregunta[i].posicion.y =
            (alto * (i + 1) / 4) - 30;

        recursos.respuestas_pregunta[i].velo = 300.0f;

        recursos.respuestas_pregunta[i].area_colision =
            {
                recursos.respuestas_pregunta[i].posicion.x,
                recursos.respuestas_pregunta[i].posicion.y,
                (float)ancho_rectangulo,
                55};

        recursos.respuestas_pregunta[i].activo = 1;
    }
}

void actualizar_respuestas_pregunta(sTrecur &recursos)
{
    float tiempo = GetFrameTime();

    if (recursos.progreso.preguntas_completadas < 3)
    {
        sTpregunta pregunta = obtener_pregunta(
            recursos,
            recursos.progreso.preguntas_completadas);

        for (int i = 0; i < 3; i++)
        {
            if (recursos.respuestas_pregunta[i].activo == 1)
            {
                recursos.respuestas_pregunta[i].posicion.x -=
                    recursos.respuestas_pregunta[i].velo * tiempo;

                recursos.respuestas_pregunta[i].area_colision.x =
                    recursos.respuestas_pregunta[i].posicion.x;

                if (CheckCollisionRecs(
                        recursos.nave.area_colision,
                        recursos.respuestas_pregunta[i].area_colision))
                {
                    if (i == pregunta.respuesta_correcta)
                    {
                        recursos.progreso.puntuacion += 10;
                    }
                    else
                    {
                        recursos.progreso.puntuacion -= 10;
                        recursos.progreso.vidas--;
                    }

                    for (int j = 0; j < 3; j++)
                    {
                        recursos.respuestas_pregunta[j].activo = 0;
                    }

                    recursos.progreso.preguntas_completadas++;
                    recursos.progreso.temp_espera_pregunta = 10.0;

                    break;
                }
            }
        }
    }
}

void reiniciar_pregunta(sTrecur &recursos, int ancho, int alto)
{
    iniciar_respuestas_pregunta(recursos, ancho, alto);
}

////// desafio

void d_desafio(sTrecur &recursos, pantalla_juego &pantalla, int ancho, int alto)
{
    int i;

    DrawText(
        recursos.pregu_planet.pregunta,
        (ancho - MeasureText(recursos.pregu_planet.pregunta, 30)) / 2,
        40,
        30,
        WHITE);

    for (i = 0; i < 3; i++)
    {
        if (recursos.respuestas_desafio[i].activo == 1)
        {
            int planeta = recursos.pregu_planet.respuestas[i];

            Rectangle area = recursos.respuestas_desafio[i].area_colision;

            DrawRectangleRec(area, DARKBLUE);
            DrawRectangleLinesEx(area, 3, WHITE);

            const char *texto = recursos.nombres_planetas[planeta];

            DrawText(
                texto,
                area.x + 10,
                area.y + 15,
                25,
                WHITE);
        }
    }
}

void actualizar_desafio(sTrecur &recursos, pantalla_juego &pantalla)
{
    float tiempo = GetFrameTime();
    int i, j, sig;

    for (i = 0; i < 3; i++)
    {
        if (recursos.respuestas_desafio[i].activo == 1)
        {
            recursos.respuestas_desafio[i].posicion.x -=
                recursos.respuestas_desafio[i].velo * tiempo;

            recursos.respuestas_desafio[i].area_colision.x =
                recursos.respuestas_desafio[i].posicion.x;

            // COMPROBAR COLISION CON LA NAVE
            if (CheckCollisionRecs(
                    recursos.nave.area_colision,
                    recursos.respuestas_desafio[i].area_colision))
            {
                // DESACTIVAR LAS TRES RESPUESTAS
                for (j = 0; j < 3; j++)
                {
                    recursos.respuestas_desafio[j].activo = 0;
                }

                // COMPROBAR SI EL PLANETA ES CORRECTO
                if (i == recursos.pregu_planet.respuesta_correcta)
                {
                    sig = recursos.progreso.nivel_actual + 1;

                    recursos.planteas.desblo[7 - sig] = true;

                    recursos.progreso.nivel_actual = sig;
                }
                else
                {
                    pantalla = gameover;
                }

                return;
            }

            // COMPROBAR SI LA RESPUESTA SALIO DE LA PANTALLA
            if (recursos.respuestas_desafio[i].area_colision.x +
                    recursos.respuestas_desafio[i].area_colision.width <
                0)
            {
                pantalla = gameover;

                for (int j = 0; j < 3; j++)
                {
                    recursos.respuestas_desafio[j].activo = 0;
                }

                return;
            }
        }
    }
}

void generar_respuestas_desafio(sTrecur &recursos)
{
    int nivel = recursos.progreso.nivel_actual;
    int correcta = nivel + 1;
    int posicion_correcta = rand() % 3;

    for (int i = 0; i < 3; i++)
    {
        recursos.pregu_planet.respuestas[i] = -1;
    }

    recursos.pregu_planet.respuestas[posicion_correcta] = correcta;

    int cantidad = 0;

    while (cantidad < 2)
    {
        int aleatoria = rand() % 8;
        int valida = 1;

        if (aleatoria == nivel)
        {
            valida = 0;
        }

        if (aleatoria == correcta)
        {
            valida = 0;
        }

        for (int i = 0; i < 3; i++)
        {
            if (recursos.pregu_planet.respuestas[i] == aleatoria)
            {
                valida = 0;
            }
        }

        if (valida == 1)
        {
            for (int i = 0; i < 3; i++)
            {
                if (recursos.pregu_planet.respuestas[i] == -1)
                {
                    recursos.pregu_planet.respuestas[i] = aleatoria;
                    cantidad++;
                    break;
                }
            }
        }
    }

    recursos.pregu_planet.respuesta_correcta = posicion_correcta;
}

void iniciar_respuestas_desafio(sTrecur &recursos, int ancho, int alto)
{
    int i;

    generar_respuestas_desafio(recursos);

    for (i = 0; i < 3; i++)
    {
        recursos.respuestas_desafio[i].posicion.x = ancho;
        recursos.respuestas_desafio[i].posicion.y = (alto * (i + 1) / 4) - 30;

        recursos.respuestas_desafio[i].velo = 300.0f;

        recursos.respuestas_desafio[i].area_colision =
            {
                recursos.respuestas_desafio[i].posicion.x,
                recursos.respuestas_desafio[i].posicion.y,
                200,
                60};

        recursos.respuestas_desafio[i].activo = 1;
    }
}

#endif