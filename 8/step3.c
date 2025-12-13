#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
        int buffer_size = atoi(argv[2]);
        char *buffer = malloc(buffer_size);
        FILE *fp;
        fp = fopen(argv[1], "rb");
        while (fread(buffer, 1, buffer_size, fp)){
        }
        fclose(fp);
        free(buffer);
        return 0;
}