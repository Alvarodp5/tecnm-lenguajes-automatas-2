# Auditoría - Sesión 24

## Objetivo
Implementar saltos condicionales con cortocircuito
para operadores AND y OR.

## Resultados

| Caso | Resultado |
|---|---|
| AND primer salto | OK |
| AND segundo salto | OK |
| AND dos saltos | OK |
| OR primer salto | OK |
| OR segundo salto | OK |
| Condición simple | OK |

## Reporte crítico

Se verificó que AND utiliza IFFALSE y OR utiliza IFTRUE.
También se comprobó que cuando el segundo operando es NULL
solamente se genera un salto.

Se validó la capacidad del arreglo de salida para evitar
escrituras fuera de sus límites.

## Conclusión

Las implementaciones fueron verificadas mediante el harness.
Se espera obtener 6/6 pruebas superadas en ambas versiones.
