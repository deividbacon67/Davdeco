# Davdeco

Mod de Geode que pega en el editor objetos de decoración generados por una IA.

## Uso
1. Pídele a Claude la decoración con la plantilla de abajo.
2. Copia solo la lista de objetos que te devuelva.
3. Abre el editor y toca el botón **Davdeco** (arriba a la izquierda).
4. Si no te gusta el resultado, toca **Clear** para borrar solo lo último que pegó Davdeco.

El límite de objetos por pegado se cambia en los ajustes del mod (500 por defecto).

## Formato de objetos
Cada objeto es una lista `clave,valor,clave,valor` terminada en `;`

Claves útiles:
- 1 = ID del objeto
- 2 = posición X
- 3 = posición Y
- 4 / 5 = voltear en X / Y (1 = sí)
- 6 = rotación en grados
- 21 = canal de color principal
- 22 = canal de color de detalle
- 24 = capa Z
- 25 = orden Z
- 32 = escala

Ejemplo: `1,1,2,105,3,15;1,1,2,135,3,15;`

## Plantilla para Claude
```
Genera decoración para un nivel de Geometry Dash.
Devuelve SOLO la lista de objetos en formato clave,valor separados por comas,
cada objeto terminado en ";" y sin texto extra.
Usa únicamente estos IDs: [PEGA AQUÍ TU LISTA DE IDs]
Zona: X de 0 a 600, Y de 0 a 300.
Estilo: [por ejemplo, bosque oscuro con estructuras de piedra]
```

## Compilar
1. Instala la CLI de Geode y define GEODE_SDK.
2. Cambia en `mod.json` el id y el developer. Las versiones de `geode` (6.0.0) y `gd` (2.2091)
   están tomadas de otro mod reciente; confirma que coinciden con las tuyas.
3. `geode build` genera el archivo .geode.

Nota: este código no se ha probado dentro del juego.
