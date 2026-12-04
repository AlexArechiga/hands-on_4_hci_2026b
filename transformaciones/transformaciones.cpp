#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main(void) {
    InitWindow(1024, 680, "Tutorial 1 - Transformaciones 3D");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.position = { 0.0f, 8.0f, 16.0f };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    int vista = 0; // 0: Todas las transformaciones, 1: Traslacion, 2: Rotacion, 3: Escalamiento
    Vector2 posicionOriginal = { -7.0f, 0.0f };
    float ladoInicial = 1.6f;
    float factorEscalaBase = 1.5f;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ZERO) || IsKeyPressed(KEY_R)) {
            vista = 0;
            cam.position = { 0.0f, 8.0f, 16.0f };
            cam.target = { 0.0f, 1.0f, 0.0f };
        }
        if (IsKeyPressed(KEY_ONE)) {
            vista = 1;
            cam.target = { -4.5f, 1.0f, 0.0f };
            cam.position = { -4.5f, 6.0f, 11.0f };
        }
        if (IsKeyPressed(KEY_TWO)) {
            vista = 2;
            cam.target = { 0.0f, 1.0f, 0.0f };
            cam.position = { 0.0f, 6.0f, 11.0f };
        }
        if (IsKeyPressed(KEY_THREE)) {
            vista = 3;
            cam.target = { 5.0f, 1.0f, 0.0f };
            cam.position = { 5.0f, 6.0f, 11.0f };
        }

        // Habilitacion de camara interactiva (clic derecho + mouse o WASD)
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            UpdateCamera(&cam, CAMERA_FREE);
        } else {
            float dt = GetFrameTime();
            if (IsKeyDown(KEY_W)) { cam.position.z -= 6.0f * dt; cam.target.z -= 6.0f * dt; }
            if (IsKeyDown(KEY_S)) { cam.position.z += 6.0f * dt; cam.target.z += 6.0f * dt; }
            if (IsKeyDown(KEY_A)) { cam.position.x -= 6.0f * dt; cam.target.x -= 6.0f * dt; }
            if (IsKeyDown(KEY_D)) { cam.position.x += 6.0f * dt; cam.target.x += 6.0f * dt; }
        }

        float tiempo = (float)GetTime();

        // 1. TRASLACION: P' = P + T (vaiven en X entre -5.0 y -1.0)
        float Tx = 2.0f + sinf(tiempo * 2.0f) * 2.0f;
        Vector3 posicionActual = { posicionOriginal.x + Tx, 1.0f, 0.0f };

        // 2. ROTACION: angulo oscilante entre -45 y +45 grados
        float angulo = sinf(tiempo * 2.0f) * 45.0f;

        // 3. ESCALAMIENTO: escalado estatico de referencia + escalado oscilante
        float ladoEscaladoEstatico = ladoInicial * factorEscalaBase;
        float escalaOsc = 1.2f + sinf(tiempo * 2.0f) * 0.5f;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);
            DrawGrid(16, 1.0f);

            // --- FIGURA 1: TRASLACION (Cubo original vs Cubo trasladado + Esfera guia) ---
            if (vista == 0 || vista == 1) {
                DrawCube(posicionActual, 1.6f, 1.6f, 1.6f, RED);
                DrawCubeWires(posicionActual, 1.6f, 1.6f, 1.6f, MAROON);
            }

            // --- FIGURA 2: ROTACION (Cilindro rotando en Y y cubo rotando en X) ---
            if (vista == 0 || vista == 2) {
                rlPushMatrix();
                    rlTranslatef(-1.0f, 1.2f, 0.0f);
                    rlRotatef(angulo, 1.0f, 0.0f, 0.0f);
                    DrawCube({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, LIME);
                    DrawCubeWires({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, DARKGREEN);
                rlPopMatrix();

                rlPushMatrix();
                    rlTranslatef(1.2f, 1.2f, 2.5f);
                    rlRotatef(angulo * 2.0f, 0.0f, 1.0f, 0.0f);
                    DrawCylinder({ 0.0f, 0.0f, 0.0f }, 0.8f, 0.8f, 2.0f, 16, GREEN);
                    DrawCylinderWires({ 0.0f, 0.0f, 0.0f }, 0.8f, 0.8f, 2.0f, 16, DARKGREEN);
                rlPopMatrix();
            }

            // --- FIGURA 3: ESCALAMIENTO (Referencia estatica + Esfera/Cubo escalando con rlScalef) ---
            if (vista == 0 || vista == 3) {
                rlPushMatrix();
                    rlTranslatef(5.5f, 1.2f, 0.0f);
                    rlScalef(escalaOsc, escalaOsc, escalaOsc);
                    DrawSphere({ 0.0f, 0.0f, 0.0f }, 1.0f, BLUE);
                    DrawSphereWires({ 0.0f, 0.0f, 0.0f }, 1.0f, 12, 12, DARKBLUE);
                rlPopMatrix();
            }

        EndMode3D();

        DrawText("[0/R] Todo  [1] Traslacion  [2] Rotacion  [3] Escalamiento | Clic der / WASD: Camara", 12, 12, 18, DARKGRAY);
        DrawText(TextFormat("Tx: %.2f | Angulo: %.1f deg | Escala osc: %.2f", Tx, angulo, escalaOsc), 12, 38, 18, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
