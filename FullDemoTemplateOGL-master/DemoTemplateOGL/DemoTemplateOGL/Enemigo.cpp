
#include "Enemigo.h"
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <iostream>

Enemigo::Enemigo(Model* modeloEnemigo, Model* modeloJugador, Terreno* terreno)
{
    modelo = modeloEnemigo;
    jugador = modeloJugador;
    this->terreno = terreno;
}


bool Enemigo::estaEnConoLinterna()
{
    Camera* camara = jugador->cameraDetails;

    static bool debugRegistrado = false;

    if (!camara->getFlashlightOn())
    {
        debugRegistrado = false;
        return false;
    }

    // Usamos la posicion del jugador como origen.
    glm::vec3 posicionJugador = *jugador->getTranslate();

    // Direccion horizontal hacia donde mira la camara.
    glm::vec3 direccionLinterna = camara->getFront();
    direccionLinterna.y = 0.0f;

    if (glm::length(direccionLinterna) <= 0.001f)
        return false;

    direccionLinterna = glm::normalize(direccionLinterna);

    // Direccion horizontal hacia el enemigo.
    glm::vec3 direccionEnemigo =
        *modelo->getTranslate() - posicionJugador;

    direccionEnemigo.y = 0.0f;

    float distancia = glm::length(direccionEnemigo);

    if (distancia > alcanceLinterna || distancia <= 0.001f)
        return false;

    direccionEnemigo = glm::normalize(direccionEnemigo);

    // Comprobamos si el enemigo esta dentro del angulo de la linterna.
    float producto = glm::dot(direccionLinterna, direccionEnemigo);

    std::cout << "Linterna X: " << direccionLinterna.x
        << " | Linterna Z: " << direccionLinterna.z
        << " | Enemigo X: " << direccionEnemigo.x
        << " | Enemigo Z: " << direccionEnemigo.z
        << std::endl;

    float limite = glm::cos(glm::radians(anguloLinterna));

    if (!debugRegistrado)
    {
        INFO(
            "Distancia: " + std::to_string(distancia) +
            " | Producto: " + std::to_string(producto) +
            " | Limite: " + std::to_string(limite),
            "DEBUG LINTERNA"
        );

        debugRegistrado = true;
    }

    return producto >= limite;
}


bool Enemigo::jugadorLoEstaViendo()
{
    Camera* camara = jugador->cameraDetails;

    glm::vec3 posicionCamara = camara->getPosition();
    glm::vec3 direccionCamara = glm::normalize(camara->getFront());

    glm::vec3 direccionEnemigo = *modelo->getTranslate() - posicionCamara;

    float distancia = glm::length(direccionEnemigo);

    if (distancia <= 0.001f)
        return true;

    direccionEnemigo = glm::normalize(direccionEnemigo);

    float producto = glm::dot(direccionCamara, direccionEnemigo);

    float mitadFOV = glm::radians(camara->getZoom() / 2.0f);
    float limiteVision = glm::cos(mitadFOV);

    return producto >= limiteVision;
}

void Enemigo::actualizar(float deltaTime)
{
    if (modelo == nullptr || jugador == nullptr || terreno == nullptr)
        return;

    glm::vec3 posicionEnemigo = *modelo->getTranslate();
    glm::vec3 posicionJugador = *jugador->getTranslate();

    glm::vec3 direccion = posicionJugador - posicionEnemigo;
    direccion.y = 0.0f;

    float distancia = glm::length(direccion);

    if (distancia <= 0.001f)
        return;

    // Si la linterna apunta al enemigo, lo aturde.
    if (estaEnConoLinterna())
        tiempoAturdido = duracionAturdimiento;

    // El aturdimiento tiene prioridad incluso a corta distancia.
    if (tiempoAturdido > 0.0f)
    {
        tiempoAturdido -= static_cast<float>(deltaTime / 1000.0);

        if (tiempoAturdido < 0.0f)
            tiempoAturdido = 0.0f;

        return;
    }

    // Si el jugador lo observa, se detiene,
    // excepto cuando está demasiado cerca.
    if (distancia > distanciaAtaque && jugadorLoEstaViendo())
        return;

    direccion = glm::normalize(direccion);

    float avance = velocidad * (deltaTime / 100.0f);

    posicionEnemigo += direccion * avance;

    posicionEnemigo.y = terreno->Superficie(
        posicionEnemigo.x,
        posicionEnemigo.z
    );

    modelo->setTranslate(&posicionEnemigo);
    modelo->setNextTranslate(&posicionEnemigo);
}