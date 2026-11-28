# Auditoría - Sesión 07

## Objetivo
Implementar un evaluador recursivo de expresiones aritméticas y detectar errores de división entre cero.

## Fase 1: El Artesano
Se implementó manualmente la función evaluar() en C.

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA, respetando el contrato api_sesion07.h.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| (2+3)*4 | OK |
| 7/0 | OK |
| 7%0 | OK |
| Árbol NULL | OK |
| 10-2-3 | OK |
| (8/2)+1 | OK |

## Reporte crítico y caso límite
Durante la revisión se comprobó que el nodo NULL debe detectarse antes de intentar acceder a sus campos. También se verificó que la división y el módulo entre cero deben detectarse antes de ejecutar la operación.

En la implementación de IA fue necesario agregar la biblioteca stddef.h para reconocer NULL. El error se detectó al compilar con GCC y se corrigió antes de ejecutar las pruebas.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó la evaluación recursiva, la propagación de errores y la detección de casos límite.
## Salida literal del auditor

```text
=== AUDITORIA SESION 07 - Evaluador recursivo con deteccion de errores ===
Caso                         esperado:          obtenido:          resultado
[ 1] (2+3)*4                  esperado: 20        obtenido: 20       OK
[ 2] 7/0 -> error 1           esperado: 1         obtenido: 1        OK
[ 3] 7%0 -> error 1           esperado: 1         obtenido: 1        OK
[ 4] arbol NULL -> error 2    esperado: 2         obtenido: 2        OK
[ 5] 10-2-3                   esperado: 5         obtenido: 5        OK
[ 6] (8/2)+1                  esperado: 5         obtenido: 5        OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion07.md
```

### Evidencia
Las seis pruebas fueron ejecutadas correctamente en Google Colab. Tanto la implementación manual como la implementación con IA obtuvieron 6/6 pruebas superadas.
