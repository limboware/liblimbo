#ifndef LIMBO_COMPONENT_H
#define LIMBO_COMPONENT_H

#include <stdint.h>

#include <limbo/entity.h>
#include <limbo/compotype.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t component_t;

component_t component_create(entity_t, compotype_t);
compotype_t component_type(component_t);
entity_t component_entity(component_t);

#ifdef __cplusplus
}
#endif

#endif