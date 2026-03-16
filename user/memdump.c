#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Implement your function here!
void memdump(char *fmt, char *data) {
    while (*fmt!='\0'){
        switch (*fmt)
        {
        case 'i':
            printf("%d\n", *((uint32 *) data));
            data += 4;
            break;
        
        case 'p':
            printf("%lx\n", *((uint64 *) data));
            data += 8;
            break;
        
        case 'h':
            printf("%d\n", *((uint16 *) data));
            data += 2;
            break;

        case 'c':
            printf("%c\n", *((char *) data));
            data+=1;
            break;
        
        case 's':
            char *str = *((char **) data);
            printf("%s\n", str);
            data+=8;
            break;
        
        case 'S':
            printf("%s\n", data);
            data += strlen(data) + 1;
            break;
        
        default:
            exit(1);
            break;
        }
        fmt+=1;
    }

    
}

// =====================================================================
// DO NOT MODIFY MAIN: it simulates the laboratory's automatic tests
// =====================================================================
int main(int argc, char *argv[]) {
    // If no arguments are passed, run the professor's examples
    if (argc == 1) {
        printf("Example 1:\n");
        int ex1[] = {61810, 2025};
        memdump("ii", (char *)ex1);

        printf("Example 2:\n");
        char *ex2 = "a string";
        memdump("s", (char *)&ex2);

        printf("Example 3:\n");
        memdump("S", "another");

        printf("Example 4:\n");
        struct {
            uint64 p;
            int i;
            short h;
            char c;
        } ex4;
        ex4.p = (uint64)&ex4; // Dummy pointer
        ex4.i = 1819438967;
        ex4.h = 100;
        ex4.c = 'z';
        memdump("pihc", (char *)&ex4);

        printf("\nExample 5:\n");
        memdump("Sccccc", "hello\0world");

        exit(0);
    }

    // If a format is passed, read the "raw" data from standard input
    // (Simulates the behavior of: echo deadc0de | memdump hhcccc)
    if (argc == 2) {
        char buf[512];
        int n = 0;
        int cc;
        
        // Read from the pipe as long as there is data
        while ((cc = read(0, buf + n, sizeof(buf) - n)) > 0) {
            n += cc;
        }
        if (n < 0) {
            fprintf(2, "memdump: read error\n");
            exit(1);
        }
        
        // Call your function
        memdump(argv[1], buf);
        exit(0);
    }

    fprintf(2, "Usage: %s [format]\n", argv[0]);
    exit(1);
}