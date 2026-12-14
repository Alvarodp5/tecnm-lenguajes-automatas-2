# Demostracion final - Hito 4

Duracion prevista: 5 minutos.

## Minuto 1 - Compilacion y pruebas

    make clean && make
    make test
    make test-hito4

## Minuto 2 - Programa anidado

    cat tests/validos/08_anidado.lj
    ./lenguajito tests/validos/08_anidado.lj --run

## Minuto 3 - Diagnosticos

    ./lenguajito tests/invalidos/01_no_declarada.lj --check
    echo $?

## Minuto 4 - Optimizacion

    ./lenguajito pruebas_propias/hito3/01_plegado.lj --tac
    ./lenguajito pruebas_propias/hito3/02_codigo_muerto.lj --tac

## Minuto 5 - Binario ELF

    file entrega_hito4/programa
    readelf -h entrega_hito4/programa
    ./entrega_hito4/programa

Explicar que el compilador transforma el codigo fuente
en AST, TAC, ensamblador y finalmente un binario ELF.
