#include "raylib.h"
#include "mi_libreria_general.h"

#define MAX_PREGUNTAS 6
#define MAX_NIVELES 8

#include "my_string.h"

typedef struct
{
    int id_pregunta;
    char nombre_audio[50];
} sTaudio;

void cargar_preguntas(sTrecur &recursos);
void seleccionar_preguntas(sTrecur &recursos);
sTpregunta obtener_pregunta(sTrecur &recursos, int numero);
void d_pregunta(sTrecur &recursos, int ancho, int alto);
void iniciar_respuestas_pregunta(sTrecur &recursos, int ancho, int alto);
void actualizar_respuestas_pregunta(sTrecur &recursos, pantalla_juego &pantalla);
void reiniciar_pregunta(sTrecur &recursos, int ancho, int alto);

void d_desafio(sTrecur &recursos, pantalla_juego &pantalla, int ancho, int alto);
void generar_respuestas_desafio(sTrecur &recursos);
void actualizar_desafio(sTrecur &recursos, pantalla_juego &pantalla);
void iniciar_respuestas_desafio(sTrecur &recursos, int ancho, int alto);
int obtener_id_pregunta(sTrecur &recursos, int numero);
int obtener_nombre_audio(int id, char nombre_audio[]);
void cargar_audio_pregunta(sTrecur &recursos, int id);

void cargar_preguntas(sTrecur &recursos)
{
    FILE *archivo = fopen("preguntas.txt", "r");
    int total, correcta, i, j, k;
    if (archivo)
    {

        char pregunta[256];
        char respuesta[100];

        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 6; j++)
            {
                fgets(pregunta, sizeof(pregunta), archivo);
                total = conteo_car(pregunta);

                if (pregunta[total - 1] == '\n')
                {
                    pregunta[total - 1] = '\0';
                }
                copiar(pregunta, recursos.preguntas[i][j].pregunta);

                for (k = 0; k < 3; k++)
                {
                    fgets(respuesta, sizeof(respuesta), archivo);
                    total = conteo_car(respuesta);

                    if (respuesta[total - 1] == '\n')
                    {
                        respuesta[total - 1] = '\0';
                    }

                    copiar(respuesta, recursos.preguntas[i][j].respuestas[k]);
                }

                fscanf(archivo, "%d", &correcta);
                recursos.preguntas[i][j].respuesta_correcta = correcta;

                fgetc(archivo);
            }
        }
    }

    fclose(archivo);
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

// Parte la pregunta en dos renglones cortando en el espacio mas cercano a la mitad
void dividir_pregunta(const char texto[], char linea1[], char linea2[])
{
    int total = 0, i, j = 0, corte = -1, dist, mejor_dist = 100000;

    while (texto[total] != '\0')
    {
        total++;
    }

    for (i = 0; i < total; i++)
    {
        if (texto[i] == ' ')
        {
            dist = i - total / 2;

            if (dist < 0)
            {
                dist = -dist;
            }

            if (dist < mejor_dist)
            {
                mejor_dist = dist;
                corte = i;
            }
        }
    }

    if (corte == -1)
    {
        copiar(texto, linea1);
        linea2[0] = '\0';
    }
    else
    {
        for (i = 0; i < corte; i++)
        {
            linea1[i] = texto[i];
        }
        linea1[corte] = '\0';

        for (i = corte + 1; i <= total; i++)
        {
            linea2[j] = texto[i];
            j++;
        }
    }
}

