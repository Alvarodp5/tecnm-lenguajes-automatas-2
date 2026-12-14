# Entrega Hito 3 - TAC y optimizacion

## Datos del estudiante

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Materia: Lenguajes y Automatas II
- Docente: MCC. Ivan Marquez Larios
- Track: C
- Etiqueta de entrega: v0.3-hito3

## 1. Objetivo

Generar codigo de tres direcciones a partir del AST
y aplicar optimizaciones sin modificar las pruebas
oficiales del compilador.

## 2. Archivos principales

| Archivo | Responsabilidad |
|---|---|
| src/tac.c | Generacion y optimizacion TAC |
| src/tac.h | Interfaz del generador |
| src/compilador.c | Integracion del modo TAC |

## 3. Funcionalidades

- Temporales unicos.
- Plegado de constantes.
- Eliminacion de temporales sin uso.
- Asignaciones y expresiones.
- Condicionales y ciclos.
- Ambitos anidados.

## 4. Verificacion

    make clean && make
    make test-hito3

Resultado comprobado: 15/15 pruebas superadas.

## 5. Demostracion

    ./lenguajito pruebas_propias/hito3/01_plegado.lj --tac
    ./lenguajito pruebas_propias/hito3/02_codigo_muerto.lj --tac

El primer programa demuestra el plegado de constantes.
El segundo demuestra la eliminacion de temporales
innecesarios.

## 6. Limitaciones

No se han comprobado exhaustivamente todos los
casos extremos de aritmetica de 32 bits.

## 7. Auditoria

Se utilizo asistencia de ChatGPT para desarrollar
el generador, las optimizaciones y las pruebas.

La revision personal del estudiante y la demostracion
ante el docente quedan pendientes de confirmacion.

## 8. Conclusion

El compilador genera TAC optimizado y conserva
las funcionalidades de los hitos anteriores.
