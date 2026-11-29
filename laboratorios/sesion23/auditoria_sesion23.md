# Auditoría - Sesión 23

## Objetivo
Generar etiquetas únicas y emitir saltos incondicionales.

## Fase 1: El Artesano
Se implementaron las funciones nueva_etiqueta() y emitir_flujo().

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| Generar etiqueta L0 | OK |
| Generar etiqueta L5 | OK |
| Emitir GOTO L2 | OK |
| Emitir marca L2: | OK |
| Etiqueta NULL | OK |
| Generar etiqueta L10 | OK |

## Reporte crítico
Se debe controlar el uso de etiquetas NULL y verificar que el destino tenga capacidad suficiente. Si no se valida, pueden producirse errores o escrituras fuera del espacio disponible.

## Conclusión
Las dos implementaciones generan etiquetas consecutivas y permiten emitir saltos y marcas de destino correctamente.
