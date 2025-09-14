
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

static void die(const char *msg) { perror(msg); _exit(1); }

static pid_t spawn(const char *path, const char *arg0) {
    pid_t pid = fork();
    if (pid < 0) die("fork");
    if (pid == 0) {
        execl(path, arg0, (char *)NULL);
        die("execl");
    }
    return pid;
}

static void wait_ok(pid_t pid) {
    int st=0;
    if (waitpid(pid, &st, 0) < 0) die("waitpid");
    if (WIFEXITED(st) && WEXITSTATUS(st) != 0)
        fprintf(stderr, "%s exited with %d\n", "child", WEXITSTATUS(st));
}

int main(void) {
    pid_t c1 = spawn("/bin/ls", "ls");
    wait_ok(c1);

    pid_t c2 = spawn("/bin/date", "date");
    wait_ok(c2);

    printf("Parent process done\n");
    return 0;
}

