
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void die(const char *msg) { perror(msg); _exit(1); }

int main(void) {
    pid_t pid = fork();
    if (pid < 0) die("fork");

    if (pid == 0) {
        execl("/bin/grep", "grep", "main", "test.txt", (char *)NULL);
        die("execl(/bin/grep)");
    } else {
        int st=0;
        if (waitpid(pid, &st, 0) < 0) die("waitpid");

        if (WIFEXITED(st)) {
            int code = WEXITSTATUS(st);
            if (code == 1) {
                fprintf(stderr, "[grep] no matches found\n");
            } else if (code == 2) {
                fprintf(stderr, "[grep] error occurred\n");
            }
        }
        printf("Parent process completed\n");
    }
    return 0;
}

