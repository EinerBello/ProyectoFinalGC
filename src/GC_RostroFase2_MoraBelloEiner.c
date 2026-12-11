#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Rotacion
static double rot_x = 0.0;
static double rot_y = 0.0;

//Variable pa' la traslación
static float tras_x = 0.0f;
static float tras_y = 0.0f;
static float tras_z = 0.0f;

//Iluminacion
const GLfloat light_ambient[] = {0.20f, 0.20f, 0.20f, 1.0f};
const GLfloat light_diffuse[] = {1.00f, 1.00f, 1.00f, 1.0f};
const GLfloat light_specular[] = {1.00f, 1.00f, 1.00f, 1.0f};
const GLfloat light_position[] = {0.4f, 0.6f, 1.0f, 0.0f};

//Material piel calabaza
const GLfloat piel_ambient[] = {0.35f, 0.15f, 0.02f, 1.0f};
const GLfloat piel_diffuse[] = {0.94f, 0.54f, 0.12f, 1.0f};
const GLfloat piel_specular[] = {0.30f, 0.20f, 0.10f, 1.0f};
const GLfloat piel_shininess = 25.0f;

//cejas calabaza
const GLfloat ceja_ambient[] = {0.20f, 0.08f, 0.01f, 1.0f};
const GLfloat ceja_diffuse[] = {0.25f, 0.10f, 0.02f, 1.0f};
const GLfloat ceja_specular[] = {0.05f, 0.05f, 0.05f, 1.0f};
const GLfloat ceja_shininess[] = {5.0f};

//Material tallo
const GLfloat tallo_ambient[] = {0.10f, 0.18f, 0.05f, 1.0f};
const GLfloat tallo_diffuse[] = {0.25f, 0.42f, 0.15f, 1.0f};
const GLfloat tallo_specular[] = {0.05f, 0.05f, 0.05f, 1.0f};
const GLfloat tallo_shininess = 5.0f;

//material nariz
const GLfloat nariz_ambient[] = {0.05f, 0.02f, 0.01f, 1.0f};
const GLfloat nariz_diffuse[] = {0.12f, 0.06f, 0.02f, 1.0f};
const GLfloat nariz_specular[] = {0.00f, 0.00f, 0.00f, 1.0f};
const GLfloat nariz_shininess = 1.0f;

//brillo ojos y boca
const GLfloat brillo_ambient[] = {1.00f, 0.80f, 0.20f, 1.0f};
const GLfloat brillo_diffuse[] = {1.00f, 0.85f, 0.30f, 1.0f};
const GLfloat brillo_specular[] = {0.00f, 0.00f, 0.00f, 1.0f};
const GLfloat brillo_emission[] = {0.90f, 0.65f, 0.10f, 1.0f};
const GLfloat sin_emission[] = {0.00f, 0.00f, 0.00f, 1.0f};


// Zoom
static float zoom = 1.0f;

//Modo de dibujo solido o alambrico
static int modo_alambrico = 0;

//textura
#define TEX_WIDTH 128
#define TEX_HEIGHT 128
static GLuint textura_id;

//Luces escenari
const GLfloat luz_luna_ambient[] = {0.18f, 0.22f, 0.32f, 1.0f};
const GLfloat luz_luna_diffuse[]  = {0.55f, 0.65f, 0.85f, 1.0f};
const GLfloat luz_luna_specular[] = {0.40f, 0.45f, 0.60f, 1.0f};
const GLfloat luz_luna_pos[]      = {8.0f, 15.0f, 10.0f, 1.0f};

//Gl_light 1:reflectando
const GLfloat luz_villano_ambient[]  = {0.15f, 0.08f, 0.02f, 1.0f};
const GLfloat luz_villano_diffuse[]  = {1.00f, 0.65f, 0.25f, 1.0f};
const GLfloat luz_villano_specular[] = {0.80f, 0.50f, 0.20f, 1.0f};
const GLfloat luz_villano_pos[]      = {0.0f, 5.5f, -12.5f, 1.0f};
const GLfloat luz_villano_dir[]      = {0.0f, -0.6f, -1.0f};  

//Materiales de los objetos alrededor
//reflexion de la nieve
const GLfloat nieve_ambient[]   = {0.45f, 0.50f, 0.60f, 1.0f};
const GLfloat nieve_diffuse[]   = {0.88f, 0.92f, 0.98f, 1.0f};
const GLfloat nieve_specular[]  = {0.60f, 0.65f, 0.75f, 1.0f};

//Verde oscuro para los pinos
const GLfloat pino_ambient[]    = {0.05f, 0.18f, 0.07f, 1.0f};
const GLfloat pino_diffuse[]    = {0.10f, 0.42f, 0.16f, 1.0f};

//Troncos
const GLfloat madera_ambient[]  = {0.22f, 0.12f, 0.05f, 1.0f};
const GLfloat madera_diffuse[]  = {0.48f, 0.26f, 0.10f, 1.0f};

//Trineo
const GLfloat trineo_rojo_amb[] = {0.35f, 0.04f, 0.04f, 1.0f};
const GLfloat trineo_rojo_dif[] = {0.85f, 0.10f, 0.10f, 1.0f};

//texturas nuevas
static GLuint tex_nieve_id;
static GLuint tex_caramelo_id;
static GLuint tex_madera_id;

//Monticulos de nieve (se puede cubrir)
#define MONTICULOS_TOTAL 6
const float pos_monticulos[MONTICULOS_TOTAL][2] = {
    {-4.5f,  6.5f},
    { 4.5f,  5.5f},
    {-2.0f,  1.5f},
    { 3.5f, -1.0f},
    {-5.0f, -4.0f},
    { 2.0f, -5.5f}
};

const GLfloat duende_verde_amb[] = {0.05f, 0.25f, 0.08f, 1.0f};
const GLfloat duende_verde_dif[] = {0.12f, 0.65f, 0.20f, 1.0f};

const GLfloat duende_rojo_amb[] = {0.30f, 0.05f, 0.05f, 1.0f};
const GLfloat duende_rojo_dif[] = {0.85f, 0.15f, 0.15f, 1.0f};

const GLfloat duende_piel_amb[] = {0.35f, 0.24f, 0.18f, 1.0f};
const GLfloat duende_piel_dif[] = {0.92f, 0.72f, 0.56f, 1.0f};

//la posicio rotacion y animacion 
float duende_x = 0.0f;
float duende_z = 8.5f;
float duende_rot_y = 180.0f;
int duende_agachado = 0;
float paso_animado = 0.0f;
int camara_panoramica = 0;


// Regalos y bolas de nieve, 0= regalo, 1 = bola de nieve
typedef struct {
    int id;
    int tipo;
    float x, y, z;
    float r, g, b;
    int activo;
} objetoJuego;

#define MAX_OBJETOS 9
objetoJuego objetos[MAX_OBJETOS];

// progreso jugador
int regalos_en_mano = 0;
int regalos_entregados = 0;
int bolas_nieve = 0;
float rot_objetos = 0.0f;

//IA de pumpkinHead
float angulo_villano = -45.0f; //empieza desde la izquierda 
int sentido_villano = 1;  //1 = gira a derecha, -1 =  gira a la izq
float villano_aturdido = 0.0f;
int expresion_actual = 0; //0 serio o feliz,  2 = enojado
float tiempo_restante = 90.0f; 
int juego_terminado = 0; // 0 = jugando , 1 = finalizado
int gano_juego = 0; // 1 =  victoria,  0 = derrota

int menu_principal = 1;
int juego_pausado = 0;
int entrada_cinematica = 1;
float tiempo_entrada = 0.0f;
int salida_cinematica = 0;
float tiempo_salida = 0.0f;
char subtitulo_act[140] = "Nochebuena en el Polo Norte todo parecia tranquilo.";

typedef struct {
    float tiempo;
    float cam_x, cam_y, cam_z;
    float look_x, look_y, look_z;
    float duende_px, duende_pz;
    int duende_agach;
} KeyframeCinematica;

#define TOTAL_KEYFRAMES 6
const KeyframeCinematica keyframes_intro[TOTAL_KEYFRAMES] = {
    { 0.0f, -10.0f, 8.5f, 16.0f,  0.0f, 1.5f, -4.0f,  0.0f, 11.5f, 0},
    { 20.0f, 8.0f, 6.0f, 12.0f,  0.0f, 2.2f, -14.5f,  0.0f, 11.5f, 0},
    { 40.0f, 0.0f, 3.2f, -8.5f,  0.0f, 2.2f, -15.5f,  0.0f, 10.5f, 0},
    { 60.0f, -4.5f, 4.5f, 4.0f,  0.0f, 1.2f, -6.0f, -2.0f, 5.5f, 0},
    { 80.0f, -2.0f, 2.2f, 6.5f, -2.0f, 0.8f, 1.5f, -2.0f, 3.1f, 1},
    { 95.0f, 0.0f, 3.0f, 14.3f,  0.0f, 1.0f, 4.5f, 0.0f, 8.5f, 0}
};

#define TOTAL_KEYFRAMES_OUTRO 3
const KeyframeCinematica keyframes_outro[TOTAL_KEYFRAMES_OUTRO] = {
    { 0.0f, 3.5f, 2.8f, 14.5f,  0.0f, 0.8f, 10.5f,  0.0f, 9.0f, 0},
    { 7.5f, -4.0f, 3.5f, 12.0f,  0.0f, 2.0f, -14.0f,  0.0f, 9.0f, 0},
    { 15.0f, 0.0f, 5.5f, 16.5f,  0.0f, 1.2f,  2.0f,  0.0f, 9.0f, 0}
};
float cam_cin_x = -10.0f, cam_cin_y = 8.5f, cam_cin_z = 16.0f;
float look_cin_x = 0.0f, look_cin_y = 1.5f, look_cin_z = -4.0f;

#define Total_Puntos 83
//Estructuras

typedef struct {
    int id;
    char nombre[40];
    float xBase, yBase;
    float x, y, z;
    float h, v;
} PuntoFacial;

typedef struct {
    int a, b;
} Arista;

typedef struct {
    int a, b, c;
} Triangulo;

static const Triangulo triangulos_cejas[] = {
    //ceja izquierda
    {8, 9, 61},
    {9, 10, 61},

    //ceja derecha
    {12, 13, 62},
    {13, 14, 62}
};

static const Triangulo triangulos_labio_superior[] = {
    //lado izq
    {43, 46, 66},
    {46, 68, 66},
    {66, 68, 44},

    //lado der
    {44, 68, 67},
    {68, 47, 67},
    {67, 47, 45}
};

static const Triangulo triangulos_labio_inferior[] = {
    //lado izq
    {46, 48, 68},
    {48, 50, 68},

    //lado der
    {68, 50, 49},
    {68, 49, 47}
};

static const Triangulo triangulos_ojos[] = {
    //ojo izq
    {17, 18, 19},
    {17, 19, 22},
    {17, 22, 21},
    {17, 21, 20},

    //ojo derecho
    {23, 24, 25},
    {23, 25, 28},
    {23, 28, 27},
    {23, 27, 26}
};

