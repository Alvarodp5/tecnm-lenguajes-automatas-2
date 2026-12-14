# Entrega Hito 2 - Compilador Lenguajito

## Datos del estudiante

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Materia: Lenguajes y Automatas II
- Docente: MCC. Ivan Marquez Larios
- Track: C
- Hito: 2 - Analizador semantico y scopes

## 1. Objetivo

Completar el compilador Lenguajito mediante una tabla
de simbolos jerarquica, control de ambitos, validacion
semantica y ejecucion de programas.

## 2. Arquitectura modular

| Archivo | Responsabilidad |
|---|---|
| main.c | Entrada del programa |
| compilador.c | Coordinacion de las fases |
| lexer.c | Analisis lexico |
| parser.c | Analisis sintactico |
| ast.c | Construccion del AST |
| semantica.c | Tabla de simbolos y validaciones |
| interprete.c | Ejecucion de programas |

## 3. Funcionalidades

- Declaracion y asignacion de variables.
- Bloques y ambitos anidados.
- Sombreado de variables.
- Condicionales if y else.
- Ciclos while.
- Impresion mediante print.
- Operaciones aritmeticas y comparaciones.
- Recuperacion de errores sintacticos.
- Limite de 20 diagnosticos.
- Ejecucion mediante --run.

## 4. Diagnosticos

| Codigo | Descripcion |
|---|---|
| E01 | Variable no declarada o sin inicializar |
| E02 | Redeclaracion en el mismo ambito |
| E04 | Division entre cero |
| S01 | Error sintactico |

## 5. Compilacion

    make clean
    make

## 6. Verificacion

    make test-hito1
    make test-hito2
    python3 pruebas_propias/hito2/run.py

## 7. Resultados obtenidos

| Evaluacion | Resultado |
|---|---|
| Hito 1 | 4/4 |
| Hito 2 | 14/14 |
| Pruebas propias Hito 2 | 12/12 |
| Total | 30/30 |

## 8. Demostracion

    ./lenguajito pruebas_propias/hito2/01_ambitos.lj --run
    ./lenguajito pruebas_propias/hito2/02_ciclo.lj --run
    ./lenguajito pruebas_propias/hito2/12_division_cero.lj --check

## 9. Conclusion

El compilador supera las pruebas oficiales del Hito 2
y las pruebas adicionales. Se conserva la funcionalidad
del Hito 1 y se mantiene una arquitectura modular.

El desarrollo utilizo asistencia de IA y comprobaciones
mediante compilacion y ejecucion de pruebas.
