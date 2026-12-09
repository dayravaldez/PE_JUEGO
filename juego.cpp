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
#include "mi_libreria_preguntas.h"
#include "mi_libreria_sonido.h"

// d = dibujar

void dibujar(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void d_juego(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void d_victoria(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void d_gameover(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void cargar(sTrecur &recursos);
void d_menu(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos);
void iniciar_areas_menu(sTboton &areas, int ancho, int alto);
void d_planetas(sTrecur &recursos);
void seleccionar_planeta(sTrecur &recursos, pantalla_juego &pantalla);
void configurar_nivel(sTrecur &recursos);
int d_boton_menu(Texture2D imagenes[2], int ancho, int y);
void d_vidas(sTrecur &recursos, int x, int y);

// segundos que falta para ocultar el mensaje de "avanzaste de nivel"
float temp_mensaje_nivel = 0;

int main()
{
    srand(time(NULL));
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    int ancho = GetMonitorWidth(0);
    int alto = GetMonitorHeight(0);
    sTrecur recursos;

    InitWindow(ancho, alto, "A TRAVES DEL SISTEMA SOLAR");
    InitAudioDevice();

    SetTargetFPS(60);

    ancho = GetScreenWidth();
    alto = GetScreenHeight();

    pantalla_juego pantalla = menu;

    cargar(recursos);
    cargar_sonidos(recursos);

    cargar_preguntas(recursos);
    configurar_nivel(recursos);

    iniciar_nave(recursos, ancho, alto);
    iniciar_escenario(recursos, 1);
    iniciar_enemigos(recursos);

    iniciar_areas_menu(recursos.areas, ancho, alto);

    while (recursos.salir_juego == false)
    {
        dibujar(pantalla, ancho, alto, recursos);

        if (WindowShouldClose())
        {
            recursos.salir_juego = true;
        }
    }

    liberar_sonidos(recursos);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

void dibujar(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    actualizar_musica(recursos, pantalla);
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

    case victoria:
        d_victoria(pantalla, ancho, alto, recursos);
        break;
    case gameover:
        d_gameover(pantalla, ancho, alto, recursos);
        break;

        break;

    default:

        break;
    }
    EndDrawing();
}

void cargar(sTrecur &recursos)
{

    recursos.imagenes.cielo = LoadTexture("imagenes/fondo.png");
    recursos.imagenes.juego = LoadTexture("imagenes/fondo_juego.png");
    recursos.imagenes.fondo_victoria = LoadTexture("imagenes/fondo_victoria.png");
    recursos.imagenes.fondo_gameover = LoadTexture("imagenes/fondo_gameover.png");
    SetTextureFilter(recursos.imagenes.fondo_victoria, TEXTURE_FILTER_POINT);
    SetTextureFilter(recursos.imagenes.fondo_gameover, TEXTURE_FILTER_POINT);

    recursos.imagenes.planetas[0] = LoadTexture("imagenes/mercurio.png");
    recursos.imagenes.planetas[1] = LoadTexture("imagenes/venus.png");
    recursos.imagenes.planetas[2] = LoadTexture("imagenes/tierra.png");
    recursos.imagenes.planetas[3] = LoadTexture("imagenes/marte.png");
    recursos.imagenes.planetas[4] = LoadTexture("imagenes/jupiter.png");
    recursos.imagenes.planetas[5] = LoadTexture("imagenes/saturno.png");
    recursos.imagenes.planetas[6] = LoadTexture("imagenes/urano.png");
    recursos.imagenes.planetas[7] = LoadTexture("imagenes/neptuno.png");

    recursos.imagenes.planetas_gris[0] = LoadTexture("imagenes/mercurio_gris.png");
    recursos.imagenes.planetas_gris[1] = LoadTexture("imagenes/venus_gris.png");
    recursos.imagenes.planetas_gris[2] = LoadTexture("imagenes/tierra_gris.png");
    recursos.imagenes.planetas_gris[3] = LoadTexture("imagenes/marte_gris.png");
    recursos.imagenes.planetas_gris[4] = LoadTexture("imagenes/jupiter_gris.png");
    recursos.imagenes.planetas_gris[5] = LoadTexture("imagenes/saturno_gris.png");
    recursos.imagenes.planetas_gris[6] = LoadTexture("imagenes/urano_gris.png");

    recursos.imagenes.ene_basico = LoadTexture("imagenes/ene_basico.png");
    recursos.imagenes.ene_franco = LoadTexture("imagenes/ene_perseguidor.png");
    recursos.imagenes.ene_rapido = LoadTexture("imagenes/ene_rapido.png");
    recursos.imagenes.ene_resis = LoadTexture("imagenes/ene_resis.png");
    recursos.imagenes.ene_roca = LoadTexture("imagenes/ene_roca.png");

    recursos.imagenes.boton_comenzar[0] = LoadTexture("imagenes/boton_comenzar.png");
    recursos.imagenes.boton_comenzar[1] = LoadTexture("imagenes/boton_comenzar_sel.png");
    recursos.imagenes.boton_salir[0] = LoadTexture("imagenes/boton_salir.png");
    recursos.imagenes.boton_salir[1] = LoadTexture("imagenes/boton_salir_sel.png");
    recursos.imagenes.boton_victoria[0] = LoadTexture("imagenes/boton_victoria.png");
    recursos.imagenes.boton_victoria[1] = LoadTexture("imagenes/boton_victoria_sel.png");
    recursos.imagenes.boton_gameover[0] = LoadTexture("imagenes/boton_gameover.png");
    recursos.imagenes.boton_gameover[1] = LoadTexture("imagenes/boton_gameover_sel.png");
    recursos.imagenes.vida_llena = LoadTexture("imagenes/vida_llena.png");
    recursos.imagenes.vida_vacia = LoadTexture("imagenes/vida_vacia.png");

    recursos.sonidos.desafio = LoadSound("sonido/desafio.wav");

    for (int i = 0; i < 8; i++)
    {
        recursos.planteas.desblo[i] = false;
    }

    recursos.planteas.desblo[7] = true;

    recursos.progreso.nivel_actual = -1;
    recursos.progreso.vidas = 3;
    recursos.progreso.puntuacion = 0;
    recursos.progreso.temp_nivel = 90.0;
    recursos.progreso.temp_rest = 90.0;
    recursos.progreso.preguntas_completadas = 0;
    recursos.progreso.temp_espera_pregunta = 10.0;
    recursos.progreso.preguntas_correctas = 0;
    recursos.dificultad_nivel = 1.0;

    copiar("NEPTUNO", recursos.nombres_planetas[0]);
    copiar("URANO", recursos.nombres_planetas[1]);
    copiar("SATURNO", recursos.nombres_planetas[2]);
    copiar("JUPITER", recursos.nombres_planetas[3]);
    copiar("MARTE", recursos.nombres_planetas[4]);
    copiar("TIERRA", recursos.nombres_planetas[5]);
    copiar("VENUS", recursos.nombres_planetas[6]);
    copiar("MERCURIO", recursos.nombres_planetas[7]);
    copiar("¿QUE PLANETA SIGUE?", recursos.pregu_planet.pregunta);

    for (int i = 0; i < 3; i++)
    {
        recursos.respuestas_desafio[i].activo = 0;
    }
    recursos.audio_cargado = 0;
    recursos.salir_juego = false;

    recursos.progreso.temp_inicio_desafio = -1.0;

    for (int k = 0; k < 8; k++)
    {
        recursos.puntos_n[k] = 0;
    }
    recursos.progreso.puntuacion = 0;
    recursos.progreso.puntuacion_inicio_nivel = 0;
}

void d_menu(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    DrawTexturePro(recursos.imagenes.cielo, {0, 0, (float)recursos.imagenes.cielo.width, (float)recursos.imagenes.cielo.height}, {0, 0, (float)ancho, (float)alto}, {0, 0}, 0, WHITE);
    d_planetas(recursos);
    seleccionar_planeta(recursos, pantalla);

    Vector2 mouse = GetMousePosition();
    int sobre_comenzar = CheckCollisionPointRec(mouse, recursos.areas.comenzar);
    int sobre_salir = CheckCollisionPointRec(mouse, recursos.areas.salir);

    Texture2D img_comenzar = recursos.imagenes.boton_comenzar[sobre_comenzar];
    Texture2D img_salir = recursos.imagenes.boton_salir[sobre_salir];

    DrawTexturePro(img_comenzar,
                   {0, 0, (float)img_comenzar.width, (float)img_comenzar.height},
                   recursos.areas.comenzar,
                   {0, 0}, 0, WHITE);

    DrawTexturePro(img_salir,
                   {0, 0, (float)img_salir.width, (float)img_salir.height},
                   recursos.areas.salir,
                   {0, 0}, 0, WHITE);

    if (recursos.progreso.nivel_actual == -1)
    {
        const char *mensaje = "SELECCIONA UN PLANETA PARA COMENZAR";
        int tamano = 30;
        int ancho_texto = MeasureText(mensaje, tamano);

        DrawText(mensaje, (ancho - ancho_texto) / 2, alto - 210, tamano, WHITE);
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (sobre_comenzar || sobre_salir)
        {
            PlaySound(recursos.sonidos.click_boton);
        }

        if (sobre_comenzar)
        {
            if (recursos.progreso.nivel_actual != -1)
            {
                recursos.progreso.puntuacion -= recursos.puntos_n[recursos.progreso.nivel_actual];

                // REINICIAR LOS PUNTOS GUARDADOS DEL NIVEL
                recursos.puntos_n[recursos.progreso.nivel_actual] = 0;

                // GUARDAR LA PUNTUACION INICIAL
                recursos.progreso.puntuacion_inicio_nivel = recursos.progreso.puntuacion;

                reiniciar_puntos_nivel(recursos);
                pantalla = juego;
            }
        }

        if (sobre_salir)
        {
            recursos.salir_juego = true;
        }
    }
}

void d_mensaje_nivel(sTrecur &recursos, int ancho)
{
    if (temp_mensaje_nivel <= 0)
    {
        return;
    }

    temp_mensaje_nivel -= GetFrameTime();

    if (temp_mensaje_nivel <= 0)
    {
        temp_mensaje_nivel = 0;
        return;
    }

    // en el ultimo medio segundo se desvanece
    float alfa = 1.0f;

    if (temp_mensaje_nivel < 0.5f)
    {
        alfa = temp_mensaje_nivel / 0.5f;
    }

    Color verde = {120, 255, 160, 255};

    const char *titulo = "¡HAS AVANZADO DE NIVEL!";
    const char *detalle = TextFormat("NIVEL %d: %s", recursos.progreso.nivel_actual + 1,
                                     recursos.nombres_planetas[recursos.progreso.nivel_actual]);

    int ancho_titulo = MeasureText(titulo, 32);
    int ancho_detalle = MeasureText(detalle, 24);
    int ancho_texto = ancho_titulo;

    if (ancho_detalle > ancho_texto)
    {
        ancho_texto = ancho_detalle;
    }

    Rectangle panel = {(float)((ancho - ancho_texto) / 2 - 35), 100, (float)ancho_texto + 70, 90};

    DrawRectangleRounded(panel, 0.35f, 10, Fade(BLACK, 0.75f * alfa));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 7, Fade(verde, 0.25f * alfa));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 2, Fade(verde, alfa));

    DrawText(titulo, (ancho - ancho_titulo) / 2 + 2, 114 + 2, 32, Fade(BLACK, alfa));
    DrawText(titulo, (ancho - ancho_titulo) / 2, 114, 32, Fade(verde, alfa));
    DrawText(detalle, (ancho - ancho_detalle) / 2, 154, 24, Fade(WHITE, alfa));
}

void d_juego(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
    {
        if (recursos.audio_cargado == 1)
        {
            StopSound(recursos.audio_pregunta);
        }

        recursos.progreso.vidas = 3;
        recursos.progreso.nivel_actual = -1;
        iniciar_nave(recursos, ancho, alto);
        iniciar_enemigos(recursos);
        pantalla = menu;
        return;
    }

    Camera2D camara = {0};
    camara.zoom = 1.0f;
    camara.offset = obtener_temblor();

    BeginMode2D(camara);

    mover_escenario(recursos);
    d_escenario(recursos, ancho, alto);

    mover_nave(recursos, ancho, alto);
    dis_pro_nave(recursos);
    move_pro_nave(recursos, ancho);

    generar_enemigo(recursos, ancho, alto);
    mover_enemigos(recursos);

    dis_pro_ene(recursos);
    mover_proye_ene(recursos);

    detectar_colisiones(recursos, pantalla);

    d_enemigos(recursos);
    d_pro_ene(recursos);
    d_nave(recursos);

    actualizar_particulas();
    d_particulas();

    EndMode2D();

    DrawText(
        TextFormat("TIEMPO: %02d", (int)recursos.progreso.temp_rest),
        25,
        15,
        24,
        WHITE);

    DrawText(
        TextFormat("PUNTOS: %d", recursos.progreso.puntuacion),
        25,
        45,
        24,
        YELLOW);

    d_vidas(recursos, 25, 75);

    const char *texto_menu = "PRESIONA ENTER PARA IR AL MENU";
    DrawText(texto_menu, (ancho - MeasureText(texto_menu, 22)) / 2, 15, 22, Fade(WHITE, 0.7f));

    const char *texto_nivel = TextFormat("NIVEL: %d", recursos.progreso.nivel_actual + 1);
    const char *texto_planeta = recursos.nombres_planetas[recursos.progreso.nivel_actual];

    DrawText(
        texto_nivel,
        ancho - MeasureText(texto_nivel, 24) - 25,
        15,
        24,
        WHITE);

    DrawText(
        texto_planeta,
        ancho - MeasureText(texto_planeta, 24) - 25,
        45,
        24,
        WHITE);

    d_mensaje_nivel(recursos, ancho);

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

    if (recursos.progreso.vidas <= 0)
    {
        recursos.progreso.temp_gameover -= tiempo;

        if (recursos.progreso.temp_gameover <= 0)
        {
            pantalla = gameover;
        }

        return;
    }

    recursos.progreso.temp_gameover = 1.0f;

    if (recursos.progreso.preguntas_completadas < 3)
    {
        if (recursos.respuestas_pregunta[0].activo == 0)
        {
            if (recursos.progreso.temp_espera_pregunta > 0)
            {
                recursos.progreso.temp_espera_pregunta -= GetFrameTime();
            }
            else
            {
                reiniciar_pregunta(recursos, ancho, alto);
            }
        }

        if (recursos.respuestas_pregunta[0].activo == 1)
        {
            actualizar_respuestas_pregunta(recursos, pantalla);
            if (recursos.progreso.preguntas_completadas < 3)
            {
                d_pregunta(recursos, ancho, alto);
            }
        }
    }

    // INICIAR EL DESAFIO DESPUES DE LAS TRES PREGUNTAS
    if (recursos.progreso.preguntas_completadas == 3)
    {

        // COMPROBAR SI RESPONDIO CORRECTAMENTE AL MENOS DOS PREGUNTAS
        if (recursos.progreso.preguntas_correctas < 2)
        {
            pantalla = gameover;
            return;
        }

        // COMPROBAR SI SE COMPLETO EL ULTIMO PLANETA
        if (recursos.progreso.nivel_actual == 7)
        {
            pantalla = victoria;
        }
        else
        {

            // ESPERAR 3 SEGUNDOS ANTES DE MOSTRAR EL DESAFIO
            if (recursos.progreso.temp_inicio_desafio < 0)
            {
                recursos.progreso.temp_inicio_desafio = 3.0f;
            }

            if (recursos.progreso.temp_inicio_desafio > 0)
            {
                recursos.progreso.temp_inicio_desafio -= GetFrameTime();

                if (recursos.progreso.temp_inicio_desafio > 0)
                {
                    return;
                }

                recursos.progreso.temp_inicio_desafio = 0;
            }

            // INICIAR LAS RESPUESTAS DEL DESAFIO
            if (recursos.respuestas_desafio[0].activo == 0)
            {
                iniciar_respuestas_desafio(recursos, ancho, alto);
            }

            int nivel_anterior = recursos.progreso.nivel_actual;

            actualizar_desafio(recursos, pantalla);

            // COMPROBAR SI SE DESBLOQUEO EL SIGUIENTE PLANETA
            if (recursos.progreso.nivel_actual != nivel_anterior)
            {

                recursos.puntos_n[nivel_anterior] = recursos.progreso.puntuacion - recursos.progreso.puntuacion_inicio_nivel;

                PlaySound(recursos.sonidos.nivel_completado);
                configurar_nivel(recursos);
                reiniciar_puntos_nivel(recursos);
                temp_mensaje_nivel = 3.0f;
            }
            else
            {
                if (pantalla != gameover)
                {
                    d_desafio(recursos, pantalla, ancho, alto);
                }
            }
        }
    }
}

int d_boton_menu(Texture2D imagenes[2], int ancho, int y)
{
    float escala = 1.0f;
    int encima = 0;

    Rectangle area = {
        (ancho - imagenes[0].width * escala) / 2.0f,
        (float)y,
        imagenes[0].width * escala,
        imagenes[0].height * escala};

    if (CheckCollisionPointRec(GetMousePosition(), area))
    {
        encima = 1;
    }

    DrawTexturePro(
        imagenes[encima],
        {0, 0, (float)imagenes[encima].width, (float)imagenes[encima].height},
        area,
        {0, 0},
        0,
        WHITE);

    if (encima == 1)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            return 1;
        }
    }

    return 0;
}

