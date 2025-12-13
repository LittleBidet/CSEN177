#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        return 1;
    }

    int cacheSize = atoi(argv[1]);
    int *frames = (int *)malloc(cacheSize * sizeof(int));
    
    for (int i = 0; i < cacheSize; i++) {
        frames[i] = -1;
    }

    char pageCache[100];
    int totalRequests = 0;
    int totalFaults = 0;
    int currentIndex = 0;

    while (fgets(pageCache, 100, stdin)) {
        int page_num = atoi(pageCache);
        totalRequests++;

        int found = 0;
        for (int i = 0; i < cacheSize; i++) {
            if (frames[i] == page_num) {
                found = 1;
                break;
            }
        }

        if (!found) {
            totalFaults++;
            frames[currentIndex] = page_num;
            currentIndex = (currentIndex + 1) % cacheSize;
        }
    }

    printf("Total Requests: %d\n", totalRequests);
    printf("Total Page Faults: %d\n", totalFaults);
    printf("Page Fault Rate: %.2f%%\n", ((float)totalFaults / totalRequests) * 100);

    free(frames);
    return 0;
}