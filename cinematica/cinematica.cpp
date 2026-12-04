#include "raylib.h"
#include <math.h>

int main(void) {
    InitWindow(1024, 680, "Tutorial 2 - Cinematica 3D");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.position = { 0.0f, 9.0f, 16.0f };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    int escena = 0; // 0: Todas, 1: Lineal (fmod), 2: Oscilatorio, 3: Orbital
    float t = 0.0f;
    Vector3 inicio = { 5.0f, 1.0f, -4.0f };
    Vector3 fin = { 5.0f, 1.0f, 6.0f };

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ZERO) || IsKeyPressed(KEY_R)) {
            escena = 0;
            t = 0.0f;
            cam.position = { 0.0f, 9.0f, 16.0f };
            cam.target = { 0.0f, 1.0f, 0.0f };
        }
        if (IsKeyPressed(KEY_ONE))   { escena = 1; t = 0.0f; }
        if (IsKeyPressed(KEY_TWO))   { escena = 2; t = 0.0f; }
        if (IsKeyPressed(KEY_THREE)) { escena = 3; t = 0.0f; }

        float dt = GetFrameTime();
        t += dt;

        // Camara interactiva
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            UpdateCamera(&cam, CAMERA_FREE);
        } else {
            if (IsKeyDown(KEY_W)) { cam.position.z -= 6.0f * dt; cam.target.z -= 6.0f * dt; }
            if (IsKeyDown(KEY_S)) { cam.position.z += 6.0f * dt; cam.target.z += 6.0f * dt; }
            if (IsKeyDown(KEY_A)) { cam.position.x -= 6.0f * dt; cam.target.x -= 6.0f * dt; }
            if (IsKeyDown(KEY_D)) { cam.position.x += 6.0f * dt; cam.target.x += 6.0f * dt; }
        }

        // 1. LINEAL con fmodf: ease(u) = u^2 * (3 - 2u)
        float uLineal = fmodf(t * 0.4f, 1.0f);
        float uEase = fmodf(t * 0.4f, 1.0f);
        float ease = uEase * uEase * (3.0f - 2.0f * uEase);
        Vector3 posEase = {
            inicio.x + (fin.x - inicio.x) * ease,
            inicio.y + (fin.y - inicio.y) * ease,
            inicio.z + (fin.z - inicio.z) * ease
        };

        // 2. OSCILATORIO (M.A.S. con seno, acotado con fmodf para ciclo de fase si se desea)
        float amplitud = 5.0f;
        float frecuencia = 2.5f;
        float faseCiclo = fmodf(t * frecuencia, 2.0f * PI);
        float posOscX = amplitud * sinf(faseCiclo);

        // 3. ORBITAL (Coordenadas polares -> cartesianas en plano XZ, angulo ciclico con fmodf)
        float radio = 4.0f;
        float velocidadAng = 2.0f;
        float angulo = fmodf(velocidadAng * t, 2.0f * PI);
        float orbX = cosf(angulo) * radio;
        float orbZ = sinf(angulo) * radio;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);
            DrawGrid(16, 1.0f);

            // 1: Lineal (Esfera verde lima)
            if (escena == 0 || escena == 1) {
                Vector3 posEaseOffset = { posEase.x, posEase.y + 1.2f, posEase.z };
                DrawSphere(posEaseOffset, 0.9f, LIME);
                DrawSphereWires(posEaseOffset, 0.9f, 12, 12, DARKGREEN);
            }

            // 2: Oscilatorio (Cubo morado sobre linea guia)
            if (escena == 0 || escena == 2) {
                DrawCube({ posOscX, 1.0f, 6.0f }, 1.5f, 1.5f, 1.5f, DARKPURPLE);
                DrawCubeWires({ posOscX, 1.0f, 6.0f }, 1.5f, 1.5f, 1.5f, PURPLE);
            }

            // 3: Orbital (Pivote central + Cilindro/Cubo orbitando)
            if (escena == 0 || escena == 3) {
                DrawSphereWires({ 0.0f, 1.0f, 0.0f }, 1.0f, 10, 10, GRAY);
                DrawCylinder({ orbX, 0.5f, orbZ }, 0.7f, 0.7f, 1.6f, 14, ORANGE);
                DrawCylinderWires({ orbX, 0.5f, orbZ }, 0.7f, 0.7f, 1.6f, 14, MAROON);
            }

        EndMode3D();

        DrawText("[0/R] Todas  [1] Lineal  [2] Oscilatorio  [3] Orbital | Clic der / WASD: Camara", 12, 12, 17, DARKGRAY);
        DrawText(TextFormat("t: %.2fs | uLineal: %.2f | ease: %.2f | angulo: %.2f rad", t, uLineal, ease, angulo), 12, 38, 17, DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
