#include "codegen.h"
#include "tac.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct Celda {
    char nombre[64];
    unsigned id;
    struct Celda *sig;
} Celda;

typedef struct {
    Celda *celdas;
    unsigned cantidad;
} Backend;

static unsigned celda(Backend *b, const char *nombre) {
    for (Celda *c = b->celdas; c; c = c->sig)
        if (!strcmp(c->nombre, nombre))
            return c->id;

    Celda *c = calloc(1, sizeof *c);
    if (!c) exit(1);

    snprintf(c->nombre, sizeof c->nombre,
             "%s", nombre);

    c->id = b->cantidad++;
    c->sig = b->celdas;
    b->celdas = c;

    return c->id;
}

static void cargar(Backend *b, const char *valor,
                   const char *reg) {
    char *fin;
    long long n = strtoll(valor, &fin, 10);

    if (*valor && !*fin) {
        printf("    movl $%d, %s\n",
               (int32_t)n, reg);
    } else {
        printf("    movl .LV%u(%%rip), %s\n",
               celda(b, valor), reg);
    }
}

static void guardar(Backend *b, const char *nombre) {
    printf("    movl %%eax, .LV%u(%%rip)\n",
           celda(b, nombre));
}

static int traducir(Backend *b, char *linea) {
    char destino[64], a[64], op[8], c[64];
    unsigned etiqueta;
    int fin = 0;

    if (sscanf(linea, "L%u:%n",
               &etiqueta, &fin) == 1 && fin > 0) {
        printf(".LJ%u:\n", etiqueta);
        return 0;
    }

    if (!strncmp(linea, "goto ", 5) &&
        sscanf(linea, "goto L%u", &etiqueta) == 1) {
        printf("    jmp .LJ%u\n", etiqueta);
        return 0;
    }

    if (!strncmp(linea, "ifFalso ", 8) &&
        sscanf(linea, "ifFalso %63s goto L%u",
               a, &etiqueta) == 2) {
        cargar(b, a, "%eax");
        puts("    testl %eax, %eax");
        printf("    je .LJ%u\n", etiqueta);
        return 0;
    }

    if (!strncmp(linea, "print ", 6) &&
        sscanf(linea, "print %63s", a) == 1) {
        cargar(b, a, "%esi");
        puts("    leaq .Lformato(%rip), %rdi");
        puts("    xorl %eax, %eax");
        puts("    call printf@PLT");
        return 0;
    }

    int n = sscanf(linea, "%63s = %63s %7s %63s",
                   destino, a, op, c);

    if (n == 4) {
        cargar(b, a, "%eax");
        cargar(b, c, "%ecx");

        if (!strcmp(op, "+"))
            puts("    addl %ecx, %eax");
        else if (!strcmp(op, "-"))
            puts("    subl %ecx, %eax");
        else if (!strcmp(op, "*"))
            puts("    imull %ecx, %eax");
        else if (!strcmp(op, "/")) {
            puts("    cltd");
            puts("    idivl %ecx");
        } else {
            const char *cc = NULL;

            if (!strcmp(op, "<")) cc = "l";
            else if (!strcmp(op, ">")) cc = "g";
            else if (!strcmp(op, "<=")) cc = "le";
            else if (!strcmp(op, ">=")) cc = "ge";
            else if (!strcmp(op, "==")) cc = "e";
            else if (!strcmp(op, "!=")) cc = "ne";

            if (!cc) return 1;

            puts("    cmpl %ecx, %eax");
            printf("    set%s %%al\n", cc);
            puts("    movzbl %al, %eax");
        }

        guardar(b, destino);
        return 0;
    }

    if (n == 2) {
        if (a[0] == '-' &&
            (a[1] < '0' || a[1] > '9')) {
            cargar(b, a + 1, "%eax");
            puts("    negl %eax");
        } else {
            cargar(b, a, "%eax");
        }

        guardar(b, destino);
        return 0;
    }

    return 1;
}

int generar_asm(const Ast *root) {
    FILE *tac = tmpfile();
    if (!tac) return 1;

    if (generar_tac_archivo(root, tac)) {
        fclose(tac);
        return 1;
    }

    rewind(tac);

    Backend b = {0};
    char linea[512];
    int error = 0;

    puts(".section .rodata");
    puts(".Lformato:");
    puts("    .string \"%d\\n\"");
    puts(".text");
    puts(".globl main");
    puts(".type main, @function");
    puts("main:");
    puts("    pushq %rbp");
    puts("    movq %rsp, %rbp");

    while (fgets(linea, sizeof linea, tac)) {
        if (traducir(&b, linea)) {
            fprintf(stderr, "TAC invalido: %s", linea);
            error = 1;
            break;
        }
    }

    puts("    xorl %eax, %eax");
    puts("    leave");
    puts("    ret");
    puts(".size main, .-main");
    puts(".bss");
    puts(".balign 4");

    for (Celda *c = b.celdas; c; c = c->sig)
        printf(".LV%u:\n    .zero 4\n", c->id);

    puts(".section .note.GNU-stack,\"\",@progbits");

    while (b.celdas) {
        Celda *c = b.celdas;
        b.celdas = c->sig;
        free(c);
    }

    fclose(tac);
    return error;
}
