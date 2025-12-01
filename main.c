#include <stdio.h>
#include <unistd.h>
int main(void) {
    int fd1[2];  //pipe 1
    int fd2[2];  //pipe 2
    if (pipe(fd1) == -1) {
        perror("pipe");
        return -1;
    }
    pid_t ritorno=fork();
    if (ritorno==-1) {
        perror("fork");
        return -1;
    }
    if (ritorno==0) {  //figlio
        int n;
        printf("Inserire un numero:");
        scanf(" %d", &n);
        write(fd1[1], &n, sizeof(int));
    }else {
        close(fd1[1]);
        int n;
        read(fd1[0], &n, sizeof(int));
    }
    return 0;
}