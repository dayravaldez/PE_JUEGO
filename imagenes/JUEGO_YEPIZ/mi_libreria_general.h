// PROPIETARIO : VALDEZ MORALES DAYRA
// mi_libreria_juego.h
// FECHA. 16 DE NOVIEMBRE 2026
// ULTIMA MODF: 16 DE NOVIEMBRE 2026

#ifndef JUEGO_H
#define JUEGO_H

#define MAX_ENEMIGOS 20

typedef enum
{
    menu,
    juego,
    desafio,
    victoria,
    gameover

} pantalla_juego;

typedef enum
{
    ene_basico,
    ene_rapido,
    ene_roca,
    ene_resis,
    ene_perseguidor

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
    Texture2D cielo;
    Texture2D juego;
    Texture2D ene_basico;
    Texture2D ene_perseguidor;
    Texture2D ene_rapido;
    Texture2D ene_roca;
    Texture2D ene_resis;
    Texture2D nave;

} sTimagen;

typedef struct
{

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

} sTnave;

typedef struct
{
    int nivel_actual;
    int vidas;
    int puntuacion;
    float temp_nivel;
    float temp_rest;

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

} sTboton;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    bool activo;
    tipo_enemigo tipo;
    int resistencia;

} sTenemigo;

typedef struct
{
    Vector2 posicion;
    float velo;
    Rectangle area_colision;
    bool activo;
} sTproyectil;

typedef struct
{
    char pregunta[256];
    char respuestas[3][100];
    int respuesta_correcta;
} sTpregunta;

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
} sTrecur;

#endif