#ifndef PROYECTILES_H
#define PROYECTILES_H

#include "raylib.h"

class Projectiles {

    private:
        Vector2 velocidad;
        bool activar;
        float radiopelota;
        Texture2D textura;
		int rebotes;
		int maxRebotes;

    public:
        Vector2 position;
        Projectiles(); 
        ~Projectiles();
        void cargatexturas(const char* ruta);
		void lanzar(Vector2 start, float angle, float power);  
		bool estaActivo();    
        void Update(float deltatime);
        void Draw();
        void Deactivate();
};

#endif