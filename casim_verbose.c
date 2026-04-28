#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int valid_bit;
    unsigned long long tag;
    int lru_counter;
} CacheLine;

typedef struct {
    CacheLine *lines;
} CacheSet;

typedef struct {
    CacheSet *sets;
    int S;
    int E;
    int B;
} Cache;

int global_time = 0;

int main() {
    printf("\n======================================================\n");
    printf(" CASIM-64: Live Trace Execution (Verbose Mode)\n");
    printf("======================================================\n");

    int s = 4; /* 16 sets */
    int b = 4; /* 16-byte blocks */
    int S = 1 << s; 
    int E = 2; /* 2-Way Associative */

    Cache myCache;
    myCache.sets = (CacheSet *)malloc(S * sizeof(CacheSet));
    for (int i = 0; i < S; i++) {
        myCache.sets[i].lines = (CacheLine *)malloc(E * sizeof(CacheLine));
        for (int j = 0; j < E; j++) {
            myCache.sets[i].lines[j].valid_bit = 0;
            myCache.sets[i].lines[j].lru_counter = 0;
        }
    }

    FILE *trace_file = fopen("test.trace", "r");
    if (trace_file == NULL) {
        printf("Error: Could not open test.trace!\n");
        return 1;
    }

    char operation;
    unsigned long long address;
    int size;
    int hits = 0, misses = 0, evictions = 0;

    while (fscanf(trace_file, " %c %llx,%d", &operation, &address, &size) == 3) {
        if (operation == 'I') continue;

        global_time++;
        unsigned long long set_index = (address >> b) & ((1 << s) - 1);
        unsigned long long tag = address >> (s + b);

        int hit = 0;
        int empty_line_index = -1;
        int lru_index = 0;
        int min_lru = myCache.sets[set_index].lines[0].lru_counter;

        /* Print what the CPU is requesting */
        printf("[TRACE %d] Requesting Addr: 0x%llX (Set: %llu, Tag: 0x%llX)...\n", global_time, address, set_index, tag);

        for (int i = 0; i < E; i++) {
            if (myCache.sets[set_index].lines[i].valid_bit == 1) {
                if (myCache.sets[set_index].lines[i].tag == tag) {
                    hit = 1;
                    hits++;
                    myCache.sets[set_index].lines[i].lru_counter = global_time;
                    printf("    -> CACHE HIT! (Found in Room %d. Timer updated to %d)\n", i, global_time);
                    break;
                }
                if (myCache.sets[set_index].lines[i].lru_counter < min_lru) {
                    min_lru = myCache.sets[set_index].lines[i].lru_counter;
                    lru_index = i;
                }
            } else if (empty_line_index == -1) {
                empty_line_index = i;
            }
        }

        if (!hit) {
            misses++;
            if (empty_line_index != -1) {
                myCache.sets[set_index].lines[empty_line_index].valid_bit = 1;
                myCache.sets[set_index].lines[empty_line_index].tag = tag;
                myCache.sets[set_index].lines[empty_line_index].lru_counter = global_time;
                printf("    -> CACHE MISS! (Loaded into empty Room %d. Timer set to %d)\n", empty_line_index, global_time);
            } else {
                evictions++;
                unsigned long long old_tag = myCache.sets[set_index].lines[lru_index].tag;
                myCache.sets[set_index].lines[lru_index].tag = tag;
                myCache.sets[set_index].lines[lru_index].lru_counter = global_time;
                printf("    -> CACHE MISS & EVICTION! (Room %d was full. Kicked out old Tag 0x%llX)\n", lru_index, old_tag);
            }
        }
    }

    fclose(trace_file);

    printf("\n======================================================\n");
    printf("FINAL RESULTS:\n");
    printf("Total Hits: %d\n", hits);
    printf("Total Misses: %d\n", misses);
    printf("Total Evictions: %d\n", evictions);
    printf("======================================================\n\n");

    for (int i = 0; i < S; i++) free(myCache.sets[i].lines);
    free(myCache.sets);

    return 0;
}
