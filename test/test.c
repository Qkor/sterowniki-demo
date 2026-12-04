#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define ITERATIONS 10000

int main(){
    fork(); 
    fork();

    int fd = open("/dev/demo_mutex", O_WRONLY);
    
    for (int i = 0; i < 10000; i++){
        write(fd, "1", 1);
    }
        
    close(fd);

    while (wait(NULL) > 0);

    return 0;
}