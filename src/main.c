#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "hashmap.h"

typedef struct hm_bucket_t
{
    const char *key;
    int val;
    size_t hash;
    struct hm_bucket_t *next;
} hm_bucket_t;

typedef struct hm_t
{
    hm_bucket_t **buckets;
    size_t cap, len;
} hm_t;

size_t hash_fn(const char *key)
{
    size_t hash = 0;
    while (*key)
    {
        hash = (hash * 33) + *(key++);
    }
    return hash;
}

int main()
{
    srand(time(NULL));

    hm_t hm = {0};
    hm_init(&hm, hm_bucket_t);

    const char *keys[] = {
        "whatever1", "whatever2", "whatever3", "whatever4", "idk1", "idk2", "idk3", "ok1", "ok2", "ok3", "okbro"
    };

    int num_keys = sizeof(keys) / sizeof(keys[0]);

    printf("Insertions: \n");
    for (int i = 0; i < num_keys; i++)
    {
        int random_val = rand() % 1000;
        printf("%s: %d\n", keys[i], random_val);
        hm_insert(&hm, keys[i], random_val, hash_fn, hm_bucket_t);
    }

    printf("\n");

    hm_print("%s", "%d", &hm, hm_bucket_t);

    return 0;
}