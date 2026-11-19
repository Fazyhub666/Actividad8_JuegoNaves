#  Juego de Naves – Actividad 8

Proyecto desarrollado en **C++** para la materia Laboratorio de Programación, correspondiente a la Actividad 8: Programación Orientada a Objetos (POO).

El programa consiste en un juego de combate espacial en consola donde el jugador controla una nave, esquiva asteroides y dispara para destruirlos. Se aplican conceptos de clases, objetos, atributos privados, métodos públicos y constructores.

##  Características

- Control de una nave espacial mediante el teclado.
- Movimiento de asteroides.
- Sistema de disparos.
- Detección de colisiones entre la nave, las balas y los asteroides.
- Sistema de vidas.
- Identificación del piloto mediante nombre y apellido.
- **Sistema de puntuación:** se obtienen 10 puntos por cada asteroide destruido.

##  Controles

| Tecla | Acción |
|---|---|
| W | Mover hacia arriba |
| A | Mover hacia la izquierda |
| S | Mover hacia abajo |
| D | Mover hacia la derecha |
| ESPACIO | Disparar |

##  Tecnologías utilizadas

- C++
- Visual Studio Code
- MinGW-w64 / GCC
- Bibliotecas estándar de C++ y bibliotecas de Windows (`windows.h` y `conio.h`).

##  Requisitos

- Windows.
- Compilador MinGW-w64 instalado y agregado al PATH.
- Visual Studio Code (opcional, recomendado para editar el código).

##  Instalación y ejecución

1. Clonar el repositorio:

```bash
git clone https://github.com/Fazyhub666/Actividad8_JuegoNaves.git
```

2. Ingresar a la carpeta del proyecto:

```bash
cd juegodenaves
```

3. Compilar el código:

```bash
g++ src/main.cpp -o JuegoNaves.exe
```

4. Ejecutar el juego:

```powershell
.\JuegoNaves.exe
```

##  Estructura del repositorio

```text
juegodenaves/
├── .gitignore
├── LICENSE
├── README.md
├── docs/
│   ├── InformeEEST1_LPR2026_ACT08_G03_v1.0.0.pdf
│   ├── CHANGELOG.md
│   └── manuales/
│       ├── manual_programador_v1.0.0.pdf
│       └── manual_usuario_v1.0.0.pdf
├── src/
│   └── main.cpp
└── capturas/
    └── combate_consola.png
```

##  Capturas del proyecto

La carpeta `capturas/` contiene evidencias de la ejecución del juego, incluyendo la pantalla de combate y el HUD con el nombre del piloto, las vidas y la puntuación.

##  Documentación

La documentación del proyecto se encuentra en la carpeta `docs/`:

- **Informe APA v7:** explica el desarrollo de la actividad y responde el cuestionario técnico.
- **CHANGELOG:** registra los cambios realizados en el proyecto.
- **Manual de usuario:** explica cómo jugar y utilizar los controles.
- **Manual de programador:** describe la estructura del código y su funcionamiento.

##  Autor

**Estudiante:** [Benjamin Hlynczuk]  
**Curso:** 5°3  
**Materia:** Laboratorio de Programación  
**Actividad:** 8 – Programación Orientada a Objetos en C++

## 📌 Versión

**2.0.0** – Primera versión del juego con sistema de puntuación.