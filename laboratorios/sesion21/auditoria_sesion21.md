# Auditoría - Sesión 21

## Objetivo
Implementar funciones para generar temporales únicos y emitir cuádruplos.

## Resultados
- Generación de temporales: OK
- Cuádruplo de suma: OK
- Cuádruplo de multiplicación: OK
- Asignación simple: OK
- Goto sin operandos: OK

## Reporte crítico
Se debe comprobar el manejo de argumentos NULL.
Si la IA no valida los argumentos faltantes, puede generar cuádruplos incorrectos. Se detecta con los casos de asignación simple y goto sin operandos.

## Conclusión
Las implementaciones permiten generar temporales consecutivos y representar instrucciones mediante cuádruplos. Se verificó su funcionamiento con el harness.
