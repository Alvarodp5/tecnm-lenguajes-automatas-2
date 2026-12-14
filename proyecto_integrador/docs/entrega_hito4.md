# Entrega Hito 4 - Backend y binario ELF

## Datos del estudiante

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Materia: Lenguajes y Automatas II
- Docente: MCC. Ivan Marquez Larios
- Track: C
- Etiqueta de entrega: v1.0-hito4

## 1. Objetivo

Completar el compilador Lenguajito mediante la
generacion de ensamblador x86-64 y la ejecucion
de binarios ELF.

## 2. Arquitectura

| Archivo | Responsabilidad |
|---|---|
| lexer.c | Analisis lexico |
| parser.c | Analisis sintactico |
| ast.c | Arbol sintactico |
| semantica.c | Validaciones semanticas |
| tac.c | Codigo intermedio y optimizacion |
| codegen.c | Ensamblador AT&T |
| ejecutor.c | Ensamblado, enlace y ejecucion |
| compilador.c | Coordinacion de etapas |

## 3. Funcionalidades

- Generacion de ensamblador x86-64.
- Secciones .text, .rodata y .bss.
- Declaracion global de main.
- Prologo, cuerpo y epilogo.
- Ensamblado mediante GNU as.
- Enlace mediante GCC.
- Ejecucion nativa mediante --run.
- Generacion de binarios ELF64.

## 4. Resultados comprobados

| Evaluacion | Resultado |
|---|---|
| Hito 1 | 4/4 |
| Hito 2 | 14/14 |
| Hito 3 | 15/15 |
| Hito 4 | 16/16 |
| Pruebas generales | 20/20 |

Las pruebas adicionales se registran en:

    entrega_hito4/evidencias.txt

## 5. Verificacion

    make clean && make
    make test
    make test-hito4
    python3 pruebas_propias/hito4/run.py

## 6. Evidencia ELF

    file entrega_hito4/programa
    readelf -h entrega_hito4/programa
    ./entrega_hito4/programa

Formato comprobado: ELF64 x86-64 para GNU/Linux.

Salida del programa anidado:

    1
    2
    4
    3
    6
    9

## 7. Ejecucion nativa

El modo --run genera ensamblador, ejecuta as,
enlaza mediante GCC y ejecuta el binario resultante.

Se utilizan fork, execvp y waitpid.

La ejecucion sin as disponible devuelve codigo 127.
La ejecucion normal del programa de suma imprime 7.

## 8. Limitaciones

Requiere Ubuntu o un entorno Linux x86-64 compatible
con GCC y GNU as.

No se garantiza compatibilidad con Windows nativo
ni se han agotado los casos extremos aritmeticos.

## 9. Auditoria

Se utilizo ChatGPT como asistencia para implementar
el backend, las pruebas y la documentacion.

La participacion individual debe confirmarse con
los integrantes y los commits correspondientes.

La demostracion ante el docente permanece pendiente.

## 10. Conclusion

Lenguajito genera ensamblador AT&T y ejecuta
programas mediante binarios ELF reales.

Las pruebas oficiales alcanzaron 16/16 en el Hito 4
y 20/20 en la evaluacion general.
