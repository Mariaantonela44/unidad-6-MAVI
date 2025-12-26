#include "Proyectiles.h"
#include <cmath>

Projectiles::Projectiles() {
    position = { 0, 0 };
    velocidad = { 0, 0 };
    radiopelota = 5;
    textura = { 0 };
    activar = false;
}

Projectiles::~Projectiles() {
    
}


void Projectiles::cargatexturas(const char* ruta) {
    textura = LoadTexture(ruta);
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
}

// Lanzar el proyectil desde el Player
void Projectiles::lanzar(Vector2 start, float angle, float power) {
    position = start;

    float rad = angle * DEG2RAD;

    velocidad.x = cos(rad) * power;
    velocidad.y = -sin(rad) * power; 

    activar = true;
}


void Projectiles::Update(float deltatime) {
    if (!activar) return;

    velocidad.y += 500 * deltatime;

    position.x += velocidad.x * deltatime;
    position.y += velocidad.y * deltatime;

    if (position.x < -50 || position.x > 1100 || position.y < -50 || position.y > 950) {
        activar = false;
    }
}


void Projectiles::Draw() {
    if (!activar) return;

    if (textura.id != 0) {
        float escala = 0.1f;  
        DrawTextureEx(textura,{ position.x - (textura.width * escala) / 2.0f, position.y - (textura.height * escala) / 2.0f },0.0f,escala,WHITE);
    }
    else {
        DrawCircleV(position, radiopelota, BLUE);
    }
}


bool Projectiles::estaActivo() {
    return activar;
}

void Projectiles::Deactivate() {
    activar = false;
}

