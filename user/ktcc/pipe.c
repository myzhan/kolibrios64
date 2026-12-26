/*
 * This is an example program for sending a message through a "pipe".
 * Created by turbocat (Maxim Logaev) 2022.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>

#define MESSAGE_SIZE 12

int pipefd[2];
char* send_message = "HELLO PIPE!";

void tmain()
{
    char recv_message[MESSAGE_SIZE];
    if (_ksys_posix_read(pipefd[0], recv_message, MESSAGE_SIZE) != MESSAGE_SIZE) exit(1);
    if (_ksys_posix_read(pipefd[0], recv_message, 1) != 0) exit(1);
    if (_ksys_posix_close(pipefd[0])) exit(1);
    printf("RECV: %s\n", recv_message);
    assert(!strcmp(recv_message, send_message));
    puts("Successful pipe test");
    exit(0);
}

int main(void)
{
    if (_ksys_posix_pipe2(pipefd, 0)) {
        puts("Pipe creation error!");
        return 1;
    }
    long tid = _ksys_create_thread(tmain, NULL);
    if (tid < 0) {
        puts("Unable to create a new thread!");
        return 1;
    }
    printf("New thread created (TID=%ld)\n", tid);
    printf("SEND: %s\n", send_message);
    if (_ksys_posix_write(pipefd[1], send_message, MESSAGE_SIZE) != MESSAGE_SIZE) return 1;
    if (_ksys_posix_close(pipefd[1])) return 1;
    _ksys_exit();
    return 0;
}
