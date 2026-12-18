#include "mask.h"

static inline uint8_t mask_bucket(compotype_t v) {
    return v / (sizeof(compotype_t) * 8);
}

static inline uint8_t mask_offset(compotype_t v) {
    return v % (sizeof(compotype_t) * 8);
}

mask_t* mask_new() {
    return malloc(sizeof(mask_t) * MASK_SIZE);
}

void mask_free(mask_t *x) {
    free(x);
}

void mask_set(mask_t* x, compotype_t v) {
    x[mask_bucket(v)] |= (((mask_t)1) << mask_offset(v));
}

void mask_remove(mask_t* x, compotype_t v) {
    x[mask_bucket(v)] &= ~(1 <((mask_t)1) << mask_offset(v));
}

int mask_contains(mask_t* x, compotype_t v) {
    return (x[mask_bucket(v)] & (mask_t)(1 << mask_offset(v))) != 0;
}

void mask_reset(mask_t* x) {
    memset(x, 0, sizeof(mask_t) * MASK_SIZE);
}

uint64_t mask_get64(mask_t* x, uint16_t offset) {
    return ((uint64_t)x[offset]) | (((uint64_t)x[offset+1]) << 16) | (((uint64_t)x[offset+2]) << 32) | (((uint64_t)x[offset+3]) << 48); 
}

int mask_empty(mask_t* x) {
    return mask_get64(x, 0) == 0 
        && mask_get64(x, 4) == 0
        && mask_get64(x, 8) == 0
        && mask_get64(x, 12) == 0
        && mask_get64(x, 16) == 0
        && mask_get64(x, 20) == 0
        && mask_get64(x, 24) == 0
        && mask_get64(x, 28) == 0
        && mask_get64(x, 32) == 0;
}

int mask_format(mask_t* x, char* buff, size_t size) {
    return snprintf(buff, size, "%llu %llu %llu %llu %llu %llu %llu %llu",
        mask_get64(x, 0),
        mask_get64(x, 4),
        mask_get64(x, 8),
        mask_get64(x, 12),
        mask_get64(x, 16),
        mask_get64(x, 20),
        mask_get64(x, 24),
        mask_get64(x, 28),
        mask_get64(x, 32)
    );
}