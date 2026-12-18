#ifndef ILIMBO_ENTITIES_H
#define ILIMBO_ENTITIES_H

#include <limbo/entities.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct entity_manager {
    entity_t*         ents;
    size_t            ents_cap;
    size_t            ents_len;

    
    uint8_t*          gens;
    mask_t**          masks;
    size_t            cap;
    size_t            len;
    
    uint32_t*         free;
    size_t            free_len;
    size_t            free_cap;
};

#endif