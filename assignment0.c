#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static void die(const char *msg) {
    perror(msg);
    _exit(1);
}

int main(void) {
    printf("A0: parent start PID=%d\n", getpid());
    fflush(stdout);

    for (int i = 1; i <= 3; i++) {  // three sequential forks
        pid_t pid = fork();
        if (pid < 0) die("fork");

        // Both parent and child execute this:
        printf(" after fork #%d: I am PID=%d, PPID=%d, fork_ret=%ld\n",
               i, getpid(), getppid(), (long)pid);
        fflush(stdout);
    }

    // Keep processes alive briefly so you can inspect with pstree/ps
    sleep(2);
    return 0;
}

