// test_input_gen.c
#include <stdio.h>
#include <stdlib.h>

#define MAX_PAGE_NUMBER 100
#define NUM_REQUESTS 100

int main(int argc, char *argv[]) {
    
    FILE *fp;
    char buffer [sizeof(int)];
    int i;
    
    fp = fopen("testInput.txt", "w");
    for (i=0; i < NUM_REQUESTS; i++){
        sprintf(buffer, "%d\n", rand() % MAX_PAGE_NUMBER);
        fputs(buffer, fp);
    }
    fclose(fp);
    return 0;
}