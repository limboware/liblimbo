#include "compotypes.h"

static compotype_manager_t g_compotypes;

compotype_manager_t* compotypes(void) {
    return &g_compotypes;
}

compotype_manager_t* compotypes_new(void) {
    return calloc(1, sizeof(compotype_manager_t));
}

void compotypes_free(compotype_manager_t* x) {
    if(x) free(x);
}

errno_code_t compotypes_init(compotype_manager_t* x) {
    x->cap = 64;
    x->len = 0;
    x->container = calloc(x->cap, sizeof(compotype_allocator_fn));

    if(!x->container)
        return ENOMEM;

    return OK;
}

void compotypes_destroy(compotype_manager_t* x) {
    free(x->container);
    x->container = NULL;
}

errno_code_t compotypes_create(compotype_manager_t* x, compotype_allocator_fn allocFn, compotype_t* buff) {
    if((x->len + 1) >= COMPOTYPE_SIZE)
        return ENOMEM;

    if((x->len + 1) >= x->cap) {
        size_t ns = (x->cap) ? x->cap*2 : 64;
        if(ns > COMPOTYPE_SIZE)
            ns = COMPOTYPE_SIZE;

        compotype_allocator_fn* na;
        if(!(na = realloc(x->container, sizeof(compotype_allocator_fn) * ns)))
            return ENOMEM;
        
        x->container = na;
        x->cap = ns;
    }

    x->container[x->len++] = allocFn;

    *buff = x->len - 1;

    return OK;
}

int compotypes_alive(compotype_manager_t* x, compotype_t v) {
    return x->len > v;
}

void* compotypes_allocate(compotype_manager_t* x, compotype_t v) {
    return (compotypes_alive(x, v)) ? x->container[v]() : NULL;
}
