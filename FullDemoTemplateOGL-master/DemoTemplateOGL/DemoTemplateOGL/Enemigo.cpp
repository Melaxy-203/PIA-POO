
#include "Enemigo.h"
#include <glm/gtc/constants.hpp>
#include <cmath>

Enemigo::Enemigo(Model* modeloEnemigo, Model* modeloJugador, Terreno* terreno)
{
    modelo = modeloEnemigo;
    jugador = modeloJugador;
    this->terreno = terreno;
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

    // Por ahora el enemigo se mueve solamente en el plano XZ.
    direccion.y = 0.0f;

    float distancia = glm::length(direccion);

    if (distancia <= 0.001f)
        return;

    // Si el jugador lo está viendo, se detiene,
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
