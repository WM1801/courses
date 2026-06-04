#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Использование: %s \"<command>\"\n", argv[0]);
        return 1;
    }

    FILE *f = popen(argv[1], "r");
    if (!f) {
        perror("popen");
        return 1;
    }

    FILE *o = fopen("log.txt", "w");
    if (!o) {
        perror("fopen");
        pclose(f); // ⚠️ обязательно закрываем дескриптор перед выходом
        return 1;
    }

    char buf[BUFSIZ];
    size_t len;

    while ((len = fread(buf, 1, sizeof(buf), f)) > 0) {
        // Единообразный вывод через stdio (можно заменить на write(STDOUT_FILENO, ...)
        if (fwrite(buf, 1, len, stdout) != len) {
            perror("write to stdout");
            break;
        }
        if (fwrite(buf, 1, len, o) != len) {
            perror("write to log.txt");
            break;
        }
    }

    fclose(o);
    int status = pclose(f);
    if (status == -1) {
        perror("pclose");
    } else if (WIFEXITED(status)) {
        fprintf(stderr, "[debug] дочерний процесс завершился с кодом: %d\n", WEXITSTATUS(status));
    }

    return 0;
}