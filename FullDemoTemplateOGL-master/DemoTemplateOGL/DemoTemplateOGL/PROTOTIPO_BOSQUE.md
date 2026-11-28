# Prototipo: bosque y monstruo

Este prototipo conserva el motor y el ciclo principal de la plantilla. Los cambios de gameplay estan en `Scenario.h` y `Scenario.cpp`.

## Como probarlo
1. En Visual Studio, cambia a la rama `dev/gameplay-mvp` y abre la solucion del proyecto.
2. Compila y ejecuta con la configuracion que ya usabas para la plantilla.
3. Usa WASD para moverte y el mouse para controlar la camara. Pulsa P para alternar la vista en primera persona. Espacio permite saltar.
4. Busca al monstruo: cuando queda dentro del centro aproximado de tu vista se detiene; cuando dejas de mirarlo, avanza hacia ti.
5. Si se acerca demasiado, te atrapa aunque lo mires. Llega a la plataforma verde al fondo del bosque para escapar.

## Modelos provisionales para reemplazar
- Jugador: se crea en `DemoTemplateOGL.cpp` con `models/BaseSpiderman/BaseSpiderman.obj`.
- Monstruo: `models/dancing_vampire/dancing_vampire.dae`, declarado en `Scenario.cpp`.
- Arboles: tronco y copa hechos con instancias de `models/Cube/Cube.obj` en `createForest()`.
- Salida: cubo escalado en verde, creado en `InitGraph()`.

Para sustituir los personajes, conserva inicialmente sus posiciones, escalas y llamadas a `setTranslate`, `setNextTranslate` y `setScale`; cambia primero solo la ruta del archivo y ajusta la escala cuando confirmes como se ve el nuevo modelo.

## Alcance y notas
- Es una demo de la mecanica principal y del escenario, no el juego final.
- Los arboles son visuales y no tienen colision en esta primera version.
- La deteccion de mirada usa el vector frontal de la camara y un umbral de angulo; la zona cercana anula la proteccion.
- No se ha podido ejecutar Visual Studio desde este entorno. La compilacion y la prueba real deben confirmarse localmente.
- La rama `main` no forma parte de estos cambios.
