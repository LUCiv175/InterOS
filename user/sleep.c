#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    if(argc <= 1){
        fprintf(2, "Error: 1 argument needed\n");
        exit(1);
    }
    int time = atoi(argv[1]);
    pause(time);
    exit(0);
}