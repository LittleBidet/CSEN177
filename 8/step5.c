#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct args {
        char *filename;
        int buffer_size;
};

void *copy_function(void *ptr) {
        struct args *arguments = (struct args *)ptr;
        char *buffer = malloc(arguments->buffer_size);
        FILE *fp_in = fopen(arguments->filename, "rb");
        
        char out_name[64];
        sprintf(out_name, "output_%lu.copy", (unsigned long)pthread_self());
        FILE *fp_out = fopen(out_name, "wb");
        
        int bytes;
        while ((bytes = fread(buffer, 1, arguments->buffer_size, fp_in)) > 0) {
                fwrite(buffer, 1, bytes, fp_out);
        }
        
        fclose(fp_in);
        fclose(fp_out);
        free(buffer);
        return NULL;
}

int main(int argc, char *argv[]) {
        int buffer_size = atoi(argv[2]);
        int num_threads = atoi(argv[3]);
        pthread_t threads[num_threads];
        struct args arguments;
        arguments.filename = argv[1];
        arguments.buffer_size = buffer_size;

        for (int i = 0; i < num_threads; i++) {
                pthread_create(&threads[i], NULL, copy_function, (void *)&arguments);
        }
        for (int i = 0; i < num_threads; i++) {
                pthread_join(threads[i], NULL);
        }
        return 0;
}