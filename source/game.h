#pragma once
#include <vector>
#include "raylib.h"
#include "Player.h"
#include "Proyectiles.h"
#include "Enemigo.h"

class Game {

public:
    Game();        
    void Run();
private:

    int screenWidth;
    int screenHeight;
    bool gameOver;
    int puntaje;
    int vidas;
    float tiempoDisparo;
    float intervaloDisparo;
    float tiempoSpawn;
    float intervaloSpawn;
    Player player;
    Texture2D fondo;
    std::vector<Projectiles> balas;
    std::vector<Enemigo> enemigos;
};

