#include "../escena.h"

using namespace tutorial;

namespace {

constexpr std::array<Ficha, 3> Fichas{{
    {"Lineal",
     {"La esfera se desplaza en línea", "recta entre A y B. Acelera al salir", "y frena antes de llegar."},
     "p(t) = A + (B - A) e(u)",
     {"e(u) = u^2 (3 - 2u)", "T = 6 s por ida y vuelta", "Rapidez variable por easing"},
     Menta},
    {"Oscilatorio",
     {"El cubo oscila entre dos límites.", "Su rapidez es máxima al pasar", "por el punto de equilibrio."},
     "x(t) = -A cos(2 pi f)",
     {"f = fase de un ciclo, entre 0 y 1", "A = 2.7 unidades de amplitud", "T = 4 s por ciclo"},
     Dorado},
    {"Orbital",
     {"La esfera recorre un círculo.", "El radio y la rapidez son fijos.", "El vector velocidad es tangente."},
     "theta = 2 pi f",
     {"f = fase de un ciclo, entre 0 y 1", "r = 2.6 unidades de radio", "T = 7 s por vuelta"},
     Celeste},
}};

float FaseDelCiclo(double t, double periodo) {
    return static_cast<float>(std::fmod(t, periodo) / periodo);
}

float IdaYVuelta(float fase) {
    return 1.0f - std::abs(2.0f * fase - 1.0f);
}

float EasingCubico(float u) {
    return u * u * (3.0f - 2.0f * u);
}

float EasingSenoidal(float u) {
    return 0.5f * (1.0f - std::cos(PI * u));
}

void DibujarLineal(double t, Color color, char* lectura, std::size_t capacidad) {
    constexpr double periodo = 6.0;
    const Vector3 inicio{-3.6f, 0.72f, -0.5f};
    const Vector3 fin{3.6f, 0.72f, -0.5f};
    const float fase = FaseDelCiclo(t, periodo);
    const float u = IdaYVuelta(fase);
    const Vector3 posicion = Vector3Lerp(inicio, fin, EasingCubico(u));
    const float duDt = (fase < 0.5f ? 2.0f : -2.0f) / static_cast<float>(periodo);
    const float dxDt = (fin.x - inicio.x) * 6.0f * u * (1.0f - u) * duDt;

    DrawCylinderEx(inicio, fin, 0.025f, 0.025f, 8, Trazo);
    DrawSphere(inicio, 0.13f, Texto);
    DrawSphere(fin, 0.13f, Texto);
    DrawLine3D({inicio.x, 0, inicio.z}, inicio, Trazo);
    DrawLine3D({fin.x, 0, fin.z}, fin, Trazo);
    DrawSphere(posicion, 0.46f, color);
    DrawSphereWires(posicion, 0.465f, 8, 12, ColorBrightness(color, -0.26f));
    const Vector3 base = Vector3Add(posicion, {0, 0.64f, 0});
    Flecha(base, Vector3Add(base, {dxDt * 0.37f, 0, 0}), Dorado);
    std::snprintf(lectura, capacidad, "x = %.2f   |   vx = %+.2f u/s", posicion.x, dxDt);
}

void DibujarOscilatorio(double t, Color color, char* lectura, std::size_t capacidad) {
    constexpr double periodo = 4.0;
    constexpr float amplitud = 2.7f;
    const float fase = FaseDelCiclo(t, periodo);
    const float u = IdaYVuelta(fase);
    const float x = Lerp(-amplitud, amplitud, EasingSenoidal(u));
    const float omega = Tau / static_cast<float>(periodo);
    const float dxDt = amplitud * omega * std::sin(Tau * fase);

    const Vector3 centro{0, 0.75f, -0.65f};
    const Vector3 posicion = Vector3Add(centro, {x, 0, 0});
    const Vector3 minimo = Vector3Add(centro, {-amplitud, 0, 0});
    const Vector3 maximo = Vector3Add(centro, {amplitud, 0, 0});
    DrawCylinderEx(minimo, maximo, 0.026f, 0.026f, 8, Trazo);
    DrawCylinder({minimo.x, 0.48f, centro.z}, 0.085f, 0.085f, 0.96f, 12, Trazo);
    DrawCylinder({maximo.x, 0.48f, centro.z}, 0.085f, 0.085f, 0.96f, 12, Trazo);
    DrawLine3D({0, 0.025f, centro.z}, {0, 0.95f, centro.z}, Texto);
    DrawCube(posicion, 0.85f, 0.85f, 0.85f, color);
    DrawCubeWires(posicion, 0.86f, 0.86f, 0.86f, Fondo);
    const Vector3 base = Vector3Add(posicion, {0, 0.65f, 0});
    Flecha(base, Vector3Add(base, {dxDt * 0.34f, 0, 0}), Menta);
    std::snprintf(lectura, capacidad, "x = %.2f   |   vx = %+.2f u/s", x, dxDt);
}

void DibujarOrbital(double t, Color color, char* lectura, std::size_t capacidad) {
    constexpr double periodo = 7.0;
    constexpr float radio = 2.6f;
    const Vector3 centro{0, 1.02f, 0};
    const float fase = FaseDelCiclo(t, periodo);
    const float theta = Tau * fase;
    const Vector3 posicion{centro.x + radio * std::cos(theta),
                           centro.y,
                           centro.z + radio * std::sin(theta)};
    const float omega = Tau / static_cast<float>(periodo);
    const Vector3 velocidad{-radio * omega * std::sin(theta), 0, radio * omega * std::cos(theta)};

    Circulo(centro, radio, color);
    DrawSphere(centro, 0.61f, Dorado);
    DrawSphereWires(centro, 0.616f, 8, 12, ColorBrightness(Dorado, -0.25f));
    DrawSphere(posicion, 0.35f, color);
    DrawLine3D(centro, posicion, Texto);
    const Vector3 base = Vector3Add(posicion, {0, 0.47f, 0});
    Flecha(base, Vector3Add(base, Vector3Scale(velocidad, 0.64f)), Menta);
    std::snprintf(lectura, capacidad, "theta = %.0f grados  |  %.2f u/s",
                  theta * RAD2DEG, Vector3Length(velocidad));
}

}  // namespace

int main() {
    const std::array dibujos{DibujarLineal, DibujarOscilatorio, DibujarOrbital};
    return Ejecutar("Cinemática 3D", Fichas, [&](int escena, double t, Color color, char* lectura, std::size_t n) {
        dibujos[escena](t, color, lectura, n);
    });
}
