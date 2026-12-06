#include "../escena.h"
#include "rlgl.h"

using namespace tutorial;

namespace {

constexpr std::array<Ficha, 3> Fichas{{
    {"Traslación",
     {"Cada punto del cubo recibe", "el mismo desplazamiento.", "Su forma y orientación se conservan."},
     "p' = p + u d",
     {"d = (4.4, 0.8, 2.8) unidades", "u recorre el intervalo [0, 1]", "p representa el centro inicial"},
     Menta},
    {"Rotación",
     {"El prisma gira alrededor de Y.", "La esfera sigue un punto del prisma", "a distancia constante del eje."},
     "p' = c + RY(theta) q",
     {"c es el pivote fijo", "q es el punto local del prisma", "theta se indica en grados"},
     Dorado},
    {"Escalamiento",
     {"La pirámide cambia sus medidas", "en los tres ejes locales.", "El centro de su base queda fijo."},
     "p' = c + S q",
     {"S = diag(sx, sy, sz)", "sx y sy crecen, sz disminuye", "Los factores no tienen unidades"},
     Celeste},
}};

constexpr std::array<Vector3, 5> Piramide{{
    {-0.85f, 0, -0.85f}, {0.85f, 0, -0.85f}, {0.85f, 0, 0.85f}, {-0.85f, 0, 0.85f}, {0, 1.9f, 0},
}};

float Progreso(double segundos, double periodo) {
    const float fase = static_cast<float>(std::fmod(segundos, periodo) / periodo);
    return 1.0f - std::abs(2.0f * fase - 1.0f);
}

void DibujarTraslacion(double segundos, Color color, char* lectura, std::size_t capacidad) {
    const float u = Progreso(segundos, 6.0);
    const Vector3 origen{-2.6f, 0.72f, -1.65f};
    const Vector3 tramo{4.4f, 0.8f, 2.8f};
    const Vector3 delta = Vector3Scale(tramo, u);
    const Matrix traslacion = MatrixTranslate(delta.x, delta.y, delta.z);
    const Vector3 centro = Vector3Transform(origen, traslacion);

    const Vector3 destino = Vector3Add(origen, tramo);
    DrawCubeWires(origen, 1.26f, 1.26f, 1.26f, Trazo);
    DrawCubeWires(destino, 1.26f, 1.26f, 1.26f, Trazo);
    DrawLine3D(origen, destino, Trazo);
    Flecha(origen, centro, Dorado);
    DrawCube(centro, 1.26f, 1.26f, 1.26f, color);
    DrawCubeWires(centro, 1.27f, 1.27f, 1.27f, Fondo);
    DrawLine3D({centro.x, 0, centro.z}, centro, color);
    DrawCircle3D({centro.x, 0.02f, centro.z}, 0.22f, {1, 0, 0}, 90, color);
    std::snprintf(lectura, capacidad, "p' = (%.2f, %.2f, %.2f)", centro.x, centro.y, centro.z);
}

void DibujarRotacion(double segundos, Color color, char* lectura, std::size_t capacidad) {
    const Vector3 pivote{0, 1.05f, 0};
    const Vector3 puntoLocal{2.18f, 0, 0};
    const float grados = static_cast<float>(360.0 * std::fmod(segundos, 7.0) / 7.0);
    const float theta = grados * DEG2RAD;
    const Matrix rotacion = MatrixRotateY(theta);
    const Vector3 marcador = Vector3Add(pivote, Vector3Transform(puntoLocal, rotacion));

    Circulo(pivote, puntoLocal.x, Trazo);
    DrawLine3D({0, 0, 0}, {0, 3.0f, 0}, Menta);
    DrawSphere(pivote, 0.12f, Texto);
    DrawLine3D(pivote, marcador, Texto);
    rlPushMatrix();
    rlTranslatef(pivote.x, pivote.y, pivote.z);
    rlRotatef(grados, 0, 1, 0);
    DrawCube({0, 0, 0}, 3.72f, 0.58f, 0.9f, color);
    DrawCubeWires({0, 0, 0}, 3.73f, 0.59f, 0.91f, Fondo);
    rlPopMatrix();
    DrawSphere(marcador, 0.25f, Coral);
    std::snprintf(lectura, capacidad, "theta = %.1f grados", grados);
}

void ContornoPiramide(const std::array<Vector3, 5>& puntos, Color color) {
    for (int i = 0; i < 4; ++i) {
        DrawLine3D(puntos[i], puntos[(i + 1) % 4], color);
        DrawLine3D(puntos[i], puntos[4], color);
    }
}

void DibujarEscalamiento(double segundos, Color color, char* lectura, std::size_t capacidad) {
    const float u = Progreso(segundos, 6.0);
    const Vector3 pivote{0, 0.06f, 0};
    const Vector3 factores{1.0f + 0.8f * u, 1.0f + 0.45f * u, 1.0f - 0.40f * u};
    const Matrix escala = MatrixScale(factores.x, factores.y, factores.z);
    std::array<Vector3, 5> puntos{};
    std::array<Vector3, 5> originales{};
    for (std::size_t i = 0; i < Piramide.size(); ++i) {
        puntos[i] = Vector3Add(pivote, Vector3Transform(Piramide[i], escala));
        originales[i] = Vector3Add(pivote, Piramide[i]);
    }

    const std::array<Color, 4> caras{color, ColorBrightness(color, -0.17f),
                                      ColorBrightness(color, -0.32f), ColorBrightness(color, -0.08f)};
    DrawTriangle3D(puntos[0], puntos[1], puntos[2], caras[2]);
    DrawTriangle3D(puntos[0], puntos[2], puntos[3], caras[2]);
    for (int i = 0; i < 4; ++i) {
        DrawTriangle3D(puntos[i], puntos[4], puntos[(i + 1) % 4], caras[i]);
    }
    ContornoPiramide(puntos, Fondo);
    ContornoPiramide(originales, Texto);
    DrawSphere(pivote, 0.13f, Dorado);
    Flecha(originales[4], puntos[4], Dorado);
    std::snprintf(lectura, capacidad, "s = (%.2f, %.2f, %.2f)", factores.x, factores.y, factores.z);
}

}  // namespace

int main() {
    const std::array dibujos{DibujarTraslacion, DibujarRotacion, DibujarEscalamiento};
    return Ejecutar("Transformaciones 3D", Fichas, [&](int escena, double t, Color color, char* lectura, std::size_t n) {
        dibujos[escena](t, color, lectura, n);
    });
}
