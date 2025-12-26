#include "Player.h"
#include "raymath.h"

Player::Player() {
    ancho = 1050;
    alto = 900;
    position = { ancho / 13.0f, alto - 30.0f };
    angulo = 45;
    poder = 400;
    textura = { 0 };
    escala = 0.25f;
}

Player::~Player() {
    
}

void Player::cargadetextura() {
    textura = LoadTexture("assets/cañon.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
}

void Player::Update() {
    if (IsKeyDown(KEY_UP)) {
        angulo += 1;
    }
    if (IsKeyDown(KEY_DOWN)) {
        angulo -= 1;
    }

    if (IsKeyDown(KEY_RIGHT)) {
        poder += 5;
    }
    if (IsKeyDown(KEY_LEFT)) {
        poder -= 5;
    }

    // límites lógicos
    angulo = Clamp(angulo, 5.0f, 80.0f);
    poder = Clamp(poder, 100.0f, 800.0f);

}

void Player::Draw() {

    float ancho = textura.width * escala;
    float alto = textura.height * escala;

    DrawTextureEx(textura,{ position.x - ancho / 2,position.y - alto }, 0.0f, escala, WHITE);
    DrawCircleV(position, 5, RED);

    // MOSTRAR TRAYECTORIA SOLO AL APUNTAR
    if (IsKeyDown(KEY_LEFT_SHIFT)) {
        DrawTrayectoria();
    }

}
void Player::DrawTrayectoria() {

    Vector2 pos = GetPuntoDisparo();

    float rad = angulo * DEG2RAD;

    Vector2 vel;
    vel.x = cosf(rad) * poder;
    vel.y = -sinf(rad) * poder;

    float gravedad = 500.0f;
    float dt = 0.1f;

    for (int i = 0; i < 25; i++) {

        vel.y += gravedad * dt;
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

        DrawCircleV(pos, 3, DARKGRAY);

        if (pos.y > GetScreenHeight() ||
            pos.x > GetScreenWidth() ||
            pos.x < 0)
            break;
    }
}
//funcion que devuelve el punto de disparo del cañon    
Vector2 Player::GetPuntoDisparo() {

    float rad = angulo * DEG2RAD;

    float altoSprite = textura.height * escala;
    float largoCanion = altoSprite * 0.6f;

    Vector2 punto;
    Vector2 base;
    base.x = position.x;
    base.y = position.y - altoSprite / 2.0f;

    punto.x = base.x + cosf(rad) * largoCanion;
    punto.y = base.y - sinf(rad) * largoCanion;

    return punto;
}