void d_pregunta(sTrecur &recursos, int ancho, int alto)
{
    sTpregunta pregunta = obtener_pregunta(
        recursos,
        recursos.progreso.preguntas_completadas);

    // Si la pregunta mide mas que este ancho se divide en dos renglones
    int ancho_max_linea = (int)(ancho * 0.50f);
    int tam_fuente = 24;
    char linea1[256], linea2[256];
    int dos_lineas = 0;

    copiar(pregunta.pregunta, linea1);
    linea2[0] = '\0';

    if (MeasureText(pregunta.pregunta, tam_fuente) > ancho_max_linea)
    {
        dividir_pregunta(pregunta.pregunta, linea1, linea2);

        if (linea2[0] != '\0')
        {
            dos_lineas = 1;
            tam_fuente = 22;
        }
    }

    int ancho1 = MeasureText(linea1, tam_fuente);
    int ancho2 = MeasureText(linea2, tam_fuente);
    int ancho_texto = ancho1;

    if (ancho2 > ancho_texto)
    {
        ancho_texto = ancho2;
    }

    int separacion = 4;
    int alto_texto = tam_fuente;

    if (dos_lineas == 1)
    {
        alto_texto = tam_fuente * 2 + separacion;
    }

    int pos_y = 115;

    if (dos_lineas == 1)
    {
        pos_y = 106;
    }

    Rectangle panel = {(float)((ancho - ancho_texto) / 2 - 22), (float)pos_y - 10,
                       (float)ancho_texto + 44, (float)alto_texto + 20};

    // panel de la pregunta: fondo oscuro, brillo suave y borde celeste
    DrawRectangleRounded(panel, 0.35f, 10, Fade(BLACK, 0.75f));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 7, Fade(SKYBLUE, 0.25f));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 2, SKYBLUE);

    // cada renglon va centrado y con sombra para que se lea mejor
    DrawText(linea1, (ancho - ancho1) / 2 + 2, pos_y + 2, tam_fuente, BLACK);
    DrawText(linea1, (ancho - ancho1) / 2, pos_y, tam_fuente, WHITE);

    if (dos_lineas == 1)
    {
        DrawText(linea2, (ancho - ancho2) / 2 + 2, pos_y + tam_fuente + separacion + 2, tam_fuente, BLACK);
        DrawText(linea2, (ancho - ancho2) / 2, pos_y + tam_fuente + separacion, tam_fuente, WHITE);
    }

    // DIBUJAR LAS TRES RESPUESTAS (mismo estilo, color dorado)
    Color color_resp = {255, 190, 50, 255};
    char letras[3][2] = {"A", "B", "C"};

    for (int i = 0; i < 3; i++)
    {
        if (recursos.respuestas_pregunta[i].activo == 1 &&
            recursos.progreso.temp_espera_pregunta <= 0)
        {
            Rectangle area = recursos.respuestas_pregunta[i].area_colision;

            DrawRectangleRounded(area, 0.35f, 10, Fade(BLACK, 0.75f));
            DrawRectangleRoundedLinesEx(area, 0.35f, 10, 7, Fade(color_resp, 0.25f));
            DrawRectangleRoundedLinesEx(area, 0.35f, 10, 2, color_resp);

            // circulo con la letra de la opcion
            Vector2 centro = {area.x + 30, area.y + area.height / 2};
            DrawCircleV(centro, 17, color_resp);
            DrawText(letras[i], (int)centro.x - MeasureText(letras[i], 22) / 2,
                     (int)centro.y - 11, 22, BLACK);

            DrawText(pregunta.respuestas[i], (int)area.x + 58 + 2, (int)(area.y + (area.height - 22) / 2) + 2, 22, BLACK);
            DrawText(pregunta.respuestas[i], (int)area.x + 58, (int)(area.y + (area.height - 22) / 2), 22, WHITE);
        }
    }
}

void iniciar_respuestas_pregunta(sTrecur &recursos, int ancho, int alto)
{
    if (recursos.audio_cargado == 1)
    {
        UnloadSound(recursos.audio_pregunta);
        recursos.audio_cargado = 0;
    }

    sTpregunta pregunta = obtener_pregunta(recursos, recursos.progreso.preguntas_completadas);

    int id = obtener_id_pregunta(recursos, recursos.progreso.preguntas_completadas);

    cargar_audio_pregunta(recursos, id);

    // Aquiii se agrego un temporizador para que la respuestas salga despues de la pregunta
    recursos.progreso.temp_espera_pregunta = 3.0f;

    int ancho_rectangulo;

    // Cada respuesta entra desde la derecha en distinto momento (como el boceto)
    int desfase[3] = {40, 330, 0};

    int zona_hud = 185;
    int alto_jugable = alto - zona_hud - 40;

    // INICIALIZAR LAS TRES RESPUESTAS
    for (int i = 0; i < 3; i++)
    {
        // el rectangulo mide lo que mide su texto + circulo de la letra
        ancho_rectangulo = MeasureText(pregunta.respuestas[i], 22) + 80;

        recursos.respuestas_pregunta[i].posicion.x = ancho + desfase[i];

        recursos.respuestas_pregunta[i].posicion.y =
            zona_hud + (alto_jugable * i / 3) + 20;

        recursos.respuestas_pregunta[i].velo = 200.0f;

        recursos.respuestas_pregunta[i].area_colision =
            {
                recursos.respuestas_pregunta[i].posicion.x,
                recursos.respuestas_pregunta[i].posicion.y,
                (float)ancho_rectangulo,
                55};

        recursos.respuestas_pregunta[i].activo = 1;
    }
}

