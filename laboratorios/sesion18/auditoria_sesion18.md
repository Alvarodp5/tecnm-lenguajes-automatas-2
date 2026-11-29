# Auditoría - Sesión 18

## Objetivo
Implementar funciones para calcular el tamaño de arreglos y verificar sus índices.

## Fase 1: El Artesano
Se implementaron manualmente las funciones bytes_arreglo() e indice_en_rango().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| int[10] | OK |
| double[3] | OK |
| int[-4] | OK |
| indice 0 de 5 | OK |
| indice 5 de 5 | OK |
| indice negativo | OK |

## Reporte crítico
Se debe validar que los índices negativos y los índices iguales al número de elementos sean rechazados. También se debe comprobar que los tipos desconocidos y las dimensiones negativas no produzcan tamaños incorrectos.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó el cálculo de memoria de los arreglos y la validación de límites.
