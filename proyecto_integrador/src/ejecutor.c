#define _POSIX_C_SOURCE 200809L

#include "ejecutor.h"
#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

static int lanzar(char *const argumentos[]) {
    pid_t hijo = fork();

    if (hijo < 0) {
        perror("fork");
        return 1;
    }

    if (hijo == 0) {
        execvp(argumentos[0], argumentos);
        perror(argumentos[0]);
        _exit(127);
    }

    int estado;
    pid_t r;

    do {
        r = waitpid(hijo, &estado, 0);
    } while (r < 0 && errno == EINTR);

    if (r < 0) return 1;
    if (WIFEXITED(estado))
        return WEXITSTATUS(estado);

    if (WIFSIGNALED(estado))
        return 128 + WTERMSIG(estado);

    return 1;
}

int ejecutar_nativo(const Ast *root) {
    char carpeta[] = "/tmp/alvaro-lj-XXXXXX";

    if (!mkdtemp(carpeta)) {
        perror("mkdtemp");
        return 1;
    }

    char fuente[256], objeto[256], binario[256];

    snprintf(fuente, sizeof fuente,
             "%s/programa.s", carpeta);

    snprintf(objeto, sizeof objeto,
             "%s/programa.o", carpeta);

    snprintf(binario, sizeof binario,
             "%s/programa", carpeta);

    int rc = 1;
    int original = -1;
    int fd = -1;

    fflush(stdout);

    fd = open(fuente, O_CREAT | O_WRONLY | O_TRUNC,
              0600);

    if (fd < 0) goto limpiar;

    original = dup(STDOUT_FILENO);

    if (original < 0) goto limpiar;

    if (dup2(fd, STDOUT_FILENO) < 0)
        goto limpiar;

    close(fd);
    fd = -1;

    int generado = generar_asm(root);
    int escritura = fflush(stdout);

    if (dup2(original, STDOUT_FILENO) < 0)
        goto limpiar;

    close(original);
    original = -1;

    if (generado || escritura == EOF)
        goto limpiar;

    char *ensamblar[] = {
        "as", "--64", "-o", objeto, fuente, NULL
    };

    char *enlazar[] = {
        "gcc", "-o", binario, objeto, NULL
    };

    char *ejecutar[] = {
        binario, NULL
    };

    rc = lanzar(ensamblar);

    if (!rc) rc = lanzar(enlazar);
    if (!rc) rc = lanzar(ejecutar);

limpiar:

    if (fd >= 0) close(fd);

    if (original >= 0) {
        dup2(original, STDOUT_FILENO);
        close(original);
    }

    unlink(fuente);
    unlink(objeto);
    unlink(binario);
    rmdir(carpeta);

    return rc;
}
