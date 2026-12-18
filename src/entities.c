#include "entities.h"

static inline size_t find_entity(entity_t* ents, entity_t v, size_t len) {
    for(size_t i = 0; i < len; i++)
        if(ents[i] == v)
            return i;

    return (size_t)(-1);
}

static entity_manager_t g_entities;

entity_manager_t* entities(void) {
    return &g_entities;
}

entity_manager_t* entities_new(void) {
    return (entity_manager_t *)calloc(1, sizeof(entity_manager_t));
}

void entities_free(entity_manager_t* x) {
    if(x) free(x);
}

errno_code_t entities_init(entity_manager_t* x) {
    if (!x) return EINVAL;

    memset(x, 0, sizeof(entity_manager_t));

    x->ents_cap = 64;
    x->ents = calloc(x->ents_cap, sizeof(entity_t));

    if (!x->ents) 
        return ENOMEM;

    x->cap = 64;
    x->gens = calloc(x->cap, sizeof(uint8_t));
    if (!x->gens) { 
        free(x->ents); 
        x->ents = NULL; 
        return ENOMEM; 
    }

    x->free_cap = 64;
    x->free = calloc(x->free_cap, sizeof(uint32_t));
    if (!x->free) { 
        free(x->ents); 
        free(x->gens); 
        x->ents = NULL;
        x->gens = NULL; 
        return ENOMEM; 
    }

    x->masks = calloc(x->cap, sizeof(mask_t *));
    if (!x->masks) {
        free(x->ents); 
        free(x->gens); 
        free(x->free);
        x->ents = NULL;
        x->gens = NULL;
        x->free = NULL;
        return ENOMEM;
    }

    return OK;
}

void entities_destroy(entity_manager_t* x) {
    for(size_t i = 0; i < x->len; i++) {
        mask_free(x->masks[i]);
    }

    free(x->masks);
    free(x->ents);
    free(x->gens);
    free(x->free);
}

errno_code_t entities_create(entity_manager_t* x, entity_t* buff) {
    uint32_t id;
    if(x->free_len > 0)
        id = x->free[x->free_len - 1];
    else if((x->len + 1) == (uint32_t)-1)
        return ENOMEM;
    else id = x->len;

    if((x->ents_len + 1) >= x->ents_cap) {
        size_t nc = x->cap ? x->cap * 2 : 64;

        entity_t* ne;
        if((ne = realloc(x->ents, sizeof(entity_t) * nc)) == NULL)
            return ENOMEM;
        
        x->ents = ne;
        x->ents_cap = nc;
    }

    if(x->free_len == 0) {
        if((x->len + 1) >= x->cap) {
            size_t nc = x->cap ? x->cap * 2 : 64;

            uint8_t *ng;
            if((ng = realloc(x->gens, sizeof(uint8_t) * nc)) == NULL)
                return ENOMEM;
            
            mask_t** nm;
            if((nm = realloc(x->masks, sizeof(mask_t*) * nc)) == NULL)
                return ENOMEM; 

            x->gens = ng;
            x->masks = nm;
            x->cap = nc;
        }

        x->len++;
        x->masks[id] = mask_new();
    }

    if(x->free_len > 0)
        x->free[--x->free_len] = 0;

    x->ents[x->ents_len++] = entity_create(id, x->gens[id]);

    *buff = x->ents[x->ents_len-1];

    return OK;
}

errno_code_t entities_remove(entity_manager_t* x, entity_t v) {
    if(!entities_alive(x, v))
        return EINVAL;

    uint32_t id = entity_id(v);

    if((x->free_len + 1) >= x->free_cap) {
        size_t ns = (x->free_len) ? x->free_len*2 : 64;
        uint32_t* nf;
        if(!(nf = realloc(x->free, sizeof(uint32_t) * ns)))
            return ENOMEM;

        x->free = nf;
        x->free_cap = ns;
    }

    x->gens[id]++;
    mask_reset(x->masks[id]);
    x->free[x->free_len++] = id;

    size_t ind;
    if((ind = find_entity(x->ents, v, x->ents_len)) != (size_t)(-1)) {
        if(ind != x->ents_len - 1)
            x->ents[ind] = x->ents[x->ents_len - 1];

        x->ents_len--;
    }

    return OK;
} 

mask_t* entities_mask(entity_manager_t* x, entity_t v) {
    return (entities_alive(x, v)) ? x->masks[entity_id(v)] : NULL;
}

int entities_alive(entity_manager_t* x, entity_t v) {
    return (x->len > entity_id(v) && x->gens[entity_id(v)] == entity_gen(v)); 
}

size_t entities_count(entity_manager_t* x) {
    return x->ents_len;
}

errno_code_t entities_snap(entity_manager_t* x, entity_t* buff, size_t count) {
    memcpy(buff, x->ents, sizeof(entity_t) * count);
    return OK;
}