void d_victoria(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    DrawTexturePro(
        recursos.imagenes.fondo_victoria,
        {0, 0, (float)recursos.imagenes.fondo_victoria.width, (float)recursos.imagenes.fondo_victoria.height},
        {0, 0, (float)ancho, (float)alto},
        {0, 0},
        0,
        WHITE);

    if (d_boton_menu(recursos.imagenes.boton_victoria, ancho, (int)(alto * 0.78f)) == 1)
    {
        PlaySound(recursos.sonidos.click_boton);
        recursos.progreso.vidas = 3;
        recursos.progreso.nivel_actual = -1;
        iniciar_nave(recursos, ancho, alto);
        iniciar_enemigos(recursos);
        pantalla = menu;
    }
}

void d_gameover(pantalla_juego &pantalla, int ancho, int alto, sTrecur &recursos)
{
    DrawTexturePro(
        recursos.imagenes.fondo_gameover,
        {0, 0, (float)recursos.imagenes.fondo_gameover.width, (float)recursos.imagenes.fondo_gameover.height},
        {0, 0, (float)ancho, (float)alto},
        {0, 0},
        0,
        WHITE);

    if (d_boton_menu(recursos.imagenes.boton_gameover, ancho, (int)(alto * 0.78f)) == 1)
    {
        PlaySound(recursos.sonidos.click_boton);
        recursos.progreso.vidas = 3;
        recursos.progreso.nivel_actual = -1;
        iniciar_nave(recursos, ancho, alto);
        iniciar_enemigos(recursos);
        pantalla = menu;
    }
}

