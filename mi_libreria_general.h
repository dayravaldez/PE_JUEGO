// DAYRA VALDEZ MORALES: 379231
// PAOLA BERENICE HIGUERA SANTIAGO: 382774
// JUEGO PROYECTO FINAL
//mi_libreria_general.h

#ifndef MI_LIBRERIA_GENERAL_H
#define MI_LIBRERIA_GENERAL_H
#define MAX_ENEMIGOS 20

typedef enum
{
    menu,
    juego,
    victoria,
    gameover

} pantalla_juego;

typedef enum
{
    ene_basico,
    ene_rapido,
    ene_roca,
    ene_resis,
    ene_franco

} tipo_enemigo;

typedef struct
{
    float despla;
    float velo;
    Texture2D fondo;
    float velo_base;
} sTescenario;

typedef struct
{
    Texture2D sol;
    Texture2D planetas[8];
    Texture2D planetas_gris[8];
    Texture2D cielo;
    Texture2D juego;
    Texture2D ene_basico;
    Texture2D ene_franco;
    Texture2D ene_rapido;
    Texture2D ene_roca;
    Texture2D ene_resis;
    Texture2D nave;
    Texture2D boton_comenzar[2];
    Texture2D boton_salir[2];
    Texture2D fondo_victoria;
    Texture2D fondo_gameover;
    Texture2D boton_victoria[2];
    Texture2D boton_gameover[2];
    Texture2D vida_llena;
    Texture2D vida_vacia;

} sTimagen;

typedef struct
{
    Sound desafio;
    Music fondo_menu;
    Music fondo_juego;
    Sound click_boton;
    Sound colision;
    Sound game_over;
    Sound nivel_completado;
    Sound pierde_vida;
    Sound pro_enemigos;
    Sound pro_nave;
    Sound resp_correcta;
    Sound resp_incorrecta;
    Sound victoria;

} sTsonido;

typedef struct
{
    bool desblo[8];

} sTplanet;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    bool activo;

} sTproyectil;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    sTproyectil pro_nave[5];
    float temp_pro;
    float iter_pro;

} sTnave;

typedef struct
{
    int nivel_actual;
    int vidas;
    int puntuacion;
    int puntuacion_inicio_nivel;
    float temp_nivel;
    float temp_rest;
    int preguntas_completadas;
    int preguntas_seleccionadas[3];
    float temp_espera_pregunta;
    float temp_gameover;
    int preguntas_correctas;
    float temp_espera_desafio;
    float temp_inicio_desafio;

} sTprogreso;

typedef struct
{
    Vector2 centro;
    float radio;

} sTcirculo;

typedef struct
{
    sTcirculo sol;
    sTcirculo planetas[8];
    Rectangle comenzar;
    Rectangle salir;

} sTboton;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    bool activo;
    tipo_enemigo tipo;
    int resistencia;
    float temp_pro;
    float iter_pro;
    sTproyectil pro_ene[10];

} sTenemigo;

typedef struct
{
    char pregunta[256];
    char respuestas[3][100];
    int respuesta_correcta;
} sTpregunta;

typedef struct
{
    char pregunta[256];
    int respuestas[3];
    int respuesta_correcta;

} sTpregu_planeta;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    int activo;

} sTrespuesta_planeta;

typedef struct
{
    sTimagen imagenes;
    sTsonido sonidos;
    sTplanet planteas;
    sTboton areas;
    sTprogreso progreso;
    sTnave nave;
    sTescenario escenario;
    sTenemigo enemigos[MAX_ENEMIGOS];

    float temp_gene;
    float inter_gene;
    char nombres_planetas[8][20];

    sTpregunta preguntas[8][6];
    sTrespuesta_planeta respuestas_pregunta[3];

    sTpregu_planeta pregu_planet;
    sTrespuesta_planeta respuestas_desafio[3];
    float dificultad_nivel;
    Sound audio_pregunta;
    int audio_cargado;
    bool salir_juego;

    int puntos_n[8];

} sTrecur;

void actualizar_puntuacion(sTrecur &recursos);
void sumar_puntos(sTrecur &recursos, int puntos);
void restar_puntos(sTrecur &recursos, int puntos);
void reiniciar_puntos_nivel(sTrecur &recursos);

void actualizar_puntuacion(sTrecur &recursos)
{
    int total = 0;

    for (int k = 0; k < 8; k++)
    {
        total += recursos.puntos_n[k];
    }

    recursos.progreso.puntuacion = total;
}

void sumar_puntos(sTrecur &recursos, int puntos)
{
    int n = recursos.progreso.nivel_actual;

    if (n >= 0)
    {
        if (n < 8)
        {
            recursos.puntos_n[n] += puntos;
            actualizar_puntuacion(recursos);
        }
    }
}

void restar_puntos(sTrecur &recursos, int puntos)
{
    int n = recursos.progreso.nivel_actual;

    if (n >= 0)
    {
        if (n < 8)
        {
            recursos.puntos_n[n] -= puntos;

            if (recursos.puntos_n[n] < 0)
            {
                recursos.puntos_n[n] = 0;
            }

            actualizar_puntuacion(recursos);
        }
    }
}

void reiniciar_puntos_nivel(sTrecur &recursos)
{
    int n = recursos.progreso.nivel_actual;

    if (n >= 0)
    {
        if (n < 8)
        {
            recursos.puntos_n[n] = 0;
            actualizar_puntuacion(recursos);
        }
    }
}

#endif