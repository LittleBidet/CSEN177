// fifo.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int pageno;
} ref_page;

int main(int argc, char *argv[]){
int C_SIZE = atoi(argv[1]);
ref_page cache[C_SIZE];
char pageCache[100];

int i;
int totalFaults = 0;
int placeInArray = 0;

for (i = 0; i < C_SIZE; i++){
        cache[i].pageno = -1;
}

while (fgets(pageCache, 100, stdin)){
int page_num = atoi(pageCache);
int foundInCache = 0;

for (i = 0; i < C_SIZE; i++){
        if (cache[i].pageno == page_num){
        foundInCache = 1;
        break; 
        }
}

if (foundInCache == 0){
        printf("%d\n", page_num);
        totalFaults++;
        
        cache[placeInArray].pageno = page_num;
        placeInArray = (placeInArray + 1) % C_SIZE;
}
}

fprintf(stderr, "%d Total Page Faults\n", totalFaults);
return 0;
}