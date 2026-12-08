#include <raylib.h>
#include "rcamera.h"
#define MAX_COLUMNS 20

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Teste Raylib 3D");
    int cameraMode = CAMERA_FIRST_PERSON;
    
    float heights[MAX_COLUMNS] = { 0 };
    Vector3 positions[MAX_COLUMNS] = { 0 };
    Color colors[MAX_COLUMNS] = { 0 };

    for (int i = 0; i < MAX_COLUMNS; i++)
    {
        heights[i] = (float)GetRandomValue(1, 12);
        positions[i] = (Vector3){ (float)GetRandomValue(-15, 15), heights[i]/2.0f, (float)GetRandomValue(-15, 15) };
        colors[i] = (Color){ (unsigned char)GetRandomValue(20, 255), (unsigned char)GetRandomValue(10, 55), 30, 255 };
    }

    

    Camera3D camera = {0};
    camera.position = (Vector3){ 0.0f, 1.0f, 10.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    cameraMode = CAMERA_FIRST_PERSON;

    float playerHeight = 2.0f;      // Altura dos olhos do jogador (nível do chão)
    float velocityY = 0.0f;         // Velocidade vertical atual
    float gravity = -25.0f;         // Força da gravidade (negativa para puxar para baixo)
    float jumpForce = 10.0f;        // Impulso inicial do pulo
    bool isGrounded = true;         // Verifica se está tocando o chão

    Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };

    DisableCursor();
    SetTargetFPS(100);
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        
        UpdateCamera(&camera, cameraMode);
        if (IsKeyDown(KEY_SPACE) && isGrounded) {
            velocityY = jumpForce;
            isGrounded = false;
        }

        if(!isGrounded){
            velocityY += gravity * deltaTime;
            float deltaY = velocityY * deltaTime;

            camera.position.y += deltaY;
            camera.target.y += deltaY;
        }

        if (camera.position.y <= playerHeight) {
            float diff = playerHeight - camera.position.y;
            camera.position.y = playerHeight;
            camera.target.y += diff; // Ajusta o alvo exatamente na mesma proporção
            
            velocityY = 0.0f;
            isGrounded = true;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera);
                DrawPlane((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector2){ 32.0f, 32.0f }, LIGHTGRAY); // Draw ground
                DrawCube((Vector3){ -16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, BLUE);     // Draw a blue wall
                DrawCube((Vector3){ 16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, LIME);      // Draw a green wall
                DrawCube((Vector3){ 0.0f, 2.5f, 16.0f }, 32.0f, 5.0f, 1.0f, GOLD);    
                
                for (int i = 0; i < MAX_COLUMNS; i++)
                {
                    DrawCube(positions[i], 2.0f, heights[i], 2.0f, colors[i]);
                    DrawCubeWires(positions[i], 2.0f, heights[i], 2.0f, MAROON);
                }
                
                DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
                DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, GREEN);
                DrawGrid(10, 1.0f);
            EndMode3D();
            
            
            DrawText("Raylib funcionando!", 190, 200, 20, DARKGRAY);
            DrawText(TextFormat("Camera position X: %i", (int)camera.position.x), 5, screenHeight-60, 20, BLACK);
            DrawText(TextFormat("Camera position Y: %i", (int)camera.position.y), 5, screenHeight-40, 20, BLACK);
            DrawText(TextFormat("Camera position Z: %i", (int)camera.position.z), 5, screenHeight-20, 20, BLACK);
            DrawText(TextFormat("Camera mode Z: %i", (int)cameraMode), 5, screenHeight-80, 20, BLACK); 
            DrawRectangle(40,60, 20, 10, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
