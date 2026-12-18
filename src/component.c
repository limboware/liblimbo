#include "component.h"

component_t component_create(entity_t e, compotype_t c) {
    return ((uint64_t)c << 40) | (uint64_t)e;
}

compotype_t component_type(component_t x) {
    return (compotype_t)(x >> 40);
}

entity_t component_entity(component_t x) {
    return (entity_t)(x & 0xFFFFFFFFFFu);
}