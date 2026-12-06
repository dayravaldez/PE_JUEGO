// DAYRA VALDEZ MORALES:379231
// JUEGO

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <dos.h>
#include "raylib.h"
#include "mi_libreria_general.h"
#include "mi_libreria_nave.h"
#include "mi_libreria_escenario.h"
#include "mi_libreria_enemigos.h"

// d = dibujar

void dibujar(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void d_juego(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void d_desafio(pantalla_juego &pantalla, int ancho, int alto);
void d_victoria(pantalla_juego &pantalla, int ancho, int alto);
void d_gameover(pantalla_juego &pantalla, int ancho, int alto);
void cargar(sTrecur &recursos);
void d_menu(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void iniciar_areas_menu(sTboton &areas, int ancho, int alto);
void d_planetas(sTrecur &recursos);
void seleccionar_planeta(sTrecur &recursos, pantalla_juego &pantalla);

int main()
{
    srand(time(NULL));
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    int ancho = GetMonitorWidth(0);
    int alto = GetMonitorHeight(0);
    sTrecur recursos;

    InitWindow(ancho, alto, "A TRAVES DEL SISTEMA SOLAR");
    SetTargetFPS(60);

    ancho = GetScreenWidth();
    alto = GetScreenHeight();

    pantalla_juego pantalla = menu;

    cargar(recursos);
    iniciar_nave(recursos, ancho, alto);
    iniciar_escenario(recursos, 1);
    iniciar_enemigos(recursos);

    iniciar_areas_menu(recursos.areas, ancho, alto);

    while (!WindowShouldClose())
    {
        dibujar(pantalla, ancho, alto, recursos);
    }

    CloseWindow();

    return 0;
}

void dibujar(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    BeginDrawing();

    ClearBackground(BLACK);

    switch (pantalla)
    {
    case menu:

        d_menu(pantalla, ancho, alto, recursos);
        break;
    case juego:
        d_juego(pantalla, ancho, alto, recursos);

        break;
    case desafio:
        //  d_desafio(pantalla, ancho, alto);
        break;
    case victoria:
        //  d_victoria(pantalla, ancho, alto);

        break;
    case gameover:
        //   d_gameover(pantalla, ancho, alto);

        break;

    default:

        break;
    }
    //DrawText("A TRAVES DEL SISTEMA SOLAR", (ancho - anchotexto) / 2, (alto - 35) / 2, 35, WHITE);

    EndDrawing();
}

void cargar(sTrecur &recursos)
{
    recursos.imagenes.sol = LoadTexture("imagenes/sol.png");
    recursos.imagenes.cielo = LoadTexture("imagenes/fondo.png");
    recursos.imagenes.juego = LoadTexture("imagenes/fondo_juego.png");

    recursos.imagenes.planetas[0] = LoadTexture("imagenes/mercurio.png");
    recursos.imagenes.planetas[1] = LoadTexture("imagenes/venus.png");
    recursos.imagenes.planetas[2] = LoadTexture("imagenes/tierra.png");
    recursos.imagenes.planetas[3] = LoadTexture("imagenes/marte.png");
    recursos.imagenes.planetas[4] = LoadTexture("imagenes/jupiter.png");
    recursos.imagenes.planetas[5] = LoadTexture("imagenes/saturno.png");
    recursos.imagenes.planetas[6] = LoadTexture("imagenes/urano.png");
    recursos.imagenes.planetas[7] = LoadTexture("imagenes/neptuno.png");

    recursos.imagenes.ene_basico = LoadTexture("imagenes/ene_basico.png");
    recursos.imagenes.ene_perseguidor = LoadTexture("imagenes/ene_perseguidor.png");
    recursos.imagenes.ene_rapido = LoadTexture("imagenes/ene_rapido.png");
    recursos.imagenes.ene_resis = LoadTexture("imagenes/ene_resis.png");
    recursos.imagenes.ene_roca = LoadTexture("imagenes/ene_roca.png");
    recursos.imagenes.nave = LoadTexture("imagenes/nave.png");

    for (int i = 0; i < 8; i++)
    {
        recursos.planteas.desblo[i] = false;
    }

    recursos.planteas.desblo[7] = true;

    recursos.progreso.nivel_actual = 0;
    recursos.progreso.vidas = 3;
    recursos.progreso.puntuacion = 0;
    recursos.progreso.temp_nivel = 60.0f;
    recursos.progreso.temp_rest = 60.0f;
}

void d_menu(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    // ClearBackground(BLACK);
    int an_tx;

    DrawTexturePro(recursos.imagenes.cielo, {0, 0, (float)recursos.imagenes.cielo.width, (float)recursos.imagenes.cielo.height}, {0, 0, (float)ancho, (float)alto}, {0, 0}, 0, WHITE);
    d_planetas(recursos);
    seleccionar_planeta(recursos, pantalla);

    //char titulo[] = "A TRAVES DEL SISTEMA SOLAR";
    //an_tx = MeasureText(titulo, 40);
    //DrawText(titulo, (ancho - an_tx) / 2, 50, 40, WHITE);

    int tam_texto = 30;
    int ancho_texto = MeasureText("COMENZAR", tam_texto);
    DrawRectangleRec(recursos.areas.comenzar, DARKBLUE);
    DrawRectangleLinesEx(recursos.areas.comenzar, 2, WHITE);

    DrawText("COMENZAR",
             recursos.areas.comenzar.x + (recursos.areas.comenzar.width - ancho_texto) / 2,
             recursos.areas.comenzar.y + (recursos.areas.comenzar.height - tam_texto) / 2,
             tam_texto,
             YELLOW);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, recursos.areas.comenzar))
        {
            if (recursos.progreso.nivel_actual != 0)
            {
                pantalla = juego;
            }
        }
    }
}

