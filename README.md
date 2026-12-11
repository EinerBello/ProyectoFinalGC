# PumpkinHead: El Rescate Navideño

Proyecto final de la experiencia educativa Graficacion por Computadora, desarrollado en lenguaje C con OpenGL, FreeGLUT y GLU.

## Descripcion General
Durante Nochebuena en el Polo Norte, *PumpkinHead* ha robado los 5 regalos navideños y vigila el valle con su reflector naranja. El jugador controla a un duende en tercera persona que tiene 90 segundos para rescatar los 5 regalos y llevarlos al trineo rojo, ocultandose detras de los monticulos de nieve o aturdiendo al villano con bolas de nieve.

## Estructura del Repositorio
- `src/GC_RostroFase2_MoraBelloEiner.c`: Codigo fuente completo en C / OpenGL.
- `bin/PumpkinHead.exe`: Ejecutable compilado para Windows.
- `bin/compilar.bat`: Script de compilacion.
- `doc/DoctoFinalGC_MBE.pdf`: Documentacion tecnica en formato APA.
- `assets/`: Recursos visuales y capturas del proyecto.

## Clonacion y Compilacion
Requiere GCC (MinGW) en Windows con `opengl32`, `glu32`, `freeglut` y `m`:

```bash
git clone https://github.com/EinerBello/ProyectoFinalGC.git
cd ProyectoFinalGC
gcc src/GC_RostroFase2_MoraBelloEiner.c -o bin/PumpkinHead.exe -lfreeglut -lopengl32 -lglu32 -lm
./bin/PumpkinHead.exe
```








## Controles principales
* 1/2 (en Menu): 1 inicia la cinematica de la historia
               : 2 entra directo a jugar
* ENTER: Salta la cinematica
* P : Pausa o reanuda la cinematica y el juego
* W,A,S,D: Mover el duende
* C : Agacharse (detras de monticulos de nieve)
* F: Lanzar bola de nieve recolectada (aturde al villano)
* V: Cambia entre camara en 3ra persona y vista panoramica
* M : alterna entre solido y malla alambrica
* 1,2,3,4 (en juego): Cambia la expresion facial
* R / ESC : Reinicia partida /salir


## Autor
-Alumno: Einer Ramon Mora Bello
-Docente: Yuliana Berumen Diaz