#pragma once

#include "raylib.h"
#include "raymath.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <filesystem>

namespace tutorial {

inline constexpr Color Fondo{13, 19, 33, 255};
inline constexpr Color Panel{21, 30, 49, 255};
inline constexpr Color Borde{47, 63, 91, 255};
inline constexpr Color Texto{241, 246, 253, 255};
inline constexpr Color Suave{171, 189, 213, 255};
inline constexpr Color Celeste{117, 202, 250, 255};
inline constexpr Color Menta{88, 227, 179, 255};
inline constexpr Color Dorado{255, 198, 108, 255};
inline constexpr Color Coral{250, 128, 132, 255};
inline constexpr Color Trazo{93, 120, 153, 255};
inline constexpr float Tau = 2.0f * PI;

struct Ficha {
    const char* titulo;
    std::array<const char*, 3> descripcion;
    const char* formula;
    std::array<const char*, 3> variables;
    Color color;
};

inline Font Regular{};
inline Font Negrita{};

inline Font CargarFuente(const char* nombre) {
    std::array<int, 224> caracteres{};
    for (std::size_t i = 0; i < caracteres.size(); ++i) caracteres[i] = static_cast<int>(i) + 32;
    const auto ruta = std::filesystem::path(GetApplicationDirectory()) / "recursos" / nombre;
    const Font fuente = LoadFontEx(ruta.string().c_str(), 48, caracteres.data(), caracteres.size());
    SetTextureFilter(fuente.texture, TEXTURE_FILTER_BILINEAR);
    return fuente;
}

inline void TextoEn(const char* texto, float x, float y, float tam, Color color = Texto) {
    DrawTextEx(tam >= 21 ? Negrita : Regular, texto, {x, y}, tam, 0.2f, color);
}

inline void EtiquetaDerecha(const char* texto, float x, float y, float tam, Color color) {
    TextoEn(texto, x - MeasureTextEx(Regular, texto, tam, 0.2f).x, y, tam, color);
}

inline void Tablero() {
    const Color rejilla{48, 64, 88, 255};
    for (int i = -6; i <= 6; ++i) {
        const float p = static_cast<float>(i);
        DrawLine3D({p, 0, -6}, {p, 0, 6}, rejilla);
        DrawLine3D({-6, 0, p}, {6, 0, p}, rejilla);
    }
    DrawLine3D({0, 0.025f, 0}, {5.9f, 0.025f, 0}, Coral);
    DrawLine3D({0, 0.025f, 0}, {0, 3.0f, 0}, Menta);
    DrawLine3D({0, 0.025f, 0}, {0, 0.025f, 5.9f}, Celeste);
}

inline void Flecha(Vector3 origen, Vector3 punta, Color color) {
    const Vector3 delta = Vector3Subtract(punta, origen);
    const float largo = Vector3Length(delta);
    if (largo < 0.04f) return;
    const Vector3 cuello = Vector3Add(origen, Vector3Scale(delta, 1.0f - std::min(0.32f, 0.28f / largo)));
    DrawCylinderEx(origen, cuello, 0.023f, 0.023f, 8, color);
    DrawCylinderEx(cuello, punta, 0.105f, 0.0f, 10, color);
}

inline void Circulo(Vector3 centro, float radio, Color color) {
    constexpr int segmentos = 90;
    Vector3 anterior = {centro.x + radio, centro.y, centro.z};
    for (int i = 1; i <= segmentos; ++i) {
        const float a = Tau * i / segmentos;
        const Vector3 punto = {centro.x + radio * std::cos(a), centro.y, centro.z + radio * std::sin(a)};
        DrawLine3D(anterior, punto, color);
        anterior = punto;
    }
}

class Visor {
public:
    void Actualizar(Rectangle lienzo, float dt) {
        if (IsKeyPressed(KEY_C)) *this = Visor{};
        const bool sobreEscena = CheckCollisionPointRec(GetMousePosition(), lienzo);
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) arrastrando = sobreEscena;
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) arrastrando = false;
        if (arrastrando) {
            const Vector2 delta = GetMouseDelta();
            azimut -= 0.009f * delta.x;
            elevacion += 0.009f * delta.y;
        }
        azimut += dt * (IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT));
        elevacion += dt * (IsKeyDown(KEY_UP) - IsKeyDown(KEY_DOWN));
        if (sobreEscena) distancia -= 0.7f * GetMouseWheelMove();

        elevacion = std::clamp(elevacion, 0.12f, 1.45f);
        distancia = std::clamp(distancia, 5.0f, 22.0f);
    }

    Camera3D Camara() const {
        const Vector3 objetivo{0.0f, 0.72f, 0.0f};
        const float horizontal = distancia * std::cos(elevacion);
        const Vector3 desplazamiento{horizontal * std::sin(azimut),
                                      distancia * std::sin(elevacion),
                                      horizontal * std::cos(azimut)};
        return {Vector3Add(objetivo, desplazamiento), objetivo, {0, 1, 0}, 43.0f, CAMERA_PERSPECTIVE};
    }

private:
    float azimut = 0.62f;
    float elevacion = 0.48f;
    float distancia = 12.0f;
    bool arrastrando = false;
};