void d_juego(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    char *nombres[8] =
        {
            (char *)"NEPTUNO",
            (char *)"URANO",
            (char *)"SATURNO",
            (char *)"JUPITER",
            (char *)"MARTE",
            (char *)"TIERRA",
            (char *)"VENUS",
            (char *)"MERCURIO"};

    mover_escenario(recursos);
    d_escenario(recursos, ancho, alto);

    mover_nave(recursos, ancho, alto);

    generar_enemigo(recursos, ancho, alto);
    mover_enemigos(recursos);
    detectar_colisiones(recursos);

    d_enemigos(recursos);
    d_nave(recursos);

    DrawText(
        TextFormat("TIEMPO: %02d", (int)recursos.progreso.temp_rest),
        30,
        30,
        30,
        WHITE);

    const char *texto_nivel = TextFormat("NIVEL: %d", recursos.progreso.nivel_actual + 1);
    const char *texto_planeta = nombres[recursos.progreso.nivel_actual];

    DrawText(
        texto_nivel,
        ancho - MeasureText(texto_nivel, 30) - 30,
        30,
        30,
        WHITE);

    DrawText(
        texto_planeta,
        ancho - MeasureText(texto_planeta, 30) - 30,
        70,
        30,
        WHITE);
    float tiempo = GetFrameTime();

    if (recursos.progreso.temp_rest > 0)
    {
        recursos.progreso.temp_rest -= tiempo;

        if (recursos.progreso.temp_rest < 0)
        {
            recursos.progreso.temp_rest = 0;
        }
    }

    if (recursos.progreso.temp_rest <= 0)
    {
        pantalla = gameover;
    }
}

void d_desafio(pantalla_juego &pantalla, int ancho, int alto)
{
}

void d_victoria(pantalla_juego &pantalla, int ancho, int alto)
{
}

void d_gameover(pantalla_juego &pantalla, int ancho, int alto)
{

    char titulo[] = "A TRAVES DEL SISTEMA SOLAR";
    int anchotexto = MeasureText(titulo, 40);

    DrawText(titulo, (ancho - anchotexto) / 2, alto / 3, 40, WHITE);

    DrawText("COMENZAR", ancho / 2 - 80, alto / 2, 30, YELLOW);
}

