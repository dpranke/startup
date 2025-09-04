#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char **argv) {
    int ret;

    uint64_t now = clock_gettime_nsec_np(CLOCK_REALTIME);

    const char* var = getenv("START");
    if (var) {
        // Running as the started process.
        uint64_t start = atoll(var);
        uint64_t delay = now - start;
        printf("start %.6f secs\n", delay / 1e9);
        return 0;
    }

    // Running as the starting process.
    char envvar[128];
    sprintf(envvar, "START=%lld", now);
    putenv(envvar);

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Forked (child) process.

        // execvp() should normally not return.
        execvp(argv[1], argv+1);

        perror("execvp failed");
        return 1;
    }

    // Forking (parent) process.

    uint64_t spawn = clock_gettime_nsec_np(CLOCK_REALTIME);
    printf("spawn %.6f secs\n", (spawn - now) / 1e9);

    int status;
    pid_t wait_pid_ret;
    wait_pid_ret = waitpid(pid, &status, 0);
    if (wait_pid_ret != pid) {
        perror("waitpid failed");
    }

    uint64_t end = clock_gettime_nsec_np(CLOCK_REALTIME);
    printf("total %.6f secs\n", (end - now) / 1e9);

    return status;
}


