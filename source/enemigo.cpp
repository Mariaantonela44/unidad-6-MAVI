#include "enemigo.h"

Enemigo::Enemigo() {
    position = { 0, 0 };
    velocidad = { 0, 0 };
    activo = false;
    textura = { 0 };
    escala = 0.2f;
    horizontal = false;
	rebotes = 0;    
	maxRebotes = 3; 
	esRectangulo = false;   
}

Enemigo::~Enemigo() {   
 
}

void Enemigo::cargarTextura(const char* ruta) {
    textura = LoadTexture(ruta);
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
}

void Enemigo::Update(float deltatime) {
    if (!activo) return;

    // GRAVEDAD SOLO PARA VERTICALES
    if (!horizontal) {
        velocidad.y += 600 * deltatime;
    }

    // MOVIMIENTO
    position.x += velocidad.x * deltatime;
    position.y += velocidad.y * deltatime;

    //PISO
    const float piso = 850.0f;

    if (!horizontal && position.y >= piso) {
        position.y = piso;
        velocidad.y *= -0.7f;

        rebotes++;

        if (rebotes >= maxRebotes) {
            activo = false;
        }
    }

    // Limites
    // solo horizontales 
    if (horizontal && velocidad.y == 0 && position.x < -100) {
        activo = false;
    }

    // diagonales: salir por abajo o izquierda
    if (horizontal && velocidad.y != 0 &&
        (position.x < -100 || position.y > 950)) {
        activo = false;
    }
}

void Enemigo::Draw() {
    if (!activo) return;

    if (textura.id != 0) {
        DrawTextureEx(
            textura,{ position.x - textura.width * escala / 2, position.y - textura.height * escala / 2 },0.0f,escala,WHITE);
    }
    else if (esRectangulo) {
        // rectángulo rojo si no hay textura
        DrawRectangle(position.x - 20, position.y - 10, 40, 20, RED);
    }
    else {
        // círculo rojo si no hay textura
        DrawCircleV(position, 15, RED);
    }
}

void Enemigo::Deactivate() {
    activo = false;
}