static const Triangulo triangulos_piel[] = {
    //parte superior
    {1, 2, 63},
    {2, 0, 63},
    {0, 63, 64},
    {0, 64, 65},
    {3, 4, 65},
    {0, 65, 3},

    //parte inferior frente
    {1, 5, 63},
    {5, 63, 7},
    {63, 64, 7},
    {64, 65, 7},
    {65, 6, 7},
    {4, 6, 65},

    //sien y zona superior izq
    {5, 15, 8},
    {5, 8, 9},
    {5, 9, 7},
    {7, 9, 10},

    //entrecejo
    {7, 10, 11},
    {7, 11, 12},

    //Sien y zona superior der
    {7, 12, 13},
    {7, 13, 6},
    {6, 13, 14},
    {6, 14, 16},

    //bajo ceja izq
    {8, 17, 15},
    {8, 17, 18},
    {8, 18, 61},
    {61, 18, 19},
    {61, 19, 10},

    //bajo ceja der
    {12, 23, 62},
    {62, 23, 24},
    {62, 24, 14},
    {14, 24, 25},

    //centro cejas y ojos
    {10, 11, 19},
    {11, 12, 23},

    //puente nariz
    {11, 19, 35},
    {11, 23, 35},

    //Bajo ojo izq y mejilla
    {17, 20, 41},
    {20, 21, 41},
    {21, 36, 41},
    {21, 22, 36},
    {19, 22, 36},
    {19, 35, 36},
    {17, 41, 59},

    //bajo ojo der y mejilla
    {23, 26, 37},
    {26, 27, 37},
    {27, 37, 42},
    {27, 28, 42},
    {25, 28, 42},
    {23, 35, 37},
    {25, 42, 60},

    //nariz
    {35, 36, 39},
    {35, 37, 39},
    {36, 38, 39},
    {37, 39, 40},

    //Lateral izq y oreja
    {15, 17, 59},
    {15, 29, 59},
    {29, 31, 59},
    {31, 52, 59},
    {52, 33, 59},

    //lateral derecha y oreja
    {16, 25, 60},
    {16, 30, 60},
    {30, 32, 60},
    {32, 34, 60},
    {34, 53, 60},

    //mejilla izq baja
    {59, 41, 33},
    {33, 41, 54},
    {41, 43, 54},
    {43, 46, 54},
    {54, 46, 56},

    //Mejilla der baja
    {60, 42, 53},
    {53, 42, 55},
    {42, 45, 55},
    {45, 47, 55},
    {55, 47, 58},

    //entre nariz y boca izq
    {36, 41, 43},
    {36, 38, 43},

    //centro arriba boca
    {38, 39, 44},
    {39, 40, 44},

    //entre nariz y boca der
    {37, 40, 45},
    {37, 42, 45},

    //abajo y alrededor labio izq
    {46, 48, 56},
    {48, 51, 56},
    {48, 50, 51},

    //abajo y alrededor labio der
    {47, 49, 58},
    {49, 51, 58},
    {49, 50, 51},

    //huecos lado derecho
    {16, 14, 25},

    //huecos mandibula
    {33, 52, 54},
    {34, 53, 55},

    //arriba labio izq
    {38, 43, 66},
    {38, 66, 44},

    //arriba labio der
    {40, 44, 67},
    {40, 67, 45},

    //menton
    {51, 56, 57},
    {51, 57, 58},
};

static const Triangulo triangulos_tallo[] = {
    {69, 70, 71},
    {70, 72, 71}
};

static const Triangulo triangulos_boca[] = {
    {73, 74, 80},
    {74, 75, 80},
    {75, 80, 81},
    {75, 76, 81},
    {76, 77, 81},
    {77, 81, 82},
    {77, 78, 82},
    {78, 79, 82}
};

//nariz forma de triangulo
static const Triangulo triangulos_nariz[] = {
    {35, 38, 39},
    {35, 39, 40}
};

PuntoFacial rostro[Total_Puntos];

//Interpolacion entre expresiones
static float origen_x[Total_Puntos], origen_y[Total_Puntos];
static float destino_x[Total_Puntos], destino_y[Total_Puntos];
static float t_expr = 1.0f;  //transicion 0


// Aristas

static const Arista aristas[] = {

    //Frente
    {1,2},{2,0},{0,3},{3,4},{1,5},{4,6},
    {63,64},{64,65},
    {1,63},{2,63},{0,63},{0,64},{0,65},{3,65},{4,65},
    {5,63},{6,65},
    {63,7},{64,7},{65,7},
    {5,7},{7,6},

    // Ceja izquierda
    {5,15},{15,8},{5,8},{5,9},
    {8,9},{9,10},{7,9},{7,10},
    {8,61},{9,61},{10,61},
    {8,17},{8,18},{61,18},{61,19},
    {10,19},{10,11},

    // Ceja derecha
    {6,16},{16,14},{6,13},{6,14},
    {12,13},{13,14},{7,12},{7,13},
    {12,62},{13,62},{14,62},
    {12,23},{62,23},{62,24},
    {14,24},{14,25},{12,11},

    // Centro cejas
    {7,11},

    // Ojo izquierdo
    {17,18},{18,19},
    {19,22},{22,21},{21,20},{20,17},

    // Ojo derecho
    {23,24},{24,25},
    {25,28},{28,27},{27,26},{26,23},

    // centro entre ojos
    {11,19},{11,23},{11,35},
    {19,35},{23,35},

    //Debajo del ojo, mejilla izquierda
    {17,59},{59,41},{17,41},{20,41},
    {21,41},{21,36},{22,36},{19,36},{41,36},

    //Debajo del ojo, mejilla derecha
    {25,60},{60,42},{25,42},{28,42},
    {27,42},{27,37},{26,37},{23,37},{42,37},

    // Oreja izquierda
    {15,29},{29,31},{31,52},{52,33},
    {33,59},{59,29},{31,59},{52,59},
    {15,59},{33,41},

    // Oreja derecha
    {16,30},{30,32},{32,34},{34,53},
    {53,60},{60,30},{32,60},{34,60},
    {16,60},{53,42},

    // Nariz
    {35,36},{35,39},{35,37},
    {36,38},{36,39},{38,39},{39,40},
    {37,39},{37,40},

    // Mejilla izquierda y parte de la nariz izq
    {36,43},{38,43},{38,44},{39,44},
    {41,43},{41,54},{43,54},

    // Mejilla derecha y parte de la nariz der
    {37,45},{40,45},{40,44},
    {42,45},{42,55},{45,55},

    //Mandibula contorno
    {33,54},{52,54},
    {54,56},{56,57},
    {57,58},{58,55},
    {55,53},{34,55},

    // Mandibula y menton
    {51,56},
    {51,58},
    {51,57},

    //Tallo
    {69,70},{69,71},{70,71},{70,72},{71,72},

    //boca borde superior
    {73,74},{74,75},{75,76},{76,77},{77,78},{78,79},

    //boca contorno abajo
    {73,80},{80,81},{81,82},{82,79},

    //boca triangulacion interna
    {74,80},{75,80},{75,81},{76,81},{77,81},{77,82},{78,82},

    //triangulacion boca y menton
    {80,56},{80,51},{81,51},{82,51},{82,58},

    //boca mandibula
    {80,54},{82,55},
    {73,54},{79,55}
};

#define Total_Aristas (sizeof(aristas) / sizeof(aristas[0]))

//prototipos
void crear_punto(int id, const char *nombre, float x, float y);
void init_rostro(void);
void asignar_z(void);
void restaurar_base(void);
void rostro_feliz(void);
void rostro_enojado(void);
void rostro_triste(void);
void cargar_textura(void);
void calcular_normal(PuntoFacial p1, PuntoFacial p2, PuntoFacial p3, float *n);
int es_punto_principal(int id);
int es_punto_oculto(int id);
void dibuja_piel(void);
void dibuja_ojos(void);
void dibuja_rostro(void);
void dibuja_cejas(void);
void dibuja_labios(void);
void dibuja_tallo(void);
void dibuja_nariz(void);
void dibuja_boca(void);
void ir_expresion(void (*expresion)(void));
void actualizar_expresion(int valor);
void imprimir_nodos(void);
void display(void);
void reshape(int w, int h);
void keyboard(unsigned char key, int x, int y);
void keyboardUp(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);
void init(void);

//agregadas 03/12
void cargar_texturas_entorno(void);
void dibuja_suelo_nieve(void);
void dibuja_monticulo(float x, float z, float radio);
void dibuja_pino(float x, float z, float escala);
void dibuja_baston(float x, float z, float rot);
void dibuja_trineo(float x, float z);
void dibuja_escenario(void);
void dibuja_pumpkinhead(void);
void dibuja_duende(void);
void configurar_objeto(int indice, int id, int tipo, float x, float z, float r, float g, float b);
float rango_aleatorio(float min, float max);
void inicializar_objetos(void);
void dibuja_objetos(void);
void verificar_colisiones_objetos(void);
int duende_cubierto(void);
void dibuja_cono_luz(void);
void actualizar_juego(int valor);

void dibuja_texto(float x, float y, const char *texto, void *fuente);
void dibuja_hud(void);
void iniciar_juego_cinematica(void);


//vertices con sus coordenadas base
//xBase e yBase representan el rostro neutral

void crear_punto(int id, const char *nombre, float x, float y)
{
    rostro[id].id = id;
    strcpy(rostro[id].nombre, nombre);

    rostro[id].xBase = x; rostro[id].yBase = y;
    rostro[id].x = x; rostro[id].y = y;
    rostro[id].z = 0.0f;

    rostro[id].h = (x + 0.7f) / 1.4f;
    rostro[id].v = (y + 0.7f) / 1.6f;
}


// Rostro serio

