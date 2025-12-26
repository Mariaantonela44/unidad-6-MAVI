#ifndef  PLAYER_H
#define PLAYER_H

#include "raylib.h" 

class Player {
    
    private:
		Texture2D textura;  
        float escala;   
        int ancho;
        int alto;
    public:
        Vector2 GetPuntoDisparo();
        Vector2 position;
        float angulo;
        float poder;
        ~Player();
        Player();
        void Update();
        void Draw();
        void cargadetextura();
        void DrawTrayectoria();
};

#endif 
