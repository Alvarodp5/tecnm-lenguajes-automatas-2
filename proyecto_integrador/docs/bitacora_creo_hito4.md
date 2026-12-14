# Bitacora C-R-E-O - Hito 4

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Track: C

## Fase del Artesano

El reto consiste en traducir TAC a instrucciones
x86-64 y ejecutar un binario real.

## Fase del Cientifico

| Elemento | Definicion |
|---|---|
| Contexto | Compilador Lenguajito en Linux |
| Rol | Asistente de backend y compiladores |
| Especificacion | ASM AT&T y ejecucion ELF |
| Output | Codigo modular, binario y pruebas |

## Fase del Auditor

Se comprobaron las secciones del ensamblador,
el enlace mediante GCC y el formato ELF64.

Resultados oficiales:

    Hito 4: 16/16
    Pruebas generales: 20/20

Se comprobo que --run depende del ensamblador
y ejecuta el binario generado.

## Registro de IA

ChatGPT propuso la implementacion del backend,
el ejecutor nativo y las pruebas adicionales.

La verificacion se realizo en Ubuntu.

Queda pendiente la revision personal del estudiante
y la demostracion ante el docente.