void init_rostro(void)
{
    //Frente
    crear_punto(0,  "Frente_Centro",   0.00f,  0.73f);
    crear_punto(1,  "Frente_Izq_1",  -0.51f,  0.56f);
    crear_punto(2,  "Frente_Izq_2",  -0.27f,  0.66f);
    crear_punto(3,  "Frente_Der_2",   0.20f,  0.66f);
    crear_punto(4,  "Frente_Der_1",  0.47f,  0.56f);
    crear_punto(5,  "Sien_Izq_Sup",  -0.54f,  0.40f);
    crear_punto(6,  "Sien_Der_Sup",  0.50f,  0.40f);
    crear_punto(7,  "Frente_Centro_Inf",  0.00f,  0.42f);

    // Ceja izquierda
    crear_punto(8,  "Ceja_Izq_Ext",  -0.49f,  0.29f);
    crear_punto(9,  "Ceja_Izq_Medio",   -0.38f,  0.34f);
    crear_punto(10, "Ceja_Izq_Int",   -0.19f,  0.32f);

    // Entreceja
    crear_punto(11, "Entrecejo",  0.00f,  0.275f);

    // Ceja derecha
    crear_punto(12, "Ceja_Der_Int",  0.18f,  0.31f);
    crear_punto(13, "Ceja_Der_Medio",  0.38f,  0.33f);
    crear_punto(14, "Ceja_Der_Ext",   0.48f,  0.29f);

    //Sienes
    crear_punto(15, "Sien_Izq",   -0.56f,  0.22f);
    crear_punto(16, "Sien_Der",  0.51f,  0.21f);

    // Ojo izquierdo
    crear_punto(17, "Ojo_Izq_Ext",    -0.47f,  0.20f);
    crear_punto(18, "Ojo_Izq_Sup",   -0.32f,  0.16f);
    crear_punto(19, "Ojo_Izq_Int",  -0.17f,  0.12f);
    crear_punto(20, "Ojo_Izq_InfExt",  -0.40f,  0.115f);
    crear_punto(21, "Ojo_Izq_InfCentro", -0.33f,  0.03f);
    crear_punto(22, "Ojo_Izq_InfInt",   -0.25f,  0.075f);

    // Ojo derecho
    crear_punto(23, "Ojo_Der_Int",    0.12f,  0.12f);
    crear_punto(24, "Ojo_Der_Sup",    0.27f,  0.16f);
    crear_punto(25, "Ojo_Der_Ext",       0.42f,  0.20f);
    crear_punto(26, "Ojo_Der_InfInt",    0.195f,  0.075f);
    crear_punto(27, "Ojo_Der_InfCentro",  0.27f,  0.03f);
    crear_punto(28, "Ojo_Der_InfExt",   0.345f,  0.115f);

    // Orejas
    crear_punto(29, "Oreja_Izq_Sup",   -0.65f,  0.17f);
    crear_punto(30, "Oreja_Der_Sup",     0.60f,  0.18f);
    crear_punto(31, "Oreja_Izq_Medio",  -0.66f,  0.03f);
    crear_punto(32, "Oreja_Der_Medio",  0.61f,  0.03f);
    crear_punto(33, "Oreja_Izq_Inf",  -0.58f, -0.19f);
    crear_punto(34, "Oreja_Der_Inf",   0.59f, -0.12f);

    // Nariz
    crear_punto(35, "Nariz_Puente",    0.00f,  0.06f);
    crear_punto(36, "Nariz_Izq_Sup",   -0.19f, -0.10f);
    crear_punto(37, "Nariz_Der_Sup",  0.15f, -0.10f);
    crear_punto(38, "Nariz_Izq",   -0.14f, -0.17f);
    crear_punto(39, "Nariz_Centro",   0.00f, -0.17f);
    crear_punto(40, "Nariz_Der",   0.11f, -0.17f);

    // Mejillas
    crear_punto(41, "Mejilla_Izq",   -0.49f, -0.10f);
    crear_punto(42, "Mejilla_Der",   0.43f, -0.10f);

    // Boca (labios del rostro original)
    crear_punto(43, "Boca_Sup_Izq",    -0.18f, -0.30f);
    crear_punto(44, "Boca_Sup_Centro",  0.00f, -0.325f);
    crear_punto(45, "Boca_Sup_Der",   0.17f, -0.30f);
    crear_punto(46, "Comisura_Izq",   -0.24f, -0.34f);
    crear_punto(47, "Comisura_Der",  0.19f, -0.34f);
    crear_punto(48, "Labio_Inf_Izq",   -0.12f, -0.365f);
    crear_punto(49, "Labio_Inf_Der",   0.10f, -0.365f);
    crear_punto(50, "Labio_Inf_Centro",   0.00f, -0.390f);

    // Menton y mandibula
    crear_punto(51, "Menton_Superior",  0.00f, -0.58f);
    crear_punto(52, "Oreja_Izq_Baja",  -0.67f, -0.12f);
    crear_punto(53, "Oreja_Der_Baja",  0.51f, -0.21f);
    crear_punto(54, "Mandibula_Izq",    -0.47f, -0.42f);
    crear_punto(55, "Mandibula_Der",     0.39f, -0.41f);
    crear_punto(56, "Mandibula_Izq_Inf",  -0.28f, -0.61f);
    crear_punto(57, "Menton_Inferior",   0.00f, -0.66f);
    crear_punto(58, "Mandibula_Der_Inf",  0.24f, -0.61f);

    // La union de oreja y cara
    crear_punto(59, "Union_Oreja_Cara_Izq", -0.59f, 0.075f);
    crear_punto(60, "Union_Oreja_Cara_Der",  0.53f, 0.075f);

    // Ceja soporte
    crear_punto(61, "Ceja_Izq_Soporte",  -0.30f, 0.280f);
    crear_punto(62, "Ceja_Der_Soporte",    0.30f, 0.280f);

    // Puntos de la frente horizontales
    crear_punto(63, "Frente_Medio_Izq",    -0.25f, 0.520f);
    crear_punto(64, "Frente_Medio_Centro",  0.00f, 0.520f);
    crear_punto(65, "Frente_Medio_Der",   0.24f, 0.520f);

    // Puntos nuevos para dar mejor forma al labio superior
    crear_punto(66, "Boca_ArcoSup_Izq",  -0.09f, -0.315f);
    crear_punto(67, "Boca_ArcoSup_Der",  0.09f, -0.315f);
    crear_punto(68, "Boca_centro", 0.00f, -0.345f);

    // El tallo
    crear_punto(69, "Tallo_base_izq", -0.08f, 0.71f);
    crear_punto(70, "Tallo_base_der", 0.08f, 0.70f);
    crear_punto(71, "Tallo_punta_izq", -0.05f, 0.88f);
    crear_punto(72, "Tallo_punta_der", 0.07f, 0.90f);

    //Boca calabaza
    crear_punto(73, "Boca_arriba_0", -0.36f, -0.25f);
    crear_punto(74, "Boca_arriba_1", -0.24f, -0.37f);
    crear_punto(75, "Boca_arriba_2", -0.12f, -0.27f);
    crear_punto(76, "Boca_arriba_3", 0.00f, -0.38f);
    crear_punto(77, "Boca_arriba_4", 0.12f, -0.27f);
    crear_punto(78, "Boca_arriba_5", 0.24f, -0.37f);
    crear_punto(79, "Boca_arriba_6", 0.36f, -0.25f);

    //borde abajo
    crear_punto(80, "Boca_abajo_izq", -0.26f, -0.45f);
    crear_punto(81, "Boca_abajo_centro", 0.00f, -0.50f);
    crear_punto(82, "Boca_abajo_der", 0.26f, -0.45f);
}


//profundidad Z
void asignar_z(void)
{
    //frente
    rostro[0].z = -0.05f;
    rostro[1].z = -0.15f; rostro[4].z = -0.15f;
    rostro[2].z = -0.08f; rostro[3].z = -0.08f;
    rostro[63].z = -0.05f; rostro[64].z = 0.00f; rostro[65].z = -0.05f;
    rostro[7].z = 0.05f;

    //sienes
    rostro[5].z = -0.20f; rostro[6].z = -0.20f;
    rostro[15].z = -0.20f; rostro[16].z = -0.20f;

    //cejas
    rostro[8].z = -0.08f; rostro[14].z = -0.08f;
    rostro[9].z = 0.03f; rostro[13].z = 0.03f;
    rostro[10].z = 0.06f; rostro[12].z = 0.06f;
    rostro[61].z = 0.05f; rostro[62].z = 0.05f;
    rostro[11].z = 0.10f;

    //Ojos
    rostro[17].z = -0.05f; rostro[25].z = -0.05f;
    rostro[18].z = 0.05f; rostro[24].z = 0.05f;
    rostro[19].z = 0.08f; rostro[23].z = 0.08f;
    rostro[20].z = -0.02f; rostro[28].z = -0.02f;
    rostro[21].z = 0.03f; rostro[27].z = 0.03f;
    rostro[22].z = 0.05f; rostro[26].z = 0.05f;

    //orejas y union
    rostro[29].z = -0.35f; rostro[30].z = -0.35f;
    rostro[31].z = -0.35f; rostro[32].z = -0.35f;
    rostro[33].z = -0.35f; rostro[34].z = -0.35f;
    rostro[52].z = -0.35f; rostro[53].z = -0.35f;
    rostro[59].z = -0.28f; rostro[60].z = -0.28f;

    //nariz
    rostro[35].z = 0.18f;
    rostro[36].z = 0.20f; rostro[37].z = 0.20f;
    rostro[38].z = 0.25f; rostro[40].z = 0.25f;
    rostro[39].z = 0.30f;

    //pomulos
    rostro[41].z = -0.05f; rostro[42].z = -0.05f;

    //boca vieja
    rostro[43].z = 0.12f; rostro[44].z = 0.12f; rostro[45].z = 0.12f;
    rostro[46].z = 0.12f; rostro[47].z = 0.12f; rostro[48].z = 0.12f;
    rostro[49].z = 0.12f; rostro[50].z = 0.12f;
    rostro[66].z = 0.12f; rostro[67].z = 0.12f; rostro[68].z = 0.12f;

    //menton y mandibula
    rostro[51].z = 0.02f; rostro[57].z = -0.02f;
    rostro[56].z = -0.10f; rostro[58].z = -0.10f;
    rostro[54].z = -0.22f; rostro[55].z = -0.22f;

    //tallo
    rostro[69].z = 0.02f; rostro[70].z = 0.02f;
    rostro[71].z = 0.04f; rostro[72].z = 0.04f;

    //boca calabaza
    rostro[73].z = 0.04f; rostro[79].z = 0.04f;
    rostro[74].z = 0.14f; rostro[78].z = 0.14f;
    rostro[75].z = 0.17f; rostro[77].z = 0.17f;
    rostro[76].z = 0.14f;
    rostro[80].z = 0.10f; rostro[82].z = 0.10f;
    rostro[81].z = 0.08f;
}


// Volver al modo serio
// Se restauran los puntos antes de una expresion

void restaurar_base(void)
{
    for(int i = 0; i < Total_Puntos; i++) {
        rostro[i].x = rostro[i].xBase;
        rostro[i].y = rostro[i].yBase;
    }
}


// Frame 1: Feliz
// Ojos entrecerrados y sonrisa maligna

void rostro_feliz(void)
{
    restaurar_base();

    //Ojos medio cerrados y sonrisa maligna
    rostro[20].y += 0.030f; rostro[21].y += 0.050f; rostro[22].y += 0.030f;
    rostro[26].y += 0.030f; rostro[27].y += 0.050f; rostro[28].y += 0.030f;
    rostro[18].y -= 0.010f; rostro[24].y -= 0.010f;

    //cejas bajan
    rostro[10].y -= 0.030f; rostro[12].y -= 0.030f;
    rostro[61].y -= 0.015f; rostro[62].y -= 0.015f;

    //mejillas
    rostro[41].y += 0.030f; rostro[42].y += 0.030f;

    //Boca calabaza
    rostro[73].x -= 0.050f; rostro[73].y += 0.100f;
    rostro[79].x += 0.050f; rostro[79].y += 0.100f;

    rostro[74].y += 0.010f; rostro[78].y += 0.010f;
    rostro[76].y -= 0.020f;

    rostro[80].x -= 0.040f; rostro[80].y -= 0.040f;
    rostro[82].x += 0.040f; rostro[82].y -= 0.040f;
    rostro[81].y -= 0.030f;
}


// Frame 2: Enojado
// Se baja la parte interna de las cejas y la boca se aprieta

