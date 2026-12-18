#ifndef LIMBO_ENTITY_H
#define LIMBO_ENTITY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t entity_t;

entity_t entity_create(uint32_t id, uint8_t gen);
uint32_t entity_id(entity_t x);
uint8_t entity_gen(entity_t x);

#ifdef __cplusplus
}
#endif

#endif /* LIMBO_ENTITY_H */