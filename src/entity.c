#include "entity.h"

entity_t entity_create(uint32_t id, uint8_t gen) {
    return ((uint64_t)gen << 32) | (uint64_t)id;
}

uint32_t entity_id(entity_t x) {
    return (uint32_t)(x & 0xFFFFFFFFu);
}

uint8_t entity_gen(entity_t x) {
    return (uint8_t)(x >> 32);
}