void actualizar_respuestas_pregunta(sTrecur &recursos, pantalla_juego &pantalla)
{
    int listo = 0, terminadas = 0, respuesta_salio = 0;
    float tiempo = GetFrameTime();

    if (recursos.progreso.preguntas_completadas < 3)
    {

        // siguiente parte de el temp de preguntas

        if (recursos.progreso.temp_espera_pregunta > 0)
        {
            recursos.progreso.temp_espera_pregunta -= tiempo;
        }

        if (recursos.progreso.temp_espera_pregunta <= 0)
        {
            sTpregunta pregunta = obtener_pregunta(recursos, recursos.progreso.preguntas_completadas);

            for (int i = 0; i < 3; i++)
            {
                if (recursos.respuestas_pregunta[i].activo == 1)
                {
                    recursos.respuestas_pregunta[i].posicion.x -= recursos.respuestas_pregunta[i].velo * tiempo;

                    recursos.respuestas_pregunta[i].area_colision.x = recursos.respuestas_pregunta[i].posicion.x;

                    if (recursos.respuestas_pregunta[i].area_colision.x + recursos.respuestas_pregunta[i].area_colision.width < 0)
                    {
                        recursos.respuestas_pregunta[i].activo = 0;
                        respuesta_salio = 1;
                    }

                    if (recursos.respuestas_pregunta[i].activo == 1)
                    {
                        if (CheckCollisionRecs(recursos.nave.area_colision, recursos.respuestas_pregunta[i].area_colision))
                        {

                            listo = 1;

                            if (i == pregunta.respuesta_correcta)
                            {
                                sumar_puntos(recursos, 10);
                                recursos.progreso.preguntas_correctas++;
                                PlaySound(recursos.sonidos.resp_correcta);
                            }
                            else
                            {
                                restar_puntos(recursos, 10);
                                recursos.progreso.vidas--;
                                PlaySound(recursos.sonidos.resp_incorrecta); // <-- nuevo
                                PlaySound(recursos.sonidos.pierde_vida);
                            }

                            for (int j = 0; j < 3; j++)
                            {
                                recursos.respuestas_pregunta[j].activo = 0;
                            }

                            recursos.progreso.preguntas_completadas++;
                            recursos.progreso.temp_espera_pregunta = 10.0;

                            if (recursos.progreso.vidas <= 0)
                            {
                                pantalla = gameover;
                                return;
                            }

                            break;
                        }
                    }
                }
            }

            // VERIFICAR SI LAS TRES RESPUESTAS SALIERON DE LA PANTALLA
            for (int i = 0; i < 3; i++)
            {
                if (recursos.respuestas_pregunta[i].activo == 0)
                {
                    terminadas++;
                }
            }

            if (terminadas == 3)
            {
                if (listo == 0)
                {
                    if (respuesta_salio == 1)
                    {
                        restar_puntos(recursos, 10);
                        recursos.progreso.preguntas_completadas++;
                        recursos.progreso.temp_espera_pregunta = 10.0;
                    }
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
    int tam_fuente = 24;

    int ancho_texto = MeasureText(recursos.pregu_planet.pregunta, tam_fuente);
    int pos_x = (ancho - ancho_texto) / 2;
    int pos_y = 115;

    // panel de la pregunta (igual que en las preguntas normales)
    Rectangle panel = {(float)pos_x - 22, (float)pos_y - 10, (float)ancho_texto + 44, (float)tam_fuente + 20};

    DrawRectangleRounded(panel, 0.35f, 10, Fade(BLACK, 0.75f));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 7, Fade(SKYBLUE, 0.25f));
    DrawRectangleRoundedLinesEx(panel, 0.35f, 10, 2, SKYBLUE);

    DrawText(recursos.pregu_planet.pregunta, pos_x + 2, pos_y + 2, tam_fuente, BLACK);
    DrawText(recursos.pregu_planet.pregunta, pos_x, pos_y, tam_fuente, WHITE);

    // respuestas (planetas) con el mismo estilo dorado
    Color color_resp = {255, 190, 50, 255};
    char letras[3][2] = {"A", "B", "C"};

    for (i = 0; i < 3; i++)
    {
        if (recursos.respuestas_desafio[i].activo == 1 && recursos.progreso.temp_espera_desafio <= 0)
        {
            int planeta = recursos.pregu_planet.respuestas[i];

            Rectangle area = recursos.respuestas_desafio[i].area_colision;

            DrawRectangleRounded(area, 0.35f, 10, Fade(BLACK, 0.75f));
            DrawRectangleRoundedLinesEx(area, 0.35f, 10, 7, Fade(color_resp, 0.25f));
            DrawRectangleRoundedLinesEx(area, 0.35f, 10, 2, color_resp);

            Vector2 centro = {area.x + 30, area.y + area.height / 2};
            DrawCircleV(centro, 17, color_resp);
            DrawText(letras[i], (int)centro.x - MeasureText(letras[i], 22) / 2,
                     (int)centro.y - 11, 22, BLACK);

            const char *texto = recursos.nombres_planetas[planeta];

            DrawText(texto, (int)area.x + 58 + 2, (int)(area.y + (area.height - 22) / 2) + 2, 22, BLACK);
            DrawText(texto, (int)area.x + 58, (int)(area.y + (area.height - 22) / 2), 22, WHITE);
        }
    }
}

void actualizar_desafio(sTrecur &recursos, pantalla_juego &pantalla)
{
    float tiempo = GetFrameTime();
    int i, j, sig;

    if (recursos.progreso.temp_espera_desafio > 0)
    {
        recursos.progreso.temp_espera_desafio -= tiempo;
        return;
    }

    for (i = 0; i < 3; i++)
    {
        if (recursos.respuestas_desafio[i].activo == 1)
        {
            recursos.respuestas_desafio[i].posicion.x -= recursos.respuestas_desafio[i].velo * tiempo;

            recursos.respuestas_desafio[i].area_colision.x = recursos.respuestas_desafio[i].posicion.x;

            // COMPROBAR COLISION CON LA NAVE
            if (CheckCollisionRecs(recursos.nave.area_colision, recursos.respuestas_desafio[i].area_colision))
            {
                // DESACTIVAR LAS TRES RESPUESTAS
                for (j = 0; j < 3; j++)
                {
                    recursos.respuestas_desafio[j].activo = 0;
                }

                // COMPROBAR SI EL PLANETA ES CORRECTO
                if (i == recursos.pregu_planet.respuesta_correcta)
                {
                    if (recursos.progreso.vidas > 0)
                    {
                        if (recursos.progreso.preguntas_correctas >= 2)
                        {
                            sig = recursos.progreso.nivel_actual + 1;

                            recursos.planteas.desblo[7 - sig] = true;

                            recursos.progreso.nivel_actual = sig;
                        }
                        else
                        {
                            pantalla = gameover;
                        }
                    }
                    else
                    {
                        pantalla = gameover;
                    }
                }
                else
                {
                    pantalla = gameover;
                }

                return;
            }

            if (recursos.respuestas_desafio[i].area_colision.x + recursos.respuestas_desafio[i].area_colision.width < 0)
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

    PlaySound(recursos.sonidos.desafio);

    recursos.progreso.temp_espera_desafio = 3.0f;

    int zona_hud = 185;
    int alto_jugable = alto - zona_hud - 40;

    int desfase[3] = {40, 330, 0};
    int ancho_rectangulo;

    for (i = 0; i < 3; i++)
    {
        int planeta = recursos.pregu_planet.respuestas[i];

        // el rectangulo mide lo que mide el nombre + circulo de la letra
        ancho_rectangulo = MeasureText(recursos.nombres_planetas[planeta], 22) + 80;

        recursos.respuestas_desafio[i].posicion.x = ancho + desfase[i];
        recursos.respuestas_desafio[i].posicion.y = zona_hud + (alto_jugable * i / 3) + 20;

        recursos.respuestas_desafio[i].velo = 200.0f;

        recursos.respuestas_desafio[i].area_colision =
            {
                recursos.respuestas_desafio[i].posicion.x,
                recursos.respuestas_desafio[i].posicion.y,
                (float)ancho_rectangulo,
                55};

        recursos.respuestas_desafio[i].activo = 1;
    }
}

int obtener_id_pregunta(sTrecur &recursos, int numero)
{
    int nivel = recursos.progreso.nivel_actual + 1;

    int indice = recursos.progreso.preguntas_seleccionadas[numero] + 1;

    return (nivel * 10) + indice;
}

int obtener_nombre_audio(int id, char nombre_audio[])
{
    FILE *arch;
    arch = fopen("audios.dat", "rb");

    int encontrado = 0;

    if (arch)
    {
        sTaudio audio;

        int inicio = 0;
        int fin = 47; // 48 registros: índices del 0 al 47

        while (inicio <= fin)
        {
            int medio = (inicio + fin) / 2;

            fseek(arch, medio * sizeof(sTaudio), SEEK_SET);

            fread(&audio, sizeof(sTaudio), 1, arch);

            if (audio.id_pregunta == id)
            {
                copiar(audio.nombre_audio, nombre_audio);
                encontrado = 1;
                break;
            }
            else if (audio.id_pregunta < id)
            {
                inicio = medio + 1;
            }
            else
            {
                fin = medio - 1;
            }
        }

        fclose(arch);
    }

    return encontrado;
}

void cargar_audio_pregunta(sTrecur &recursos, int id)
{
    char nombre_audio[50];
    char ruta_completa[100];

    if (obtener_nombre_audio(id, nombre_audio))
    {
        concatenar("sonido/", nombre_audio, ruta_completa);
        recursos.audio_pregunta = LoadSound(ruta_completa);

        if (IsSoundValid(recursos.audio_pregunta))
        {
            recursos.audio_cargado = 1;
            PlaySound(recursos.audio_pregunta);
        }
    }
}