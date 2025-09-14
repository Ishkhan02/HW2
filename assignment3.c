#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void die(const char *msg) { perror(msg); _exit(1); }

int main(void) {
    pid_t pid = fork();
    if (pid < 0) die("fork");

    if (pid == 0) {
        execl("/bin/echo", "echo", "Hello from the child process", (char *)NULL);
        die("execl(/bin/echo)");
    } else {
        if (waitpid(pid, NULL, 0) < 0) die("waitpid");
        printf("Parent process done\n");
    }
    return 0;
}