void rostro_enojado(void)
{
    restaurar_base();

    //ceja izquierda
    rostro[8].y += 0.030f; rostro[9].y -= 0.030f;
    rostro[10].x += 0.030f; rostro[10].y -= 0.090f;
    rostro[61].x += 0.010f; rostro[61].y -= 0.050f;

    //ceja derecha
    rostro[14].y += 0.030f; rostro[13].y -= 0.030f;
    rostro[12].x -= 0.030f; rostro[12].y -= 0.090f;
    rostro[62].x -= 0.010f; rostro[62].y -= 0.050f;

    //ojos tensos
    rostro[18].y -= 0.020f; rostro[19].y -= 0.030f;
    rostro[23].y -= 0.030f; rostro[24].y -= 0.020f;

    //boca calabaza
    rostro[73].x += 0.030f; rostro[73].y -= 0.060f;
    rostro[79].x -= 0.030f; rostro[79].y -= 0.060f;

    rostro[74].y -= 0.030f; rostro[76].y -= 0.030f; rostro[78].y -= 0.030f;
    rostro[75].y += 0.020f; rostro[77].y += 0.020f;

    rostro[80].y += 0.020f; rostro[82].y += 0.020f;
    rostro[81].y += 0.030f;
}


// Frame 3: Triste
// Se alzan las partes internas de las cejas y la boca cae

void rostro_triste(void)
{
    restaurar_base();

    //ceja parte interna sube
    rostro[8].y -= 0.040f; rostro[14].y -= 0.040f;
    rostro[9].y += 0.020f; rostro[13].y += 0.020f;
    rostro[10].x += 0.010f; rostro[10].y += 0.060f;
    rostro[12].x -= 0.010f; rostro[12].y += 0.060f;
    rostro[61].y += 0.030f; rostro[62].y += 0.030f;

    //ojos mas caidos
    rostro[17].y -= 0.040f; rostro[25].y -= 0.040f;
    rostro[18].y -= 0.015f; rostro[24].y -= 0.015f;

    //boca calabaza
    rostro[73].x += 0.040f; rostro[73].y -= 0.130f;
    rostro[79].x -= 0.040f; rostro[79].y -= 0.130f;

    rostro[74].y -= 0.020f; rostro[78].y -= 0.020f;
    rostro[75].y += 0.030f; rostro[77].y += 0.030f;
    rostro[76].y += 0.030f;

    rostro[80].y -= 0.060f; rostro[82].y -= 0.060f;
    rostro[81].y += 0.020f;
}


//textura calabaza
void cargar_textura(void)
{
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++)
    {
        for(int j = 0; j < TEX_WIDTH; j++)
        {
            float h = (float)j / (TEX_WIDTH - 1);
            float v = (float)i / (TEX_HEIGHT - 1);

            //Calabaza gajos
            float gajo = 0.5f + 0.5f * sinf(h * 6.28f * 5.0f);
            float tono = 0.78f + 0.22f * gajo;

            //manchas
            int ruido = (i * 7 + j * 13 + (i * j) % 5) % 9;
            tono -= ruido * 0.008f;

            float r = tono, g = tono, b = tono;

            //cicatriz
            float ax = 0.10f, ay = 0.52f;
            float bx = 0.22f, by = 0.34f;
            float dx = bx - ax, dy = by - ay;

            float t = ((h - ax) * dx + (v - ay) * dy) / (dx * dx + dy * dy);
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;

            float px = ax + t * dx;
            float py = ay + t * dy;
            float dist = sqrtf((h - px) * (h - px) + (v - py) * (v - py));

            if (dist < 0.018f) {
                r = 0.35f; g = 0.10f; b = 0.10f;
            }
            imagen[i][j][0] = (GLubyte)(r * 255);
            imagen[i][j][1] = (GLubyte)(g * 255);
            imagen[i][j][2] = (GLubyte)(b * 255);
        }
    }

    glGenTextures(1, &textura_id);
    glBindTexture(GL_TEXTURE_2D, textura_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

// calcular normal 
void calcular_normal(PuntoFacial p1, PuntoFacial p2, PuntoFacial p3, float *n)
{
    float v1x = p2.x - p1.x;
    float v1y = p2.y - p1.y;
    float v1z = p2.z - p1.z;

    float v2x = p3.x - p1.x;
    float v2y = p3.y - p1.y;
    float v2z = p3.z - p1.z;

    //producto cruz
    n[0] = v1y * v2z - v1z * v2y;
    n[1] = v1z * v2x - v1x * v2z;
    n[2] = v1x * v2y - v1y * v2x;

    //Normalizar
    float longitud = sqrtf(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]);

    if(longitud > 0.00001f)
    {
        n[0] /= longitud;
        n[1] /= longitud;
        n[2] /= longitud;
    }
    else
    {
        //triangulo 
        n[0] = 0.0f;
        n[1] = 0.0f;
        n[2] = 1.0f;
    }
}


void dibuja_cejas(void)
{
    int total = sizeof(triangulos_cejas) / sizeof(triangulos_cejas[0]);

    glEnable(GL_LIGHTING);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ceja_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, ceja_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, ceja_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, ceja_shininess);

    glBegin(GL_TRIANGLES);
    for(int i = 0; i < total; i++)
    {
        int a = triangulos_cejas[i].a;
        int b = triangulos_cejas[i].b;
        int c = triangulos_cejas[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }
    glEnd();
    glDisable(GL_LIGHTING);
}

void dibuja_labios(void)
{
    int total_sup = sizeof(triangulos_labio_superior) / sizeof(triangulos_labio_superior[0]);
    int total_inf = sizeof(triangulos_labio_inferior) / sizeof(triangulos_labio_inferior[0]);

    glEnable(GL_LIGHTING);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, piel_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, piel_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, piel_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, piel_shininess);

    //textura
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_id);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glBegin(GL_TRIANGLES);

    for(int i = 0; i < total_sup; i++)
    {
        int a = triangulos_labio_superior[i].a;
        int b = triangulos_labio_superior[i].b;
        int c = triangulos_labio_superior[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glTexCoord2f(rostro[a].h, rostro[a].v);
        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);

        glTexCoord2f(rostro[b].h, rostro[b].v);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);

        glTexCoord2f(rostro[c].h, rostro[c].v);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }

    //labio inferior con textura 
    for(int i = 0; i < total_inf; i++)
    {
        int a = triangulos_labio_inferior[i].a;
        int b = triangulos_labio_inferior[i].b;
        int c = triangulos_labio_inferior[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glTexCoord2f(rostro[a].h, rostro[a].v);
        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);

        glTexCoord2f(rostro[b].h, rostro[b].v);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);

        glTexCoord2f(rostro[c].h, rostro[c].v);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
}

void dibuja_ojos(void)
{
    int total = sizeof(triangulos_ojos) / sizeof(triangulos_ojos[0]);

    glEnable(GL_LIGHTING);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, brillo_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, brillo_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, brillo_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, brillo_emission);

    glBegin(GL_TRIANGLES);

    for(int i = 0; i < total; i++)
    {
        int a = triangulos_ojos[i].a;
        int b = triangulos_ojos[i].b;
        int c = triangulos_ojos[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }

    glEnd();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, sin_emission);

    glDisable(GL_LIGHTING);
}


void dibuja_tallo(void)
{
    int total = sizeof(triangulos_tallo) / sizeof(triangulos_tallo[0]);

    glEnable(GL_LIGHTING);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, tallo_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, tallo_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, tallo_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, tallo_shininess);

    glBegin(GL_TRIANGLES);
    for(int i = 0; i < total; i++)
    {
        int a = triangulos_tallo[i].a;
        int b = triangulos_tallo[i].b;
        int c = triangulos_tallo[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }
    glEnd();
    glDisable(GL_LIGHTING);
}

void dibuja_nariz(void)
{
    int total = sizeof(triangulos_nariz) / sizeof(triangulos_nariz[0]);

    glEnable(GL_LIGHTING);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, nariz_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, nariz_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, nariz_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, nariz_shininess);

    glBegin(GL_TRIANGLES);
    for(int i = 0; i < total; i++)
    {
        int a = triangulos_nariz[i].a;
        int b = triangulos_nariz[i].b;
        int c = triangulos_nariz[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }
    glEnd();
    glDisable(GL_LIGHTING);
}

void dibuja_boca(void)
{
    int total = sizeof(triangulos_boca) / sizeof(triangulos_boca[0]);

    glEnable(GL_LIGHTING);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, brillo_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, brillo_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, brillo_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, brillo_emission);

    glBegin(GL_TRIANGLES);
    for(int i = 0; i < total; i++)
    {
        int a = triangulos_boca[i].a;
        int b = triangulos_boca[i].b;
        int c = triangulos_boca[i].c;

        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }
    glEnd();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, sin_emission);
    glDisable(GL_LIGHTING);
}


// Interpolacion
void ir_expresion(void (*expresion)(void))
{
    for(int i = 0; i < Total_Puntos; i++) {
        origen_x[i] = rostro[i].x;
        origen_y[i] = rostro[i].y;
    }

    expresion();

    for(int i = 0; i < Total_Puntos; i++) {
        destino_x[i] = rostro[i].x;
        destino_y[i] = rostro[i].y;

        rostro[i].x = origen_x[i];
        rostro[i].y = origen_y[i];
    }

    t_expr = 0.0f;
}

//cada 16 ms avanza la transicion
void actualizar_expresion(int valor)
{
    if(t_expr < 1.0f)
    {
        t_expr += 0.04f;
        if(t_expr > 1.0f) t_expr = 1.0f;

        //suavizado
        float s = t_expr * t_expr * (3.0f - 2.0f * t_expr);

        for(int i = 0; i < Total_Puntos; i++) {
            rostro[i].x = origen_x[i] + (destino_x[i] - origen_x[i]) * s;
            rostro[i].y = origen_y[i] + (destino_y[i] - origen_y[i]) * s;
        }

        glutPostRedisplay();
    }

    glutTimerFunc(16, actualizar_expresion, 0);
}


// Puntos principales

int es_punto_principal(int id)
{
    switch(id) {

        //Frente
        case 63: case 64: case 65:

        //Cejas
        case 8: case 9: case 10:
        case 12: case 13: case 14:

        // Ojos
        case 17: case 18: case 19:
        case 20: case 21: case 22:
        case 23: case 24: case 25:
        case 26: case 27: case 28:

        // Nariz
        case 35: case 36: case 37:
        case 38: case 39: case 40:

        //Boca calabaza
        case 73: case 76: case 79: case 81:

        //tallo
        case 71: case 72:

        //Menton
        case 51:
        case 56: case 57: case 58:

            return 1;
    }

    return 0;
}

// Puntos de la boca vieja
int es_punto_oculto(int id)
{
    switch(id) {
        case 43: case 44: case 45: case 46:
        case 47: case 48: case 49: case 50:
        case 66: case 67: case 68:
            return 1;
    }
    return 0;
}

