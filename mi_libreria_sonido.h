// DAYRA VALDEZ MORALES: 379231
// PAOLA BERENICE HIGUERA SANTIAGO: 382774
// JUEGO PROYECTO FINAL
//mi_libreria_sonido.h

#include "raylib.h"
#include "mi_libreria_general.h"

void cargar_sonidos(sTrecur &recursos);
void actualizar_musica(sTrecur &recursos, pantalla_juego pantalla);
void liberar_sonidos(sTrecur &recursos);

void cargar_sonidos(sTrecur &recursos)
{
    recursos.sonidos.fondo_menu = LoadMusicStream("sonido/fondo_menu.mp3");
    recursos.sonidos.fondo_juego = LoadMusicStream("sonido/fondo_juego.mp3");
    recursos.sonidos.click_boton = LoadSound("sonido/click_boton.wav");
    recursos.sonidos.colision = LoadSound("sonido/colision.wav");
    recursos.sonidos.game_over = LoadSound("sonido/game_over.wav");
    recursos.sonidos.nivel_completado = LoadSound("sonido/nivel_completado.wav");
    recursos.sonidos.pierde_vida = LoadSound("sonido/pierde_vida.wav");
    recursos.sonidos.pro_enemigos = LoadSound("sonido/proyectil_enemigos.wav");
    recursos.sonidos.pro_nave = LoadSound("sonido/proyectil_nave.wav");
    recursos.sonidos.resp_correcta = LoadSound("sonido/resp_correcta.mp3");
    recursos.sonidos.resp_incorrecta = LoadSound("sonido/resp_incorrecta.mp3");
    recursos.sonidos.victoria = LoadSound("sonido/victoria.wav");

    SetMusicVolume(recursos.sonidos.fondo_menu, 0.5f);
    SetSoundVolume(recursos.sonidos.pro_enemigos, 0.4f);
    SetSoundVolume(recursos.sonidos.pro_nave, 0.4f);
    SetSoundVolume(recursos.audio_pregunta, 1.0f);
    SetSoundVolume(recursos.sonidos.colision, 0.5);
}

void actualizar_musica(sTrecur &recursos, pantalla_juego pantalla)
{
    static int anterior = -1;
    static float volumen_juego = 0.35f;

    if ((int)pantalla != anterior)
    {
        StopMusicStream(recursos.sonidos.fondo_menu);
        StopMusicStream(recursos.sonidos.fondo_juego);

        if (pantalla != juego)
        {
            if (recursos.audio_cargado)
            {
                StopSound(recursos.audio_pregunta);
            }
        }

        if (pantalla == menu)
        {
            PlayMusicStream(recursos.sonidos.fondo_menu);
        }
        else
        {
            if (pantalla == juego)
            {
                PlayMusicStream(recursos.sonidos.fondo_juego);
            }
            else
            {
                if (pantalla == victoria)
                {
                    PlaySound(recursos.sonidos.victoria);
                }
                else
                {
                    if (pantalla == gameover)
                    {
                        PlaySound(recursos.sonidos.game_over);
                    }
                }
            }
        }

        anterior = (int)pantalla;
    }

    if (pantalla == menu)
    {
        UpdateMusicStream(recursos.sonidos.fondo_menu);
    }

    if (pantalla == juego)
    {
        float objetivo = 0.35f;

        if (recursos.audio_cargado)
        {
            if (IsSoundPlaying(recursos.audio_pregunta))
            {
                objetivo = 0.08f;
            }
        }

        volumen_juego += (objetivo - volumen_juego) * 0.1f;
        SetMusicVolume(recursos.sonidos.fondo_juego, volumen_juego);
        UpdateMusicStream(recursos.sonidos.fondo_juego);
    }
}

void liberar_sonidos(sTrecur &recursos)
{
    UnloadMusicStream(recursos.sonidos.fondo_menu);
    UnloadMusicStream(recursos.sonidos.fondo_juego);

    UnloadSound(recursos.sonidos.click_boton);
    UnloadSound(recursos.sonidos.colision);
    UnloadSound(recursos.sonidos.game_over);
    UnloadSound(recursos.sonidos.nivel_completado);
    UnloadSound(recursos.sonidos.pierde_vida);
    UnloadSound(recursos.sonidos.pro_enemigos);
    UnloadSound(recursos.sonidos.pro_nave);
    UnloadSound(recursos.sonidos.resp_correcta);
    UnloadSound(recursos.sonidos.resp_incorrecta);
    UnloadSound(recursos.sonidos.victoria);
    UnloadSound(recursos.sonidos.desafio);

    if (recursos.audio_cargado)
    {
        UnloadSound(recursos.audio_pregunta);
        recursos.audio_cargado = 0;
    }
}