template <typename Dibujar>
int Ejecutar(const char* titulo, const std::array<Ficha, 3>& fichas, Dibujar dibujar) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 768, titulo);
    if (!IsWindowReady()) return 1;
    SetWindowMinSize(960, 620);
    SetTargetFPS(60);
    Regular = CargarFuente("inter-regular.ttf");
    Negrita = CargarFuente("inter-bold.ttf");

    Visor visor;
    RenderTexture2D contenido{};
    double segundos = 0.0;
    bool pausa = false;
    int escena = 0;

    while (!WindowShouldClose()) {
        const float ancho = static_cast<float>(GetScreenWidth());
        const float alto = static_cast<float>(GetScreenHeight());
        const Rectangle lienzo{382, 176, ancho - 414, alto - 240};
        const float dt = GetFrameTime();

        int siguiente = escena;
        for (int i = 0; i < static_cast<int>(fichas.size()); ++i) {
            Rectangle pestaña{32.0f + 190.0f * i, 111, 179, 45};
            if (IsKeyPressed(KEY_ONE + i) ||
                (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), pestaña))) {
                siguiente = i;
            }
        }

        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (siguiente != escena || IsKeyPressed(KEY_R)) segundos = 0;
        else if (!pausa) segundos += dt;
        escena = siguiente;
        visor.Actualizar(lienzo, dt);

        const Ficha& ficha = fichas[escena];
        if (contenido.texture.width != static_cast<int>(lienzo.width) ||
            contenido.texture.height != static_cast<int>(lienzo.height)) {
            if (contenido.id != 0) UnloadRenderTexture(contenido);
            contenido = LoadRenderTexture(static_cast<int>(lienzo.width), static_cast<int>(lienzo.height));
        }

        char lectura[128]{};
        const Camera3D camara = visor.Camara();
        BeginTextureMode(contenido);
        ClearBackground({16, 25, 42, 255});
        BeginMode3D(camara);
        Tablero();
        dibujar(escena, segundos, ficha.color, lectura, sizeof(lectura));
        EndMode3D();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(Fondo);

        TextoEn("INTERACCIÓN HUMANO COMPUTADOR  /  HANDS-ON 4", 32, 23, 16, Suave);
        TextoEn(titulo, 32, 50, 47);

        for (int i = 0; i < static_cast<int>(fichas.size()); ++i) {
            const float x = 32.0f + 190.0f * i;
            const Rectangle pestaña{x, 111, 179, 45};
            const bool activa = i == escena;
            const Color linea = activa ? ficha.color : Borde;
            DrawRectangleRec(pestaña, Panel);
            DrawRectangleLinesEx(pestaña, 1, linea);
            DrawRectangle(static_cast<int>(x + 1), 112, 3, 43, linea);
            TextoEn(TextFormat("%d", i + 1), x + 13, 126, 16, activa ? ficha.color : Suave);
            TextoEn(fichas[i].titulo, x + 40, 123, 21, activa ? Texto : Suave);
        }

        const Rectangle lateral{32, lienzo.y, 332, lienzo.height};
        DrawRectangleRec(lateral, Panel);
        DrawRectangleLinesEx(lateral, 1, Borde);
        DrawRectangle(33, 177, 330, 3, ficha.color);
        TextoEn(ficha.titulo, 53, 200, 30, ficha.color);
        for (int i = 0; i < static_cast<int>(ficha.descripcion.size()); ++i) {
            TextoEn(ficha.descripcion[i], 53, 247 + 24 * i, 17, Texto);
        }

        DrawLine(53, 326, 342, 326, Borde);
        TextoEn("MODELO", 53, 344, 15, Suave);
        TextoEn(ficha.formula, 53, 370, 19, ficha.color);
        for (int i = 0; i < static_cast<int>(ficha.variables.size()); ++i) {
            TextoEn(ficha.variables[i], 53, 406 + 22 * i, 16, Suave);
        }

        DrawLine(53, 479, 342, 479, Borde);
        TextoEn("VALOR EN ESCENA", 53, 495, 15, Suave);
        TextoEn(lectura, 53, 523, 18, Texto);

        DrawTextureRec(contenido.texture, {0, 0, lienzo.width, -lienzo.height}, {lienzo.x, lienzo.y}, WHITE);
        DrawRectangleLinesEx(lienzo, 1, Borde);
        TextoEn("X", lienzo.x + 16, lienzo.y + 15, 16, Coral);
        TextoEn("Y", lienzo.x + 37, lienzo.y + 15, 16, Menta);
        TextoEn("Z", lienzo.x + 58, lienzo.y + 15, 16, Celeste);
        EtiquetaDerecha(TextFormat("%s  |  t = %.1f s", pausa ? "En pausa" : "En curso", segundos),
                        lienzo.x + lienzo.width - 16, lienzo.y + 15, 16, pausa ? Dorado : Suave);

        TextoEn("1-3  Escena     Espacio  Pausa     R  Reinicia",
                32, alto - 42, 16, Suave);
        EtiquetaDerecha("Flechas / clic derecho  Gira     Rueda  Zoom     C  Centra",
                        ancho - 32, alto - 42, 16, Suave);

        EndDrawing();
    }

    if (contenido.id != 0) UnloadRenderTexture(contenido);
    if (Regular.texture.id != GetFontDefault().texture.id) UnloadFont(Regular);
    if (Negrita.texture.id != GetFontDefault().texture.id) UnloadFont(Negrita);
    CloseWindow();
    return 0;
}

}  // namespace tutorial
