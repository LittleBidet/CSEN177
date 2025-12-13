// lru.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int pageno;
    int age;
} ref_page;

int main(int argc, char *argv[]){
    int C_SIZE = atoi(argv[1]); 
    ref_page cache[C_SIZE]; 
    char pageCache[100]; 

    int i;
    int totalFaults = 0; 
    int counter = 0;
    
    for (i = 0; i < C_SIZE; i++){
         cache[i].pageno = -1;
         cache[i].age = 0;
    }

    while (fgets(pageCache, 100, stdin)){
        int page_num = atoi(pageCache); 
        int foundIndex = -1;
        counter++;
        for (i = 0; i < C_SIZE; i++){
            if (cache[i].pageno == page_num){
                foundIndex = i;
                break; 
            }
        }
        if (foundIndex != -1){
            cache[foundIndex].age = counter;
        } 
        else {
            printf("%d\n", page_num); 
            totalFaults++;

            int lruIndex = 0;
            int minAge = cache[0].age;
            
            for(i = 0; i < C_SIZE; i++){
                if(cache[i].pageno == -1){
                    lruIndex = i;
                    break;
                }
                if(cache[i].age < minAge){
                    minAge = cache[i].age;
                    lruIndex = i;
                }
            }

            cache[lruIndex].pageno = page_num;
            cache[lruIndex].age = counter;
        }
    }

    fprintf(stderr, "%d Total Page Faults\n", totalFaults);
    return 0;
}