void iniciar_areas_menu(sTboton &areas, int ancho, int alto)
{
    float y = alto * 0.50f;

    areas.comenzar = {ancho / 2.0f - 100, alto - 150, 200, 60};

    // Sol
   // areas.sol = {{ancho * 0.08f, y}, 80};

    // Planetas en orden desde el Sol
    areas.planetas[0] = {{ancho * 0.19f, y - 15}, 25}; // Mercurio
    areas.planetas[1] = {{ancho * 0.28f, y + 10}, 38}; // Venus
    areas.planetas[2] = {{ancho * 0.37f, y - 10}, 40}; // Tierra
    areas.planetas[3] = {{ancho * 0.46f, y + 15}, 30}; // Marte
    areas.planetas[4] = {{ancho * 0.57f, y}, 60};      // Júpiter
    areas.planetas[5] = {{ancho * 0.69f, y + 10}, 55}; // Saturno
    areas.planetas[6] = {{ancho * 0.81f, y - 10}, 40}; // Urano
    areas.planetas[7] = {{ancho * 0.93f, y}, 35};      // Neptuno
}

void d_planetas(sTrecur &recursos)
{
    // Dibujar el Sol
    DrawTexturePro(recursos.imagenes.sol,
                   {0, 0,
                    (float)recursos.imagenes.sol.width,
                    (float)recursos.imagenes.sol.height},
                   {recursos.areas.sol.centro.x - recursos.areas.sol.radio,
                    recursos.areas.sol.centro.y - recursos.areas.sol.radio,
                    recursos.areas.sol.radio * 2,
                    recursos.areas.sol.radio * 2},
                   {0, 0}, 0, WHITE);

    // Dibujar los planetas
    for (int i = 0; i < 8; i++)
    {

        // Iluminar el planeta seleccionado
        if (recursos.progreso.nivel_actual == 8 - i)
        {
            DrawCircleGradient(
                recursos.areas.planetas[i].centro,
                recursos.areas.planetas[i].radio + 20,
                Fade(YELLOW, 0.45f),
                Fade(BLANK, 0.0f));

            DrawCircleLines(
                recursos.areas.planetas[i].centro.x,
                recursos.areas.planetas[i].centro.y,
                recursos.areas.planetas[i].radio + 8,
                YELLOW);
        }

        DrawTexturePro(recursos.imagenes.planetas[i],
                       {0, 0,
                        (float)recursos.imagenes.planetas[i].width,
                        (float)recursos.imagenes.planetas[i].height},
                       {recursos.areas.planetas[i].centro.x - recursos.areas.planetas[i].radio,
                        recursos.areas.planetas[i].centro.y - recursos.areas.planetas[i].radio,
                        recursos.areas.planetas[i].radio * 2,
                        recursos.areas.planetas[i].radio * 2},
                       {0, 0}, 0, WHITE);
    }
}

void seleccionar_planeta(sTrecur &recursos, pantalla_juego &pantalla)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        for (int i = 0; i < 8; i++)
        {
            if (CheckCollisionPointCircle(mouse, recursos.areas.planetas[i].centro, recursos.areas.planetas[i].radio))
            {
                if (recursos.planteas.desblo[i])
                {
                    recursos.progreso.nivel_actual = 8 - i;
                    // pantalla = juego;
                }

                break;
            }
        }
    }
}

void configurar_nivel(sTrecur &recursos)
{
    switch (recursos.progreso.nivel_actual)
    {
    case 0: // NEPTUNO
        recursos.inter_gene = 2.0;
        break;

    case 1: // URANO
        recursos.inter_gene = 1.8;
        break;

    case 2: // SATURNO
        recursos.inter_gene = 1.6;
        break;

    case 3: // JUPITER
        recursos.inter_gene = 1.4;
        break;

    case 4: // MARTE
        recursos.inter_gene = 1.2;
        break;

    case 5: // TIERRA
        recursos.inter_gene = 1.0;
        break;

    case 6: // VENUS
        recursos.inter_gene = 0.8;
        break;

    case 7: // MERCURIO
        recursos.inter_gene = 0.6;
        break;
    }
}