#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "raylib.h"
class Enemigo {
public:
    bool esRectangulo;
	int rebotes;
	int maxRebotes; 
    bool caeDesdeArriba;
	bool horizontal;
    Vector2 velocidad;  
    bool activo;
    Texture2D textura;
    float escala;
    Enemigo();
    ~Enemigo();
    Vector2 position;
    void cargarTextura(const char* ruta);
    void Update(float deltatime);
    void Draw();
    void Deactivate();
};


#endif
