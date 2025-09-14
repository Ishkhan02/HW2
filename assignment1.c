#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

static void die(const char *msg) {
    perror(msg);
    _exit(1);
}

int main(void) {
    pid_t pid = fork();
    if (pid < 0) die("fork");

    if (pid == 0) {
        // Child: replace with /bin/ls
        execl("/bin/ls", "ls", (char *)NULL);
        // If execl returns, it failed:
        die("execl(/bin/ls)");
    } else {
        // Parent: wait for the child to finish to ensure output order
        int status = 0;
        if (waitpid(pid, &status, 0) < 0) die("waitpid");
        if (WIFEXITED(status)) {
            // optional: check code
            int code = WEXITSTATUS(status);
            if (code != 0) {
                fprintf(stderr, "ls exited with code %d\n", code);
            }
        } else if (WIFSIGNALED(status)) {
            fprintf(stderr, "child terminated by signal %d\n", WTERMSIG(status));
        }

        printf("Parent process done\n");
        fflush(stdout);
    }
    return 0;
}

