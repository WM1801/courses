#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    // Создаём ВСЕ каналы в A заранее
    int pipeAB[2], pipeBC[2], pipeCA[2];
    pipe(pipeAB);  // A -> B
    pipe(pipeBC);  // B -> C
    pipe(pipeCA);  // C -> A

    pid_t pidB = fork();
    if (pidB == 0) {
        // === Процесс B ===
        close(pipeAB[1]);  // не пишет в свой вход
        close(pipeBC[0]);  // не читает из своего выхода
        close(pipeCA[0]); close(pipeCA[1]); // B не участвует в C->A

        char buf[256];
        int n = read(pipeAB[0], buf, sizeof(buf)-1);
        if (n > 0) {
            buf[n] = '\0';
            fprintf(stderr, "B получил: %s", buf);
            // Передаём C
            write(pipeBC[1], buf, n);
        }
        close(pipeAB[0]);
        close(pipeBC[1]);
        exit(0);
    }

    pid_t pidC = fork();
    if (pidC == 0) {
        // === Процесс C ===
        close(pipeBC[1]);  // не пишет в свой вход
        close(pipeCA[0]);  // не читает из своего выхода
        close(pipeAB[0]); close(pipeAB[1]); // C не участвует в A->B

        char buf[256];
        int n = read(pipeBC[0], buf, sizeof(buf)-1);
        if (n > 0) {
            buf[n] = '\0';
            fprintf(stderr, "C получил: %s", buf);
            // Отправляем ОБРАТНО A
            write(pipeCA[1], buf, n);
        }
        close(pipeBC[0]);
        close(pipeCA[1]);
        exit(0);
    }

    // === Процесс A ===
    close(pipeAB[0]);  // не читает из своего выхода
    close(pipeCA[1]);  // не пишет в свой вход
    close(pipeBC[0]); close(pipeBC[1]); // A не участвует в B->C

    // Запускаем круг: A -> B
    const char *msg = "Круг завершён!\n";
    write(pipeAB[1], msg, strlen(msg));
    close(pipeAB[1]);

    // Ждём возврата от C
    char buf[256];
    int n = read(pipeCA[0], buf, sizeof(buf)-1);
    if (n > 0) {
        buf[n] = '\0';
        fprintf(stderr, "A получил обратно: %s", buf);
    }
    close(pipeCA[0]);

    waitpid(pidB, NULL, 0);
    waitpid(pidC, NULL, 0);
    return 0;
}