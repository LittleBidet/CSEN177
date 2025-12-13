#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
        int buffer_size = atoi(argv[2]);
        char *buffer = malloc(buffer_size);
        FILE *fp_in = fopen(argv[1], "rb");
        FILE *fp_out = fopen("output.copy", "wb");
        int bytes;
        while ((bytes = fread(buffer, 1, buffer_size, fp_in)) > 0){
                fwrite(buffer, 1, bytes, fp_out);
        }
        fclose(fp_in);
        fclose(fp_out);
        free(buffer);
        return 0;
}