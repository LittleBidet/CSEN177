// sec_chance.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int pageno;
    int bit;
} ref_page;

int main(int argc, char *argv[]){
    int C_SIZE = atoi(argv[1]); 
    ref_page cache[C_SIZE]; 
    char pageCache[100]; 

    int i;
    int totalFaults = 0; 
    int pointer = 0;
    
    for (i = 0; i < C_SIZE; i++){
         cache[i].pageno = -1;
         cache[i].bit = 0;
    }

    while (fgets(pageCache, 100, stdin)){
        int page_num = atoi(pageCache); 
        int foundIndex = -1;

        // 1. SEARCH
        for (i = 0; i < C_SIZE; i++){
            if (cache[i].pageno == page_num){
                foundIndex = i;
                break; 
            }
        }

        if (foundIndex != -1){
            cache[foundIndex].bit = 1;
        } 
        else {
            printf("%d\n", page_num); 
            totalFaults++;

            while(1){
                if(cache[pointer].pageno == -1){
                    cache[pointer].pageno = page_num;
                    cache[pointer].bit = 0;
                    pointer = (pointer + 1) % C_SIZE;
                    break;
                }
                if(cache[pointer].bit == 1){
                    cache[pointer].bit = 0;
                    pointer = (pointer + 1) % C_SIZE;
                } else {
                    cache[pointer].pageno = page_num;
                    cache[pointer].bit = 0;
                    pointer = (pointer + 1) % C_SIZE;
                    break;
                }
            }
        }
    }

    fprintf(stderr, "%d Total Page Faults\n", totalFaults);
    return 0;
}