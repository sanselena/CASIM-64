#include <stdio.h>
#include <stdlib.h>

/* CASIM-64: Phase 2 Data Structures */

/* This represents a single line in the cache */
typedef struct {
    int valid_bit;
    unsigned long long tag;
    int lru_counter;
} CacheLine;

/* This represents a Set, which holds an array of CacheLines */
typedef struct {
    CacheLine *lines;
} CacheSet;

/* This represents the entire Cache Simulator */
typedef struct {
    CacheSet *sets;
    int S; /* Number of sets */
    int E; /* Associativity (lines per set) */
    int B; /* Block size */
} Cache;

int main() {
    printf("\n========================================\n");
    printf("CASIM-64: Initialization Started...\n");
    printf("Proof of Life: Data structures successfully compiled!\n");
    printf("========================================\n\n");
    
    /* The trace parsing and simulation logic here next */
    
    return 0;
}
