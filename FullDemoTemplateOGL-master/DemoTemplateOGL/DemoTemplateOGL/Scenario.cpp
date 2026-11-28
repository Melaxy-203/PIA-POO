#include <cmath>
#include "Scenario.h"
#ifdef __linux__
#define ZeroMemory(x,y) memset(x,0,y)
#define wcscpy_s(x,y,z) wcscpy(x,z)
#define wcscat_s(x,y,z) wcscat(x,z)
#endif

Scenario::Scenario(Camera *cam) {
    glm::vec3 translate(0.0f, 0.0f, 3.0f);
    glm::vec3 scale(0.25f, 0.25f, 0.25f);
    Model* model = new Model("models/Cube/Cube.obj", cam);
    model->setScale(&scale);
    model->setTranslate(&translate);
    model->setNextTranslate(&translate);
    InitGraph(model);
}

Scenario::Scenario(Model *camIni) {
    InitGraph(camIni);
}

void Scenario::InitGraph(Model *main) {
    angulo = 0.0f;
    camara = main;
    monster = NULL;
    exitMarker = NULL;
    water = NULL;
    gameState = 0;

    sky = new SkyDome(32, 32, 20, (WCHAR*)L"skydome/cielo_noche.jpg", main->cameraDetails);
    terreno = new Terreno((WCHAR*)L"skydome/terreno-prueba2.jpg",
                          (WCHAR*)L"skydome/texterr.jpg", 400, 400, main->cameraDetails);

    ourModel.emplace_back(main);

    // Monstruo provisional: modelo animado incluido en la plantilla.
    monster = new Model("models/dancing_vampire/dancing_vampire.dae", main->cameraDetails);
    glm::vec3 monsterPos(0.0f, terreno->Superficie(0.0f, 48.0f), 48.0f);
    glm::vec3 monsterScale(0.02f, 0.02f, 0.02f);
    monster->setTranslate(&monsterPos);
    monster->setNextTranslate(&monsterPos);
    monster->setScale(&monsterScale);
    monster->setNextRotY(180.0f);
    ourModel.emplace_back(monster);
    try {
        std::vector<Animation> animations = Animation::loadAllAnimations(
            "models/dancing_vampire/dancing_vampire.dae",
            monster->GetBoneInfoMap(), monster->getBonesInfo(), monster->GetBoneCount());
        for (Animation animation : animations)
            monster->setAnimator(Animator(animation));
        if (!animations.empty())
            monster->setAnimation(0);
    } catch (...) {
        ERRORL("Could not load monster animation!", "ANIMACION");
    }

    // Zona de escape provisional, construida con un modelo 3D de la plantilla.
    exitMarker = new Model("models/Cube/Cube.obj", main->cameraDetails);
    glm::vec3 exitPos(5.0f, terreno->Superficie(5.0f, 125.0f) + 0.4f, 125.0f);
    glm::vec3 exitScale(5.0f, 0.35f, 5.0f);
    exitMarker->setTranslate(&exitPos);
    exitMarker->setNextTranslate(&exitPos);
    exitMarker->setScale(&exitScale);
    exitMarker->lightColor = glm::vec3(0.25f, 2.5f, 0.35f);
    exitMarker->ignoreAABB = true;
    ourModel.emplace_back(exitMarker);

    createForest();
    std::wstring objective(L"Encuentra la salida. No dejes de mirar al monstruo.");
    ourText.emplace_back(new Texto(objective, 0.30, 0, 0, SCR_HEIGHT, 0, main->cameraDetails));
}

void Scenario::createForest() {
    // Arboles 3D sencillos hechos con el cubo de la plantilla.
    // Cada arbol es un tronco y una copa; se pueden reemplazar por modelos propios.
    const float positions[][2] = {
        {-18,-8},{-12,4},{-22,18},{-10,28},{-24,40},{-13,52},
        {-25,66},{-14,78},{-22,94},{-12,108},
        {18,-12},{13,2},{25,15},{14,28},{23,40},{12,55},
        {24,68},{14,82},{25,96},{13,110},
        {-35,20},{35,34},{-34,58},{34,76},{-32,100},{34,115}
    };
    for (const auto& p : positions) {
        float x = p[0], z = p[1];
        float ground = terreno->Superficie(x, z);
        Model* trunk = new Model("models/Cube/Cube.obj", camara->cameraDetails);
        glm::vec3 trunkPos(x, ground + 2.0f, z);
        glm::vec3 trunkScale(0.65f, 2.0f, 0.65f);
        trunk->setTranslate(&trunkPos);
        trunk->setNextTranslate(&trunkPos);
        trunk->setScale(&trunkScale);
        trunk->lightColor = glm::vec3(0.75f, 0.48f, 0.22f);
        trunk->ignoreAABB = true;
        ourModel.emplace_back(trunk);

        Model* crown = new Model("models/Cube/Cube.obj", camara->cameraDetails);
        glm::vec3 crownPos(x, ground + 5.0f, z);
        glm::vec3 crownScale(2.4f, 2.8f, 2.4f);
        crown->setTranslate(&crownPos);
        crown->setNextTranslate(&crownPos);
        crown->setScale(&crownScale);
        crown->lightColor = glm::vec3(0.22f, 1.0f, 0.28f);
        crown->ignoreAABB = true;
        ourModel.emplace_back(crown);
    }
}

