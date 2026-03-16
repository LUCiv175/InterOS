#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[1];


void sixfive(int fd){
    int n;
    int clean = 1;
    int number = 0;
    int digits = 0;
    while((n = read(fd, buf, sizeof(buf))) > 0) {
        char c = buf[0];
        if(c >= '0' && c <= '9'){
            number = number*10+(c-'0');
            digits++;
        }
        else if (strchr(" -\r\t\n./,", c) != 0){
            if(clean && digits>0 && (number%5==0 || number%6==0)){
                fprintf(1, "%d\n", number);
            }
            clean = 1;
            number = 0;
            digits = 0;
        }
        else{
            clean = 0;
        }
    }
    if(clean && digits>0 && (number%5==0 || number%6==0)){
        fprintf(1, "%d\n", number);
    }
}

int main(int argc, char *argv[]){
    if(argc <= 1){
        sixfive(0);
        exit(0);
    }
    int fd, i;

    for(i = 1; i < argc; i++){
        if((fd = open(argv[i], O_RDONLY)) < 0){
            fprintf(2, "sixfive: cannot open %s\n", argv[i]);
            exit(1);
        }
        sixfive(fd);
        close(fd);
    }
    exit(0);
}