void dibuja_piel(void)
{
    int total = sizeof(triangulos_piel) / sizeof(triangulos_piel[0]);

    //Iluminacion
    glEnable(GL_LIGHTING);

    //Color de la piel (material)
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, piel_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, piel_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, piel_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, piel_shininess);

    //textura
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura_id);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glBegin(GL_TRIANGLES);

    for(int i = 0; i < total; i++)
    {
        int a = triangulos_piel[i].a;
        int b = triangulos_piel[i].b;
        int c = triangulos_piel[i].c;

        //Normal calculada para cada triangulo
        float n[3];
        calcular_normal(rostro[a], rostro[b], rostro[c], n);
        glNormal3f(n[0], n[1], n[2]);

        glTexCoord2f(rostro[a].h, rostro[a].v);
        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);

        glTexCoord2f(rostro[b].h, rostro[b].v);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);

        glTexCoord2f(rostro[c].h, rostro[c].v);
        glVertex3f(rostro[c].x, rostro[c].y, rostro[c].z);
    }

    glEnd();
    glDisable(GL_TEXTURE_2D);
    //off luz de lineas y puntos
    glDisable(GL_LIGHTING);
}

// Rostro dibuado

void dibuja_rostro(void)
{
    //Aristas
    glColor3f(0.10f, 0.10f, 0.10f);
    glLineWidth(1.0f);

    glBegin(GL_LINES);
    for(int i = 0; i < Total_Aristas; i++) {
        int a = aristas[i].a;
        int b = aristas[i].b;

        glVertex3f(rostro[a].x, rostro[a].y, rostro[a].z);
        glVertex3f(rostro[b].x, rostro[b].y, rostro[b].z);
    }
    glEnd();

    // Nodos secundarios color negro
    glColor3f(0.05f, 0.05f, 0.05f);
    glPointSize(4.0f);

    glBegin(GL_POINTS);
    for(int i = 0; i < Total_Puntos; i++)
        if(!es_punto_principal(i) && !es_punto_oculto(i))
            glVertex3f(rostro[i].x, rostro[i].y, rostro[i].z);
    glEnd();

    //los nodos principales color rojo
    glColor3f(0.85f, 0.05f, 0.05f);
    glPointSize(7.0f);

    glBegin(GL_POINTS);
    for(int i = 0; i < Total_Puntos; i++)
        if(es_punto_principal(i))
            glVertex3f(rostro[i].x, rostro[i].y, rostro[i].z);
    glEnd();
}

void cargar_texturas_entorno(void)
{
    GLubyte img_nieve[64][64][3];
    GLubyte img_caramelo[64][64][3];
    GLubyte img_madera[64][64][3];

    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            //1 Nieve blanca azulada
            int brillo = ((i * 17 + j * 31) % 11 == 0) ? 255 : 225 + ((i + j) % 15);
            if (brillo > 255) brillo = 255;
            img_nieve[i][j][0] = (GLubyte)(brillo - 10);
            img_nieve[i][j][1] = (GLubyte)(brillo - 5);
            img_nieve[i][j][2] = (GLubyte)brillo;

            //2 Baston
            int franja = ((i + j) / 8) % 2;
            img_caramelo[i][j][0] = 240;
            img_caramelo[i][j][1] = franja ? 30 : 240;
            img_caramelo[i][j][2] = franja ? 30 : 240;

            //3 Madera 
            int veta = 90 + (int)(20.0f * sinf(i * 0.4f)) + ((j * 3) % 12);
            img_madera[i][j][0] = (GLubyte)veta;
            img_madera[i][j][1] = (GLubyte)(veta * 0.55f);
            img_madera[i][j][2] = (GLubyte)(veta * 0.25f);
        }
    }

    //textura nieve OpenGL y repeticion
    glGenTextures(1, &tex_nieve_id);
    glBindTexture(GL_TEXTURE_2D, tex_nieve_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, img_nieve);

    //textura baston
    glGenTextures(1, &tex_caramelo_id);
    glBindTexture(GL_TEXTURE_2D, tex_caramelo_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, img_caramelo);

    //textura madera trineo
    glGenTextures(1, &tex_madera_id);
    glBindTexture(GL_TEXTURE_2D, tex_madera_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, img_madera);
}

// Piso de nieve el principal
void dibuja_suelo_nieve(void)
{
    glEnable(GL_LIGHTING);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, nieve_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, nieve_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, nieve_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 20.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_nieve_id);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    //la textura se repite
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f); 
        glTexCoord2f(0.0f, 0.0f);   glVertex3f(-18.0f, 0.0f,  18.0f);
        glTexCoord2f(10.0f, 0.0f);  glVertex3f( 18.0f, 0.0f,  18.0f);
        glTexCoord2f(10.0f, 10.0f); glVertex3f( 18.0f, 0.0f, -18.0f);
        glTexCoord2f(0.0f, 10.0f);  glVertex3f(-18.0f, 0.0f, -18.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
}

//Monticulo de nievele
void dibuja_monticulo(float x, float z, float radio)
{
    glEnable(GL_LIGHTING);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, nieve_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, nieve_diffuse);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_nieve_id);

    glPushMatrix();
        glTranslatef(x, 0.0f, z);
        glScalef(0.95f, 1.35f, 0.95f); 
        glutSolidSphere(radio, 18, 14);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
}

// Pino navideño 
void dibuja_pino(float x, float z, float escala)
{
    glEnable(GL_LIGHTING);
    glPushMatrix();
        glTranslatef(x, 0.0f, z);
        glScalef(escala, escala, escala);

        //parte del tronco
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, madera_ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, madera_diffuse);
        glPushMatrix();
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            glutSolidCone(0.35, 1.2, 12, 4);
        glPopMatrix();

        //hojas apilados hacia arriba
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, pino_ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, pino_diffuse);
        for (int nivel = 0; nivel < 3; nivel++) {
            glPushMatrix();
                glTranslatef(0.0f, 0.8f + nivel * 0.75f, 0.0f);
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                glutSolidCone(1.1f - nivel * 0.25f, 1.4f, 14, 4);
            glPopMatrix();
        }

        //Esferas decorando
        GLfloat luz_esfera1[] = {0.9f, 0.1f, 0.1f, 1.0f}; //roja
        GLfloat luz_esfera2[] = {0.9f, 0.8f, 0.1f, 1.0f}; //dorada
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, luz_esfera1);
        glPushMatrix(); glTranslatef(0.65f, 1.1f, 0.3f); glutSolidSphere(0.12, 8, 8); glPopMatrix();
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, luz_esfera2);
        glPushMatrix(); glTranslatef(-0.50f, 1.8f, 0.4f); glutSolidSphere(0.12, 8, 8); glPopMatrix();
        
        //Apaga la emision
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, sin_emission);
    glPopMatrix();
    glDisable(GL_LIGHTING);
}

//Baston caramelo
void dibuja_baston(float x, float z, float rot)
{
    glEnable(GL_LIGHTING);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, nieve_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, nieve_diffuse);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_caramelo_id);

    glPushMatrix();
        glTranslatef(x, 0.0f, z);
        glRotatef(rot, 0.0f, 1.0f, 0.0f);

        //Palo
        glPushMatrix();
            glTranslatef(0.0f, 0.9f, 0.0f);
            glScalef(0.16f, 1.8f, 0.16f);
            glutSolidCube(1.0);
        glPopMatrix();

        //Curva del baston
        glPushMatrix();
            glTranslatef(0.22f, 1.8f, 0.0f);
            glutSolidTorus(0.08, 0.22, 10, 14);
        glPopMatrix();
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
}

//Trineo 
void dibuja_trineo(float x, float z)
{
    glEnable(GL_LIGHTING);
    glPushMatrix();
        glTranslatef(x, 0.0f, z);

        //patines inferiores
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, luz_luna_ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, luz_luna_specular);
        for (int lado = -1; lado <= 1; lado += 2) {
            glPushMatrix();
                glTranslatef(lado * 0.75f, 0.12f, 0.0f);
                glScalef(0.10f, 0.12f, 2.4f);
                glutSolidCube(1.0);
            glPopMatrix();
        }

        //Cabina y el respaldo 
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex_madera_id);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, trineo_rojo_amb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, trineo_rojo_dif);

        glPushMatrix();
            glTranslatef(0.0f, 0.45f, 0.0f);
            glScalef(1.5f, 0.55f, 2.0f);
            glutSolidCube(1.0);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.85f, 0.85f);
            glScalef(1.5f, 0.65f, 0.25f);
            glutSolidCube(1.0);
        glPopMatrix();
        glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glDisable(GL_LIGHTING);
}

//Elementos del campo
void dibuja_escenario(void)
{
    dibuja_suelo_nieve();

    //Coloca los monticulos (6)
    for (int i = 0; i < MONTICULOS_TOTAL; i++) {
        dibuja_monticulo(pos_monticulos[i][0], pos_monticulos[i][1], 1.15f);
    }

    //Pinos alrededor
    dibuja_pino(-9.5f, -8.0f, 1.3f);
    dibuja_pino( 9.5f, -8.0f, 1.4f);
    dibuja_pino(-10.5f, 0.0f, 1.2f);
    dibuja_pino( 10.5f, 1.0f, 1.3f);
    dibuja_pino(-9.0f,  8.5f, 1.1f);
    dibuja_pino( 9.0f,  8.5f, 1.2f);

    //Bastones de caramelo 
    dibuja_baston(-6.5f,  9.0f,  20.0f);
    dibuja_baston( 6.5f,  9.0f, -20.0f);
    dibuja_baston(-7.0f, -2.5f,  45.0f);
    dibuja_baston( 7.0f, -3.5f, -35.0f);

    //Trineo meta
    dibuja_trineo(0.0f, 10.5f);
}

//Malla facial encapsulada (para que este en el fondo del escenario)
void dibuja_pumpkinhead(void)
{
    glPushMatrix();
        glTranslatef(0.0f + tras_x, 2.2f + tras_y, -15.5f + tras_z);
        glScalef(2.2f * zoom, 2.2f * zoom, 2.2f * zoom);
        glRotatef(angulo_villano, 0.0f, 1.0f, 0.0f);
        glRotatef(rot_x, 1.0f, 0.0f, 0.0f);
        glRotatef(rot_y, 0.0f, 1.0f, 0.0f);

        if (modo_alambrico)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        //Llama a las funciones 
        dibuja_piel();
        dibuja_labios();
        dibuja_cejas();
        dibuja_ojos();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.02f);
            dibuja_tallo();
            dibuja_nariz();
            dibuja_boca();
        glPopMatrix();

        if (modo_alambrico) {
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 0.03f);
                dibuja_rostro();
            glPopMatrix();
        }

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glPopMatrix();
}