void Scenario::inicializaBillboards() {
    // El prototipo utiliza arboles 3D para que puedan sustituirse por modelos propios.
}

void Scenario::updateObjectiveText(const std::wstring& message) {
    if (!ourText.empty())
        ourText[0]->initTexto((WCHAR*)message.c_str());
}

int Scenario::update() {
    if (gameState == 0 && monster != NULL) {
        glm::vec3 playerPos = *camara->getTranslate();
        glm::vec3 monsterPos = *monster->getTranslate();
        glm::vec3 toPlayer = playerPos - monsterPos;
        float distance = glm::length(toPlayer);

        // El monstruo solo queda inmovil cuando esta en el campo de vision.
        glm::vec3 view = camara->cameraDetails->getFront();
        glm::vec3 toMonster = monsterPos - camara->cameraDetails->getPosition();
        if (glm::length(toMonster) > 0.001f)
            toMonster = glm::normalize(toMonster);
        float lookingDot = glm::dot(glm::normalize(view), toMonster);
        bool isBeingWatched = (lookingDot > 0.82f && distance > 9.0f);

        if (distance < 2.6f) {
            gameState = 1;
            updateObjectiveText(L"TE ATRAPO. Reinicia para intentarlo otra vez.");
        } else if (playerPos.z >= 120.0f && glm::abs(playerPos.x - 5.0f) < 7.0f) {
            gameState = 2;
            updateObjectiveText(L"ESCAPASTE DEL BOSQUE. Prototipo completado.");
        } else if (!isBeingWatched && distance > 2.6f) {
            glm::vec3 direction = glm::normalize(toPlayer);
            float step = (float)(0.30 * gameTime.deltaTime / 100.0);
            monsterPos += direction * step;
            monsterPos.y = terreno->Superficie(monsterPos.x, monsterPos.z);
            monster->setNextTranslate(&monsterPos);
            monster->setNextRotY(glm::degrees(std::atan2(direction.x, direction.z)) + 180.0f);
        } else {
            monster->setNextTranslate(monster->getTranslate());
        }
    }

    return Scene::update();
}

Scene* Scenario::Render() {
    clearScreen();
    if (animacion > 10.0f) {
        for (BillboardAnimation *b : billBoardAnim)
            b->nextAnimation();
        animacion = 0.0f;
    } else {
        animacion += (float)(gameTime.deltaTime / 100.0);
    }

    sky->Draw();
    terreno->Draw();
    for (Billboard *b : billBoard)
        b->Draw();
    for (BillboardAnimation *b : billBoardAnim)
        b->Draw();
    for (Billboard2D *b : billBoard2D)
        b->Draw();
    for (Model *model : ourModel)
        model->Draw();
    for (Texto *text : ourText)
        text->Draw();
    return this;
}

std::vector<Model*> *Scenario::getLoadedModels() { return &ourModel; }
std::vector<Billboard*> *Scenario::getLoadedBillboards() { return &billBoard; }
std::vector<Billboard2D*> *Scenario::getLoadedBillboards2D() { return &billBoard2D; }
std::vector<Texto*> *Scenario::getLoadedText() { return &ourText; }
std::vector<BillboardAnimation*> *Scenario::getLoadedBillboardsAnimation() { return &billBoardAnim; }
Model* Scenario::getMainModel() { return camara; }
void Scenario::setMainModel(Model* mainModel) { camara = mainModel; }
float Scenario::getAngulo() { return angulo; }
void Scenario::setAngulo(float value) { angulo = value; }
SkyDome* Scenario::getSky() { return sky; }
Terreno* Scenario::getTerreno() { return terreno; }

Scenario::~Scenario() {
    if (sky) { delete sky; sky = NULL; }
    if (terreno) { delete terreno; terreno = NULL; }
    if (water) { delete water; water = NULL; }
    for (Billboard* b : billBoard) delete b;
    billBoard.clear();
    for (BillboardAnimation* b : billBoardAnim) delete b;
    billBoardAnim.clear();
    for (Billboard2D* b : billBoard2D) delete b;
    billBoard2D.clear();
    for (Texto* t : ourText)
        if (!(t->name.compare("FPSCounter") == 0 || t->name.compare("Coordenadas") == 0))
            delete t;
    ourText.clear();
    for (Model* m : ourModel)
        if (m != camara) delete m;
    ourModel.clear();
}
