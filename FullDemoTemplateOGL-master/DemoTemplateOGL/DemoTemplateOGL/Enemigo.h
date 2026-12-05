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

    float velocidad = 0.8f;
    float distanciaAtaque = 1.5f;

    float tiempoAturdido = 0.0f;
    float duracionAturdimiento = 2.0f;
    float alcanceLinterna = 15.0f;
    float anguloLinterna = 25.0f;

    float tiempoCooldownStun = 0.0f;
    float duracionCooldownStun = 5.0f; // Segundos antes de poder aturdirlo de nuevo

    bool estaEnConoLinterna();

    bool jugadorLoEstaViendo();

public:
    Enemigo(Model* modeloEnemigo, Model* modeloJugador, Terreno* terreno);

    void actualizar(float deltaTime);
    void actualizarAnimacion(bool pausada);
};

#endif
