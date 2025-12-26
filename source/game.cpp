#include "Game.h"
#include <vector>
#include "raylib.h"
Game::Game() {
    screenWidth = 1050;
    screenHeight = 900;

    gameOver = false;

    puntaje = 0;
    vidas = 10;

    tiempoDisparo = 0.0f;
    intervaloDisparo = 0.4f;

    tiempoSpawn = 0.0f;
    intervaloSpawn = 2.0f;
}

void Game::Run() {

    InitWindow(screenWidth, screenHeight, "MAVI - Fisica");
    SetTargetFPS(60);

    // CARGA
    fondo = LoadTexture("assets/fondo2.png");
    SetTextureFilter(fondo, TEXTURE_FILTER_BILINEAR);

    player.cargadetextura();

    // BALAS
    for (int i = 0; i < 10; i++) {
        Projectiles p;
        p.cargatexturas("assets/bala1.png");
        balas.push_back(p);
    }

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        //  UPDATE
        if (!gameOver) {

            player.Update();

            // DISPARO
            tiempoDisparo += dt;
            if (IsKeyDown(KEY_SPACE) && tiempoDisparo >= intervaloDisparo) {
                for (size_t i = 0; i < balas.size(); i++) {
                    if (!balas[i].estaActivo()) {
                        Vector2 puntoDisparo = player.GetPuntoDisparo();
                        balas[i].lanzar(puntoDisparo, player.angulo, player.poder);
                        tiempoDisparo = 0.0f;
                        break;
                    }
                }
            }

            for (size_t i = 0; i < balas.size(); i++) balas[i].Update(dt);

            // ENEMIGOS
            tiempoSpawn += dt;
            if (tiempoSpawn >= intervaloSpawn) {
                Enemigo e;
                int tipo = GetRandomValue(0, 2);

                if (tipo == 0) { // horizontal
                    e.esRectangulo = false;
                    e.cargarTextura("assets/horizontal.png");
                    e.position = { 1050.0f, (float)GetRandomValue(100, 800) };
                    e.velocidad = { (float)-GetRandomValue(150, 300), 0 };
                    e.horizontal = true;
                }
                else if (tipo == 1) { // diagonal
                    e.esRectangulo = false;
                    e.cargarTextura("assets/cometa.png");
                    e.position = { 1050.0f, (float)GetRandomValue(100, 500) };
                    e.velocidad = { (float)-GetRandomValue(200, 300), (float)GetRandomValue(100, 200) };
                    e.horizontal = true;
                }
                else { // estrella → rectángulo
                    e.esRectangulo = true;
                    e.cargarTextura("assets/estrella.png");
                    e.position = { (float)GetRandomValue(100, 950), 0 };
                    e.velocidad = { 0, 0 };
                    e.horizontal = false;
                    e.rebotes = 0;
                }

                e.activo = true;
                enemigos.push_back(e);
                tiempoSpawn = 0.0f;
            }

            // ACTUALIZAR ENEMIGOS
            for (size_t i = 0; i < enemigos.size(); i++) {
                if (!enemigos[i].activo) continue;

                bool estabaActivo = enemigos[i].activo;
                enemigos[i].Update(dt);

                if (estabaActivo && !enemigos[i].activo) {
                    vidas--;
                    if (vidas <= 0) {
                        vidas = 0;
                        gameOver = true;
                        break;
                    }
                }
            }

            // COLISIONES
            for (size_t i = 0; i < balas.size(); i++) {
                if (!balas[i].estaActivo()) continue;

                for (size_t j = 0; j < enemigos.size(); j++) {
                    if (!enemigos[j].activo) continue;

                    bool colision = false;

                    if (enemigos[j].esRectangulo) {
                        Vector2 tamaño = { 40, 20 };
                        Rectangle rect = { enemigos[j].position.x - tamaño.x / 2,
                                           enemigos[j].position.y - tamaño.y / 2,
                                           tamaño.x, tamaño.y };
                        colision = CheckCollisionCircleRec(balas[i].position, 10, rect);
                    }
                    else {
                        colision = CheckCollisionCircles(balas[i].position, 10,
                            enemigos[j].position, 30);
                    }

                    if (colision) {
                        balas[i].Deactivate();
                        enemigos[j].activo = false;
                        puntaje += 10;
                    }
                }
            }
        }

        // DIBUJO
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawTexture(fondo, 0, 0, WHITE);

        player.Draw();

        Vector2 p = player.GetPuntoDisparo();
        DrawCircleV(p, 5, RED);

        for (size_t i = 0; i < balas.size(); i++) balas[i].Draw();
        for (size_t i = 0; i < enemigos.size(); i++) enemigos[i].Draw();

        // Panel de información
        DrawRectangle(15, 15, 250, 170, Fade(BLACK, 0.5f));
        DrawText(TextFormat("Puntaje: %d", puntaje), 20, 20, 20, WHITE);
        DrawText(TextFormat("Vidas: %d", vidas), 20, 45, 20, WHITE);
        DrawText(TextFormat("Angulo: %.1f", player.angulo), 20, 70, 20, WHITE);
        DrawText(TextFormat("Potencia: %.1f", player.poder), 20, 95, 20, WHITE);
        DrawText("Flechas: mover jugador y aumentar potencia", 20, 130, 20, WHITE);
        DrawText("Espacio: disparar", 20, 155, 20, WHITE);
        if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
            DrawText("Shift presionado: trayectoria visible", 20, 180, 20, WHITE);
        }

        // GAME OVER
        if (gameOver) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));
            DrawText("GAME OVER", screenWidth / 2 - MeasureText("GAME OVER", 60) / 2,
                screenHeight / 2 - 80, 60, RED);
            DrawText(TextFormat("Puntaje final: %d", puntaje),
                screenWidth / 2 - MeasureText("Puntaje final: 0000", 30) / 2,
                screenHeight / 2, 30, WHITE);
        }

        EndDrawing();
    }

    // Limpiar recursos
    UnloadTexture(fondo);
    CloseWindow();
}