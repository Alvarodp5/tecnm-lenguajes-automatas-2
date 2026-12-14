# Bitácora de requerimientos y auditoría IA

Estudiante: Álvaro Dzib
Matrícula: Pendiente
Hito: 1
Track: C

## Contrato C-R-E-O

| Elemento | Especificación |
|---|---|
| Contexto | Compilador Lenguajito en C11 y GCC |
| Requerimientos | Lexer, parser, AST y diagnósticos |
| Entradas | Archivos con extensión .lj |
| Outputs | Tokens, AST y errores S01/E01 |

## Uso de inteligencia artificial

Herramienta: ChatGPT.

Se solicitó apoyo para desarrollar una implementación
modular conforme a la gramática oficial.

## Auditoría técnica

Se identificaron y corrigieron los siguientes detalles:

- Impresión del token EOF.
- Reconocimiento del operador positivo unario.
- Restricción de comparaciones consecutivas.
- Detección de variables no declaradas.
- Detección de variables sin inicializar.

## Evidencia

Comando: make test-hito1

Resultado: 4/4 pruebas superadas.

## Decisiones

Se conservaron las pruebas originales del docente.
Se agregaron pruebas propias en una carpeta separada.

## Revisión del estudiante

Pendiente de confirmar por Álvaro y su equipo antes
de la entrega y demostración.
