
#include "Enemigo.h"
#include <glm/gtc/constants.hpp>
#include <cmath>

Enemigo::Enemigo(Model* modeloEnemigo, Model* modeloJugador, Terreno* terreno)
{
    modelo = modeloEnemigo;
    jugador = modeloJugador;
    this->terreno = terreno;
}

bool Enemigo::estaEnConoLinterna()
{
    Camera* camara = jugador->cameraDetails;

    if (!camara->getFlashlightOn())
        return false;

    glm::vec3 posicionCamara = camara->getPosition();
    glm::vec3 direccionLinterna = glm::normalize(camara->getFront());

    glm::vec3 direccionEnemigo = *modelo->getTranslate() - posicionCamara;
    float distancia = glm::length(direccionEnemigo);

    if (distancia > alcanceLinterna || distancia <= 0.001f)
        return false;

    direccionEnemigo = glm::normalize(direccionEnemigo);

    float producto = glm::dot(direccionLinterna, direccionEnemigo);
    float limite = glm::cos(glm::radians(anguloLinterna));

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