#pragma once

#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Base/model.h"
#include "Terreno.h"

class Enemigo {
private:
    Model* modelo;
    Model* jugador;
    Terreno* terreno;

    float velocidad = 2.0f;
    float distanciaAtaque = 5.0f;

    bool jugadorLoEstaViendo();

public:
    Enemigo(Model* modeloEnemigo, Model* modeloJugador, Terreno* terreno);

    void actualizar(float deltaTime);
};

#endif