void iniciar_areas_menu(sTboton &areas, int ancho, int alto)
{
    float y = alto * 0.50f;

    areas.comenzar = {ancho / 2.0f - 220, (float)(alto - 150), 200, 60};
    areas.salir = {ancho / 2.0f + 20, (float)(alto - 150), 200, 60};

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
    // Dibujar los planetas
    for (int i = 0; i < 8; i++)
    {

        // Iluminar el planeta seleccionado  aqui era 8
        if (recursos.progreso.nivel_actual == 7 - i)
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

        Texture2D img = recursos.planteas.desblo[i] ? recursos.imagenes.planetas[i]
                                                    : recursos.imagenes.planetas_gris[i];

        DrawTexturePro(img,
                       {0, 0, (float)img.width, (float)img.height},
                       {recursos.areas.planetas[i].centro.x - recursos.areas.planetas[i].radio,
                        recursos.areas.planetas[i].centro.y - recursos.areas.planetas[i].radio,
                        recursos.areas.planetas[i].radio * 2,
                        recursos.areas.planetas[i].radio * 2},
                       {0, 0}, 0, WHITE);
    }
}

void d_vidas(sTrecur &recursos, int x, int y)
{
    float escala = 0.8f;
    float paso = recursos.imagenes.vida_llena.width * escala + 6;

    for (int i = 0; i < 3; i++)
    {
        Texture2D img = (i < recursos.progreso.vidas) ? recursos.imagenes.vida_llena
                                                      : recursos.imagenes.vida_vacia;

        DrawTextureEx(img, {x + i * paso, (float)y}, 0, escala, WHITE);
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
                    PlaySound(recursos.sonidos.click_boton);
                    recursos.progreso.nivel_actual = 7 - i;

                    configurar_nivel(recursos);
                }

                break;
            }
        }
    }
}

