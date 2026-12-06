# Hands-on 4 · Transformaciones 3D y cinemática

En esta práctica uso C++ y raylib para mostrar cómo cambia una figura en el espacio y cómo se puede describir su movimiento con el tiempo. Organicé el proyecto en dos programas interactivos de tres escenas cada uno.

## Transformaciones

En la **traslación**, muevo un cubo aplicando el mismo desplazamiento a todos sus puntos. En la **rotación**, hago girar un prisma alrededor del eje Y y uso una esfera para seguir un punto que mantiene su distancia al eje. En el **escalamiento**, cambio el ancho, la altura y la profundidad de una pirámide con el centro de la base como pivote.

[Ver el código](Transformaciones/main.cpp) · [Traslación](Transformaciones/lectures/01-traslacion.pdf) · [Rotación](Transformaciones/lectures/02-rotacion.pdf) · [Escalamiento](Transformaciones/lectures/03-escalamiento.pdf)

## Cinemática

Uso `std::fmod` para calcular cuánto tiempo ha transcurrido dentro de cada ciclo. En el movimiento **lineal**, aplico un easing cúbico para que la esfera acelere y frene mientras sigue una recta. En el **oscilatorio**, uso un easing senoidal para que el cubo vaya más rápido al pasar por el punto de equilibrio. En el **orbital**, mantengo fijos el radio y la rapidez. La flecha de la escena muestra cómo cambia la dirección de la velocidad.

[Ver el código](Cinemática/main.cpp) · [Lineal](Cinemática/lectures/01-lineal.pdf) · [Oscilatorio](Cinemática/lectures/02-oscilatorio.pdf) · [Orbital](Cinemática/lectures/03-orbital.pdf)

## Cómo compilar y ejecutar

Se necesita un compilador con soporte para C++17 y CMake 3.20 o posterior. En macOS, puedes instalar CMake y raylib con Homebrew.

```sh
brew install cmake raylib
```

Desde la carpeta del repositorio, ejecuta estos comandos para compilar los dos programas.

```sh
cmake -S . -B build
cmake --build build --parallel
```

Abre el programa que quieras explorar.

```sh
./build/transformaciones
./build/cinematica
```

En Debian o Ubuntu, si raylib se va a compilar desde el proyecto, hacen falta Git y las bibliotecas de desarrollo de X11 y OpenGL (`libx11-dev`, `libxrandr-dev`, `libxinerama-dev`, `libxcursor-dev`, `libxi-dev` y `libgl1-mesa-dev`). CMake descarga raylib 5.5 si no encuentra una instalación compatible.

## Controles

| Acción | Control |
| --- | --- |
| Cambiar de escena | **1**, **2**, **3** o clic en una pestaña |
| Pausar o reanudar | **Espacio** |
| Reiniciar el tiempo de la escena | **R** |
| Girar la cámara | **Flechas** o arrastrar con el botón derecho sobre la escena |
| Acercar o alejar | Rueda del ratón sobre la escena |
| Restablecer la cámara | **C** |
| Cerrar | **Esc** |