void dibuja_duende(void)
{
    glEnable(GL_LIGHTING);

    float altura_torso = duende_agachado ? 0.52f : (0.78f + 0.03f * fabsf(sinf(paso_animado)));
    float balanceo = duende_agachado ? 0.0f : (28.0f * sinf(paso_animado));

    //Posicion y orientacion
    glPushMatrix();
        glTranslatef(duende_x, 0.0f, duende_z);
        glRotatef(duende_rot_y, 0.0f, 1.0f, 0.0f);

        //Piernas
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, duende_rojo_amb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, duende_rojo_dif);

        //Pierna izq
        glPushMatrix();
            glTranslatef(-0.13f, altura_torso - 0.22f, 0.0f);
            glRotatef(balanceo, 1.0f, 0.0f, 0.0f);
            glScalef(0.14f, duende_agachado ? 0.25f : 0.45f, 0.14f);
            glutSolidCube(1.0);
        glPopMatrix();

        //Pierna der
        glPushMatrix();
            glTranslatef(0.13f, altura_torso - 0.22f, 0.0f);
            glRotatef(-balanceo, 1.0f, 0.0f, 0.0f);
            glScalef(0.14f, duende_agachado ? 0.25f : 0.45f, 0.14f);
            glutSolidCube(1.0);
        glPopMatrix();

        //Torso
        glPushMatrix();
            glTranslatef(0.0f, altura_torso, 0.0f);
            if (duende_agachado) glRotatef(20.0f, 1.0f, 0.0f, 0.0f);

            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, duende_verde_amb);
            glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, duende_verde_dif);
            glPushMatrix();
                glScalef(0.42f, 0.50f, 0.26f);
                glutSolidCube(1.0);
            glPopMatrix();

            //Brazos
            for (int lado = -1; lado <= 1; lado += 2) {
                glPushMatrix();
                    glTranslatef(lado * 0.28f, 0.12f, 0.0f);
                    glRotatef(-lado * balanceo, 1.0f, 0.0f, 0.0f);
                    glScalef(0.12f, 0.40f, 0.12f);
                    glutSolidCube(1.0);
                glPopMatrix();
            }

            glPushMatrix();
                glTranslatef(0.0f, 0.42f, 0.0f);

                //Cabeza
                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, duende_piel_amb);
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, duende_piel_dif);
                glutSolidSphere(0.20, 14, 14);

        //Orejas 
                for (int lado = -1; lado <= 1; lado += 2) {
                    glPushMatrix();
                        glTranslatef(lado * 0.20f, 0.02f, 0.0f);
                        glRotatef(lado * 90.0f, 0.0f, 1.0f, 0.0f);
                        glutSolidCone(0.05, 0.12, 8, 2);
                    glPopMatrix();
                }

            //Gorro
                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, duende_verde_amb);
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, duende_verde_dif);
                glPushMatrix();
                    glTranslatef(0.0f, 0.14f, 0.0f);
                    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                    glutSolidCone(0.21, 0.42, 12, 4);
                glPopMatrix();

                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, nieve_ambient);
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, nieve_diffuse);
                glPushMatrix();
                    glTranslatef(0.0f, 0.56f, 0.0f);
                    glutSolidSphere(0.06, 8, 8);
                glPopMatrix();
            glPopMatrix(); 

        glPopMatrix(); 
    glPopMatrix(); 

    glDisable(GL_LIGHTING);
}

void configurar_objeto(int indice, int id, int tipo, float x, float z, float r, float g, float b)
{
    objetos[indice].id = id;
    objetos[indice].tipo = tipo;
    objetos[indice].x = x;
    objetos[indice].y = 0.35f;
    objetos[indice].z = z;
    objetos[indice].r = r;
    objetos[indice].g = g;
    objetos[indice].b = b;
    objetos[indice].activo = 1;
}
//numero aleatorio
float rango_aleatorio(float min, float max)
{
    float escala = rand() / (float)RAND_MAX;
    return min + escala * (max-min);
}

//se generan los regalos y bolas de nieve
void inicializar_objetos(void)
{
    float colores[5][3] = {
        {0.90f, 0.15f, 0.15f},
        {0.15f, 0.45f, 0.90f},
        {0.95f, 0.75f, 0.10f},
        {0.75f, 0.20f, 0.85f},
        {0.15f, 0.80f, 0.45f}
    };

    for(int i = 0; i < MAX_OBJETOS; i++) {
        float rx, rz;
        int posicion_valida;

        //coordenada que no choque con nada
        do {
            posicion_valida = 1;
            rx = rango_aleatorio(-14.0f, 14.0f);
            rz = rango_aleatorio(-11.5f, 11.5f);

            //evitar el trineo
            float d_trineo = sqrtf((rx - 3.5f) * (rx - 3.5f) + (rz - 10.5f) * (rz - 10.5f));
            if (d_trineo < 3.2f) posicion_valida = 0;

            //evita al duende
            float d_duende = sqrtf((rx - 0.0f) * (rx - 0.0f) + (rz - 8.5f) * (rz - 8.5f));
            if (d_duende < 2.5f) posicion_valida = 0;

            //evita que se encimen los objetos
            for (int j = 0; j < i; j++) {
                float d_obj = sqrtf((rx - objetos[j].x) * (rx - objetos[j].x) + (rz - objetos[j].z) * (rz - objetos[j].z));
                if (d_obj < 2.2f) {
                    posicion_valida = 0;
                    break;
                }
            }
        } while (!posicion_valida);

        if (i < 5) {
            configurar_objeto(i, i + 1, 0, rx, rz, colores[i][0], colores[i][1], colores[i][2]);
        } else {
            configurar_objeto(i, i + 1, 1, rx, rz, 0.92f, 0.96f, 1.00f);
        }
    }
}


void dibuja_objetos(void)
{
    glEnable(GL_LIGHTING);
    rot_objetos += 0.25f;
    if (rot_objetos >= 360.0f) rot_objetos -= 360.0f;

    for(int i = 0; i < MAX_OBJETOS; i++) {
        if (objetos[i].activo) {
            glPushMatrix();
                float flotar = 0.03f * sinf(rot_objetos * 0.03f + objetos[i].id);
                glTranslatef(objetos[i].x, objetos[i].y + flotar, objetos[i].z);
                glRotatef(rot_objetos, 0.0f, 1.0f, 0.0f);

                GLfloat mat_amb[] = {objetos[i].r * 0.35f, objetos[i].g * 0.35f, objetos[i].b * 0.35f, 1.0f};
                GLfloat mat_dif[] = {objetos[i].r, objetos[i].g, objetos[i].b, 1.0f};
                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_amb);
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_dif);

                if (objetos[i].tipo == 0) {
                    //Caja de regalo
                    glutSolidCube(0.55);

                    GLfloat liston_amb[] = {0.4f, 0.32f, 0.05f, 1.0f};
                    GLfloat liston_dif[] = {1.0f, 0.85f, 0.15f, 1.0f};
                    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, liston_amb);
                    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, liston_dif);

                    glPushMatrix();
                        glScalef(0.58f, 0.58f, 0.12f);
                        glutSolidCube(1.0);
                    glPopMatrix();
                    glPushMatrix();
                        glScalef(0.12f, 0.58f, 0.58f);
                        glutSolidCube(1.0);
                    glPopMatrix();
                } else {
                    //Bola de nieve 
                    glutSolidSphere(0.24, 12, 12);
                }
            glPopMatrix();
        }
    }
    glDisable(GL_LIGHTING);
}

//distancia entre el duende y cada elemento
void verificar_colisiones_objetos(void)
{
    for (int i = 0; i < MAX_OBJETOS; i++) {
        if (objetos[i].activo) {
            float dx = duende_x - objetos[i].x;
            float dz = duende_z - objetos[i].z;
            float dist = sqrtf(dx * dx + dz * dz);

            if (dist < 0.95f) {
                objetos[i].activo = 0;
                if (objetos[i].tipo == 0) {
                    regalos_en_mano++;
                    printf("Regalo #%d recogido! En mano: %d | Entregados: %d/5\n",
                           objetos[i].id, regalos_en_mano, regalos_entregados);
                } else {
                    bolas_nieve++;
                    printf("Bola de nieve recogida! Total: %d\n", bolas_nieve);
                }
            }
        }
    }

    float dx_trineo = duende_x - 0.0f;
    float dz_trineo = duende_z - 10.5f;
    if (sqrtf(dx_trineo * dx_trineo + dz_trineo * dz_trineo) < 2.2f && regalos_en_mano > 0) {
        regalos_entregados += regalos_en_mano;
        regalos_en_mano = 0;
        printf("Regalos salvados! Progreso: %d / 5 <<<\n", regalos_entregados);
    }
}

//duende agchado o cubierto 
int duende_cubierto(void)
{
    if (!duende_agachado) return 0;

    float px = duende_x - 0.0f;
    float pz = duende_z - (-14.5f);

    for (int i = 0; i < MONTICULOS_TOTAL; i++) {
        float vx = pos_monticulos[i][0] - 0.0f;
        float vz = pos_monticulos[i][1] - (-14.5f);
        float dist_m = sqrtf(vx * vx + vz * vz);
        if (dist_m < 0.001f) continue;

        float ux = vx / dist_m;
        float uz = vz / dist_m;

        float avance = px * ux + pz * uz;
        float lateral = fabsf(px * uz - pz * ux);

        //Unidades que protege 
        if (avance > dist_m - 0.4f && avance < dist_m + 3.8f && lateral < 1.55f) {
            return 1;
        }
    }
    return 0;
}

void dibuja_cono_luz(void)
{
    if(villano_aturdido > 0.0f) return;

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPushMatrix();
       glTranslatef(0.0f, 0.03f, -14.5f);
       glRotatef(angulo_villano, 0.0f, 1.0f, 0.0f);

       //representacion del cono de la vision
       glBegin(GL_TRIANGLES);
          glColor4f(1.0f, 0.55f, 0.10f, 0.42f);
          glVertex3f(0.0f, 0.0f, 0.0f);

          glColor4f(1.0f, 0.45f, 0.05f, 0.05f);
          glVertex3f(-5.8f, 0.0f, 26.0f);
          glVertex3f(5.8f, 0.0f, 26.0f);
        glEnd();
    glPopMatrix();

    glDisable(GL_BLEND);
}

//temporizador, mueve la cabeza
void iniciar_juego_cinematica(void) 
{
    entrada_cinematica = 0;
    duende_x = 0.0f;
    duende_z = 8.5f;
    duende_rot_y = 180.0f;
    duende_agachado = 0;
    angulo_villano = -45.0f;
    sentido_villano = 1;
    tiempo_restante = 90.0f;
    ir_expresion(restaurar_base);
    printf("\n Inicia el juego! Recoge los 5 regalos y llevalos al trineo \n");
}