void configurar_nivel(sTrecur &recursos)
{
    temp_mensaje_nivel = 0;

    switch (recursos.progreso.nivel_actual)
    {
    case 0: // NEPTUNO
        recursos.inter_gene = 2.0;
        recursos.dificultad_nivel = 1.0;

        break;

    case 1: // URANO
        recursos.inter_gene = 1.8;
        recursos.dificultad_nivel = 1.1;

        break;

    case 2: // SATURNO
        recursos.inter_gene = 1.6;
        recursos.dificultad_nivel = 1.2;

        break;

    case 3: // JUPITER
        recursos.inter_gene = 1.4;
        recursos.dificultad_nivel = 1.3;

        break;

    case 4: // MARTE
        recursos.inter_gene = 1.2;
        recursos.dificultad_nivel = 1.4;

        break;

    case 5: // TIERRA
        recursos.inter_gene = 1.0;
        recursos.dificultad_nivel = 1.5;

        break;

    case 6: // VENUS
        recursos.inter_gene = 0.8;
        recursos.dificultad_nivel = 1.6;

        break;

    case 7: // MERCURIO
        recursos.inter_gene = 0.6;
        recursos.dificultad_nivel = 1.7;

        break;
    }

    // PREPARAR LAS PREGUNTAS DEL NIVEL
    seleccionar_preguntas(recursos);

    recursos.progreso.preguntas_completadas = 0;
    recursos.progreso.temp_espera_pregunta = 10.0;
    recursos.progreso.preguntas_correctas = 0;
    recursos.progreso.vidas = 3;
    recursos.progreso.temp_inicio_desafio = -1.0;

    for (int i = 0; i < 3; i++)
    {
        recursos.respuestas_pregunta[i].activo = 0;
    }

    recursos.progreso.temp_nivel = 90.0;
    recursos.progreso.temp_rest = 90.0;

    for (int i = 0; i < 3; i++)
    {
        recursos.respuestas_desafio[i].activo = 0;
    }

   
}


