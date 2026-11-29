# Auditoría - Sesión 16

## Objetivo
Implementar un verificador de llamadas a funciones mediante nombre y aridad.

## Fase 1: El Artesano
Se implementó manualmente la función verificar_llamada().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| suma con 3 argumentos | OK |
| suma con 2 argumentos | OK |
| suma con 4 argumentos | OK |
| función no registrada | OK |
| main sin argumentos | OK |
| nombre NULL | OK |

## Reporte crítico
Se verificó que la función debe controlar los valores NULL y las aridades negativas. También debe distinguir entre una función inexistente y una llamada con cantidad incorrecta de argumentos.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó la búsqueda de funciones y la validación del número de argumentos.