void actualizar_juego(int valor)
{
    if (menu_principal || juego_pausado) {
        glutTimerFunc(50, actualizar_juego, 0);
        return;
    }

    static int ultimo_k = -1;

    if(entrada_cinematica) {
        tiempo_entrada += 0.05f;

        for(int k = 0; k < TOTAL_KEYFRAMES - 1; k++) {
            if (tiempo_entrada >= keyframes_intro[k].tiempo && tiempo_entrada <= keyframes_intro[k + 1].tiempo) {
                
                float duracion = keyframes_intro[k + 1].tiempo - keyframes_intro[k].tiempo;
                float f = (tiempo_entrada - keyframes_intro[k].tiempo) / duracion;
                float s = f * f * (3.0f - 2.0f * f);

                cam_cin_x = keyframes_intro[k].cam_x + (keyframes_intro[k + 1].cam_x - keyframes_intro[k].cam_x) * s;
                cam_cin_y = keyframes_intro[k].cam_y + (keyframes_intro[k + 1].cam_y - keyframes_intro[k].cam_y) * s;
                cam_cin_z = keyframes_intro[k].cam_z + (keyframes_intro[k + 1].cam_z - keyframes_intro[k].cam_z) * s;
                look_cin_x = keyframes_intro[k].look_x + (keyframes_intro[k + 1].look_x - keyframes_intro[k].look_x) * s;
                look_cin_y = keyframes_intro[k].look_y + (keyframes_intro[k + 1].look_y - keyframes_intro[k].look_y) * s;
                look_cin_z = keyframes_intro[k].look_z + (keyframes_intro[k + 1].look_z - keyframes_intro[k].look_z) * s;

                duende_x = keyframes_intro[k].duende_px + (keyframes_intro[k + 1].duende_px - keyframes_intro[k].duende_px) * s;
                duende_z = keyframes_intro[k].duende_pz + (keyframes_intro[k + 1].duende_pz - keyframes_intro[k].duende_pz) * s;
                duende_agachado = keyframes_intro[k].duende_agach;
                if (f > 0.02f && !duende_agachado) paso_animado += 0.25f;

            if( k != ultimo_k) {
                ultimo_k = k;
                if (k == 0) {
                    strcpy(subtitulo_act, "Nochebuena en el Polo Norte.. La paz esta por romperse");
                } else if (k == 1) {
                    ir_expresion(rostro_feliz);
                    strcpy(subtitulo_act, "PumpkinHead ha despertado y robo los 5 regalos navideños ");
                } else if (k == 2) {
                    ir_expresion(rostro_enojado);
                    strcpy(subtitulo_act, "Su luz vigila el campo. Si te ilumina de pie, perderas");
                } else if (k == 3) {
                    ir_expresion(restaurar_base);
                    strcpy(subtitulo_act, "Cubrete detras de los monticulos de nieve y mantente agachado (C)");
                } else if (k == 4) {
                    strcpy(subtitulo_act, "Lanza bolas de nieve (F) para aturdir a PumpkinHead y ganar tiempo");
                }
            }
            if (k == 0) {
                angulo_villano = 0.0f;
            } else {
                angulo_villano = 35.0f * sinf((tiempo_entrada - 20.0f) * 0.35f);
            }
            break;
        }
    }

        if (tiempo_entrada >= 95.0f) {
            iniciar_juego_cinematica();
        }
        glutPostRedisplay();
        glutTimerFunc(50, actualizar_juego, 0);
        return;
    }

    //cinematica del final victoria
    if (salida_cinematica) {
        tiempo_salida += 0.05f;
        paso_animado += 0.35f;

        for (int k = 0; k < TOTAL_KEYFRAMES_OUTRO - 1; k++) {
            if (tiempo_salida >= keyframes_outro[k].tiempo &&
                tiempo_salida <= keyframes_outro[k + 1].tiempo) {

                float f = (tiempo_salida - keyframes_outro[k].tiempo) /
                          (keyframes_outro[k + 1].tiempo - keyframes_outro[k].tiempo);
                float s = f * f * (3.0f - 2.0f * f);

                cam_cin_x  = keyframes_outro[k].cam_x  + (keyframes_outro[k + 1].cam_x  - keyframes_outro[k].cam_x)  * s;
                cam_cin_y  = keyframes_outro[k].cam_y  + (keyframes_outro[k + 1].cam_y  - keyframes_outro[k].cam_y)  * s;
                cam_cin_z  = keyframes_outro[k].cam_z  + (keyframes_outro[k + 1].cam_z  - keyframes_outro[k].cam_z)  * s;
                look_cin_x = keyframes_outro[k].look_x + (keyframes_outro[k + 1].look_x - keyframes_outro[k].look_x) * s;
                look_cin_y = keyframes_outro[k].look_y + (keyframes_outro[k + 1].look_y - keyframes_outro[k].look_y) * s;
                look_cin_z = keyframes_outro[k].look_z + (keyframes_outro[k + 1].look_z - keyframes_outro[k].look_z) * s;
                duende_x   = keyframes_outro[k].duende_px;
                duende_z   = keyframes_outro[k].duende_pz;
                break;
            }
        }

        if (tiempo_salida >= 15.0f) {
            salida_cinematica = 0;
            juego_terminado = 1;
            gano_juego = 1;
        }

        glutPostRedisplay();
        glutTimerFunc(50, actualizar_juego, 0);
        return;
    }

    if (!juego_terminado) {
        tiempo_restante -= 0.05f;
        if (tiempo_restante <= 0.0f) {
            tiempo_restante = 0.0f;
            juego_terminado = 1;
            gano_juego = 0;
            ir_expresion(rostro_feliz);
            printf("\n--- Tiempo Agotado, PumpkinHead ha Ganado. Presiona R para reiniciar ---\n");
        }

        if(villano_aturdido > 0.0f) {
            villano_aturdido -= 0.05f;
            if(villano_aturdido <= 0.0f) {
                villano_aturdido = 0.0f;
                ir_expresion(restaurar_base);
                printf("PumpkinHead se recupero\n");
            }
        } else {
            angulo_villano += sentido_villano * 0.45f;
            if (angulo_villano >= 48.0f) {
                angulo_villano = 48.0f;
                sentido_villano = -1;
            } else if (angulo_villano <= -48.0f) {
                angulo_villano = -48.0f;
                sentido_villano = 1;
            }

            float dx = duende_x - 0.0f;
            float dz = duende_z - (-14.5f);
            float angulo_duende = atan2f(dx, dz) * (180.0f / 3.14159265f);
            float diferencia = fabsf(angulo_duende - angulo_villano);

            if (tiempo_restante < 87.0f && diferencia < 9.0f && dz > 0.0f && dz < 25.5f) {
                if (!duende_cubierto()) {
                    juego_terminado = 1;
                    gano_juego = 0;
                    ir_expresion(rostro_enojado);
                    printf("\nTe descubrio PumpkinHead\n");
                }
            }
        }

        if (regalos_entregados >= 5 && !salida_cinematica) {
            salida_cinematica = 1;
            tiempo_salida = 0.0f;
            villano_aturdido = 99.0f;
            duende_rot_y = 0.0f;
            ir_expresion(rostro_triste);
            strcpy(subtitulo_act, "Lo lograste! Recuperaste los 5 regalos ");
            printf("\n Victoria! Iniciando cinematica..\n");
        }
    }
    glutPostRedisplay();
    glutTimerFunc(50, actualizar_juego, 0);
}


void dibuja_texto(float x, float y, const char *texto, void *fuente)
{
    glRasterPos2f(x, y);
    for (const char *c = texto; *c != '\0'; c++) {
        glutBitmapCharacter(fuente, *c);
    }
}

void dibuja_hud(void)
{
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, 1.0, 0.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

//transparencias para el hud
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if(menu_principal) {
        glColor4f(0.03f, 0.05f, 0.12f, 0.88f);
        glBegin(GL_QUADS);
            glVertex2f(0.18f, 0.25f);
            glVertex2f(0.82f, 0.25f);
            glVertex2f(0.82f, 0.78f);
            glVertex2f(0.18f, 0.78f);
        glEnd();

        glColor3f(1.0f, 0.65f, 0.15f);
        dibuja_texto(0.28f, 0.68f, "PumpkinHead: El rescate navdeño", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0f, 1.0f, 1.0f);
        dibuja_texto(0.32f, 0.56f, "[1]  Iniciar cinematica ", GLUT_BITMAP_HELVETICA_18);
        dibuja_texto(0.32f, 0.48f, "[2]  Ir al juego", GLUT_BITMAP_HELVETICA_18);
        dibuja_texto(0.32f, 0.40f, "[ESC] Salir del juego", GLUT_BITMAP_HELVETICA_18);

        glColor3f(0.75f, 0.88f, 1.0f);
        dibuja_texto(0.27f, 0.30f, "Durante el juego: WASD Mover | C Agacharse | F Bola | P Pausa", GLUT_BITMAP_HELVETICA_12);

        glDisable(GL_BLEND);
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_DEPTH_TEST);
        return;
    }
    if (juego_pausado) {
        glColor4f(0.04f, 0.06f, 0.12f, 0.82f);
        glBegin(GL_QUADS);
          glVertex2f(0.30f, 0.44f);
          glVertex2f(0.70f, 0.44f);
          glVertex2f(0.70f, 0.58f);
          glVertex2f(0.30f, 0.58f);
        glEnd();
        glColor3f(1.0f, 0.88f, 0.25f);
        dibuja_texto(0.42f, 0.51f, "Juego en pausa", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 1.0f, 1.0f);
        dibuja_texto(0.36f, 0.46f, "Presiona P para reanudar", GLUT_BITMAP_HELVETICA_18);
    }




    if (entrada_cinematica || salida_cinematica) {
        glColor4f(0.04f, 0.06f, 0.12f, 0.82f);
        glBegin(GL_QUADS);
            glVertex2f(0.0f, 0.00f);
            glVertex2f(1.0f, 0.00f);
            glVertex2f(1.0f, 0.14f);
            glVertex2f(0.0f, 0.14f);
        glEnd();

        char sub_info[140];
        glColor3f(1.0f, 0.88f, 0.30f);
        dibuja_texto(0.04f, 0.08f, subtitulo_act, GLUT_BITMAP_HELVETICA_18);

        glColor3f(0.82f, 0.88f, 0.96f);
        if (entrada_cinematica) {
            sprintf(sub_info, "Cinematica Intro: %.0f / 95s   [Presiona ENTER para saltar al juego]", tiempo_entrada);
        } else {
            sprintf(sub_info, "Cinematica final de victoria: %.0f / 15s", tiempo_salida);
        }
        dibuja_texto(0.04f, 0.03f, sub_info, GLUT_BITMAP_HELVETICA_12);

        glDisable(GL_BLEND);
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_DEPTH_TEST);
        return;
    }

 //La barra superior 
    glColor4f(0.05f, 0.08f, 0.14f, 0.78f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.92f);
        glVertex2f(1.0f, 0.92f);
        glVertex2f(1.0f, 1.00f);
        glVertex2f(0.0f, 1.00f);
    glEnd();

// Barra inferior
    glColor4f(0.05f, 0.08f, 0.14f, 0.78f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.00f);
        glVertex2f(1.0f, 0.00f);
        glVertex2f(1.0f, 0.06f);
        glVertex2f(0.0f, 0.06f);
    glEnd();

    char buffer[160];

//Barra superior
    glColor3f(1.0f, 1.0f, 1.0f);
    sprintf(buffer, "Tiempo: %.0fs | Regalos en la mano: %d | Entregados en el trineo: %d / 5 | Bolas de nieve: %d",
            tiempo_restante, regalos_en_mano, regalos_entregados, bolas_nieve);
    dibuja_texto(0.03f, 0.95f, buffer, GLUT_BITMAP_HELVETICA_18);
