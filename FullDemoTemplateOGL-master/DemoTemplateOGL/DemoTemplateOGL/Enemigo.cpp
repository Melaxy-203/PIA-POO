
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

    float limite = glm::cos(glm::radians(anguloLinterna));


    return producto >= limite;
}


bool Enemigo::jugadorLoEstaViendo()
{
    Camera* camara = jugador->cameraDetails;
    if (camara == nullptr)
        return false;

    // Tomamos la posicion del enemigo (un poco arriba de los pies para apuntar al centro/torso)
    glm::vec3 posEnemigo = *modelo->getTranslate() + glm::vec3(0.0f, 1.5f, 0.0f);

    // Proyectamos la posicion al espacio de la camara (Clip Space)
    glm::vec4 clipSpace = camara->getProjection() * camara->getView() * glm::vec4(posEnemigo, 1.0f);

    // Si w <= 0, el enemigo esta detras de la camara
    if (clipSpace.w <= 0.0f)
        return false;

    // Convertimos a Normalized Device Coordinates (NDC: -1 a 1 en X, Y, Z)
    glm::vec3 ndc = glm::vec3(clipSpace) / clipSpace.w;

    // Si esta dentro de [-1, 1] en X e Y (y dentro del rango de profundidad), esta en pantalla
    bool enPantallaX = (ndc.x >= -1.0f && ndc.x <= 1.0f);
    bool enPantallaY = (ndc.y >= -1.0f && ndc.y <= 1.0f);
    bool enPantallaZ = (ndc.z >= -1.0f && ndc.z <= 1.0f);

    return enPantallaX && enPantallaY && enPantallaZ;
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