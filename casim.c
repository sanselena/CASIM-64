#include <stdio.h>
#include <stdlib.h>

/* --- DATA STRUCTURES --- */
typedef struct {
    int valid_bit;         /* 0 if empty, 1 if occupied */
    unsigned long long tag; /* The "ID card" of the data */
    int lru_counter;
} CacheLine;

typedef struct {
    CacheLine *lines;
} CacheSet;

typedef struct {
    CacheSet *sets;
    int S; /* Number of sets */
    int E; /* Associativity (lines per set) */
    int B; /* Block size */
} Cache;

/* --- PHASE 2: PROOF OF LIFE LOGIC --- */
int main() {
    printf("\n========================================\n");
    printf("CASIM-64: Midterm Baseline Test\n");
    printf("========================================\n");

    /* Define the hardware settings */
    /* s=4 means 16 sets. b=4 means 16-byte blocks. */
    int s = 4; 
    int b = 4;
    int S = 1 << s; /* Math translation: 2 to the power of 4 = 16 */
    int E = 1;      /* Direct-mapped cache (1 line per set) */

    printf("[*] Hardware configured: %d Sets, %d Line per set.\n", S, E);

    /* 2. Build the physical cache in memory */
    Cache myCache;
    myCache.sets = (CacheSet *)malloc(S * sizeof(CacheSet));
    
    /* Initialize the cache to be completely empty */
    for (int i = 0; i < S; i++) {
        myCache.sets[i].lines = (CacheLine *)malloc(E * sizeof(CacheLine));
        myCache.sets[i].lines[0].valid_bit = 0; /* 0 means empty! */
    }
    printf("[*] Cache memory successfully allocated.\n");

    /* 3. Let's process a fake memory address! */
    unsigned long long fake_address = 0x1A2B; /* A random hex address */
    printf("\n[*] CPU requested memory address: 0x%llX\n", fake_address);

    /* --- THE MAGIC BITWISE MATH --- */
    /* Get the Set Index (Where to look) */
    unsigned long long set_index = (fake_address >> b) & ((1 << s) - 1);
    
    /* Get the Tag (Who we are looking for) */
    unsigned long long tag = fake_address >> (s + b);

    printf("    -> Extracted Set Index: %llu\n", set_index);
    printf("    -> Extracted Tag: 0x%llX\n", tag);

    /* 4. Check the Cache (Hit or Miss?) */
    CacheLine *target_line = &myCache.sets[set_index].lines[0];

    if (target_line->valid_bit == 1 && target_line->tag == tag) {
        printf("\n[RESULT] CACHE HIT! The data was already there.\n");
    } else {
        printf("\n[RESULT] CACHE MISS! Data not found. Evicting and loading new data...\n");
        /* Update the cache so it's a "Hit" next time */
        target_line->valid_bit = 1;
        target_line->tag = tag;
    }

    printf("========================================\n\n");
/* --- THE SECOND VISIT --- */
    printf("\n[*] CPU requested the EXACT SAME address again: 0x%llX\n", fake_address);
    
    if (target_line->valid_bit == 1 && target_line->tag == tag) {
        printf("    [RESULT] CACHE HIT! The data was successfully stored previously.\n");
    } else {
        printf("    [RESULT] CACHE MISS! (Something went wrong...)\n");
    }
    /* Clean up memory */
    for (int i = 0; i < S; i++) {
        free(myCache.sets[i].lines);
    }
    free(myCache.sets);

    return 0;
}