//Aviso regalos en la mano
    if (!juego_terminado && regalos_en_mano > 0) {
        glColor4f(0.05f, 0.08f, 0.14f, 0.75f);
        glBegin(GL_QUADS);
           glVertex2f(0.26f, 0.84f);
           glVertex2f(0.74f, 0.84f);
           glVertex2f(0.74f, 0.90f);
           glVertex2f(0.26f, 0.90f);
        glEnd();

        glColor3f(1.0f, 0.88f, 0.25f);
        sprintf(buffer, "Llevas %d regalos! Llevalos al Trineo", regalos_en_mano);
        dibuja_texto(0.31f, 0.86f, buffer, GLUT_BITMAP_HELVETICA_18);
    }

    if (!juego_terminado && villano_aturdido > 0.0f) {
        glColor3f(0.45f, 0.92f, 1.0f);
        sprintf(buffer, "PumpkinHead esta Aturdido! (%.1fs)", villano_aturdido);
        dibuja_texto(0.38f, 0.79f, buffer, GLUT_BITMAP_HELVETICA_18);
    }

    //Controles
    glColor3f(0.85f, 0.92f, 1.0f);
    dibuja_texto(0.03f, 0.02f, "WASD: Movimiento | C: Agacharse (detras de un monticulo) | F: Lanzar bola de nieve | V: Camara | R: Reiniciar", GLUT_BITMAP_HELVETICA_12);

    if(juego_terminado) {
        glColor4f(0.04f, 0.06f, 0.12f, 0.85f);
        glBegin(GL_QUADS);
            glVertex2f(0.18f, 0.44f);
            glVertex2f(0.82f, 0.44f);
            glVertex2f(0.82f, 0.58f);
            glVertex2f(0.18f, 0.58f);
        glEnd();
    

    glColor3f(gano_juego ? 0.30f : 1.0f, gano_juego ? 1.0f : 0.32f, 0.32f);
        dibuja_texto(gano_juego ? 0.25f : 0.35f, 0.51f,
            gano_juego ? "Winner Winner Chicken Dinner! Rescataste los 5 Regalos!"
                  : "Perdiste! PumpkinHead te descubrio!",
            GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0f, 1.0f, 1.0f);
        dibuja_texto(0.36f, 0.46f, "Presiona la tecla R para jugar de nuevo", GLUT_BITMAP_HELVETICA_18);
    }

    glDisable(GL_BLEND);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}

//Display
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (entrada_cinematica || salida_cinematica) {
        gluLookAt(cam_cin_x, cam_cin_y, cam_cin_z,
                  look_cin_x, look_cin_y, look_cin_z,
                  0.0f, 1.0f, 0.0f); 
    } else if (camara_panoramica) {
        gluLookAt(0.0f, 6.5f, 17.5f,
                  0.0f, 1.2f, -4.0f,
                  0.0f, 1.0f, 0.0f);
    } else {
        gluLookAt(duende_x, 3.0f, duende_z + 5.8f,
                  duende_x, 1.0f, duende_z - 4.0f,
                  0.0f, 1.0f, 0.0f);
    }

    float rad = angulo_villano * (3.14159265f / 180.0f);
    GLfloat dir_dinamica[] = {sinf(rad), -0.35f, cosf(rad)};

    glLightfv(GL_LIGHT0, GL_POSITION, luz_luna_pos);
    glLightfv(GL_LIGHT1, GL_POSITION, luz_villano_pos);
    glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, dir_dinamica);

    dibuja_escenario();
    dibuja_cono_luz();
    verificar_colisiones_objetos();
    dibuja_objetos();
    dibuja_duende();
    dibuja_pumpkinhead();
    dibuja_hud();

    glutPostRedisplay();
    glutSwapBuffers();
}


//Reshape
void reshape(int w, int h)
{
    if(h == 0) h = 1;

    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    //camara frustum 
    gluPerspective(45.0f, aspect, 1.0f, 60.0f);

    glMatrixMode(GL_MODELVIEW);
}


// Teclado
void keyboard(unsigned char key, int x, int y)
{

    if (menu_principal) {
        if(key == '1') {
            menu_principal = 0;
            entrada_cinematica = 1;
            tiempo_entrada = 0.0f;
        } else if (key == 2 || key == 13) {
            menu_principal = 0;
            iniciar_juego_cinematica();
        } else if (key == 'q' || key == 'Q' || key == 27) {
            exit(0);
        }
        glutPostRedisplay();
        return;
    }
    if (key == 'p' || key == 'P') {
        juego_pausado = !juego_pausado;
        glutPostRedisplay();
        return;
    }
    if (juego_pausado && key != 'q' && key != 'Q' && key != 27) {
        return;
    }

    if (entrada_cinematica) {
        if (key == 13) {
            iniciar_juego_cinematica();
            glutPostRedisplay();
        } else if (key == 'q' || key == 'Q' || key == 27) {
            exit (0);
        }
        return;
    }
    if (salida_cinematica) {
        if (key == 'q' || key == 'Q' || key == 27) exit(0);
        return;
    }

    if (juego_terminado && key != 'r' && key != 'R' && key != 'q' && key != 'Q' && key != 27) {
        return;
    }

    switch(key) {

        case 'w':
        case 'W':
            if (duende_z > -13.5f) {
                duende_z -= duende_agachado ? 0.08f : 0.16f;
                duende_rot_y = 180.0f;
                paso_animado += 0.45f;
            }
            break;

        case 's':
        case 'S':
            if (duende_z < 16.5f) {
                duende_z += duende_agachado ? 0.08f : 0.16f;
                duende_rot_y = 0.0f;
                paso_animado += 0.45f;
            }
            break;

        case 'a':
        case 'A':
            if (duende_x > -16.5f) {
                duende_x -= duende_agachado ? 0.08f : 0.16f;
                duende_rot_y = -90.0f;
                paso_animado += 0.45f;
            }
            break;
        
        case 'd':
        case 'D':
            if (duende_x < 16.5f) {
                duende_x += duende_agachado ? 0.08f : 0.16f;
                duende_rot_y = 90.0f;
                paso_animado += 0.45f;
            }
            break;

        case 'c':
        case 'C':
        case 32:
            duende_agachado = 1;
            break;

        case 'v':
        case 'V':
            camara_panoramica = !camara_panoramica;
            break;

        case '1':
            ir_expresion(restaurar_base);
            printf("Estado: Rostro serio / Neutral\n");
            break;

        case '2':
            ir_expresion(rostro_feliz);
            printf("Frame 1: Feliz\n");
            break;

        case '3':
            ir_expresion(rostro_enojado);
            printf("Frame 2: Enojado\n");
            break;

        case '4':
            ir_expresion(rostro_triste);
            printf("Frame 3: Triste\n");
            break;

        case 'x':
            tras_x += 0.05f;
            break;

        case 'X':
            tras_x -= 0.05f;
            break;

        case 'y':
            tras_y += 0.05f;
            break;

        case 'Y':
            tras_y -= 0.05f;
            break;

        //mover el rostro hacia adelante y atras
        case 'z':
            tras_z += 0.05f;
            break;

        case 'Z':
            tras_z -= 0.05f;
            break;

        //cambiar entre modo alambrico y solido
        case 'm':
        case 'M':
            modo_alambrico = !modo_alambrico;
            printf("Modo: %s\n", modo_alambrico ? "Alambrico" : "Solido texturizado");
            break;

        case '+':
            zoom += 0.1f;
            break;

        case '-':
            zoom -= 0.1f;

            if (zoom < 0.1f)
                 zoom = 0.1f;
            break;

        case 'q':
        case 'Q':
        case 27:
            exit(0);
            break;

        case 'r':
        case 'R':
            rot_x = 0.0;
            rot_y = 0.0;
            tras_x = 0.0f;
            tras_y = 0.0f;
            tras_z = 0.0f; //reiniciar profundidad
            zoom = 1.0f;
            modo_alambrico = 0;

            duende_x = 0.0f;
            duende_z = 8.5f;
            duende_rot_y = 180.0f;
            duende_agachado = 0;
            regalos_en_mano = 0;
            regalos_entregados = 0;
            bolas_nieve = 0;
            tiempo_restante = 90.0f;
            juego_terminado = 0;
            gano_juego = 0;
            villano_aturdido = 0.0f;
            sentido_villano = 1;
            angulo_villano = -45.0f;
            salida_cinematica = 0;
            tiempo_salida = 0.0f;
            ir_expresion(restaurar_base);
            inicializar_objetos();
            printf("Vista reiniciada\n");
            break;

        case 'f':
        case 'F':
            if (bolas_nieve > 0 && villano_aturdido <= 0.0f && !juego_terminado) {
                bolas_nieve--;
                villano_aturdido = 4.0f;
                ir_expresion(rostro_triste);
                printf("Bola de nieve lanzada! PumpkinHead esta aturdido (Bolas restantes: %d)\n", bolas_nieve);
            }
            break;
    }

    glutPostRedisplay();
}

void keyboardUp(unsigned char key, int x, int y)
{
    if (key== 'c' || key == 'C' || key == 32) {
        duende_agachado = 0;
        glutPostRedisplay();
    }
}


//Se imprime el inv de nodos

void imprimir_nodos(void)
{
    printf("\n Lista de nodos del Rostro \n");

    for(int i = 0; i < Total_Puntos; i++)
        printf("ID:%2d | %-24s | X:%7.3f | Y:%7.3f\n",
               rostro[i].id, rostro[i].nombre,
               rostro[i].xBase, rostro[i].yBase);

    printf("\nTotal de nodos: %d\n", Total_Puntos);
    printf("Total de aristas: %d\n", (int)Total_Aristas);

    //lista de controles
    printf("\nCONTROLES:\n");
    printf("1 = Rostro serio / Neutral\n");
    printf("2 = Feliz\n");
    printf("3 = Enojado\n");
    printf("4 = Triste\n");
    printf("Flechas = Rotar el rostro\n");
    printf("x / X = Mover izquierda / derecha\n");
    printf("y / Y = Mover arriba / abajo\n");
    printf("z / Z = Mover adelante / atras\n");
    printf("+ = Aumenta el rostro\n");
    printf("- = Disminuye el rostro\n");
    printf("M = Alternar alambrico / solido \n");
    printf("R = Reiniciar vista\n");
    printf("ESC o Q = Salir\n\n");
}


// Configuracion OpenGL
void init(void)
{
    //Fondo nocturno 
    glClearColor(0.04f, 0.06f, 0.14f, 1.0f);

    //z buffer
    glEnable(GL_DEPTH_TEST);

    //sombreado
    glShadeModel(GL_SMOOTH);

    //iluminacion
    glEnable(GL_LIGHTING);

    //Luz 0: Luna fria
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz_luna_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz_luna_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz_luna_specular);

    //Luz 1: Reflector calido apunta hacia PumpkinHead
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_AMBIENT, luz_villano_ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luz_villano_diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luz_villano_specular);
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 45.0f);
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 2.0f);

    //se iluminan las dos caras 
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    glEnable(GL_NORMALIZE);
    cargar_textura();
    cargar_texturas_entorno();

    srand((unsigned int)time(NULL));
    inicializar_objetos();

}

// Main

int main(int argc, char **argv)
{
    init_rostro();
    asignar_z();
    imprimir_nodos();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Rostro");
    glutFullScreen();

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);

    glutTimerFunc(16, actualizar_expresion, 0);
    glutTimerFunc(50, actualizar_juego, 0);

    glutMainLoop();

    return 0;
}

void specialKeys(int key, int x, int y)
{
    if(key == GLUT_KEY_RIGHT)
        rot_y += 5.0;

    else if(key == GLUT_KEY_LEFT)
        rot_y -= 5.0;

    else if(key == GLUT_KEY_UP)
        rot_x += 5.0;

    else if(key == GLUT_KEY_DOWN)
        rot_x -= 5.0;

    glutPostRedisplay();
}
