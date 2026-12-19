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
    
    if(!(x->allocators = calloc(x->cap, sizeof(compotype_allocator_fn))))
        return ENOMEM;

    if(!(x->deallocators = calloc(x->cap, sizeof(compotype_deallocator_fn)))) {
        free(x->allocators);
        x->allocators = NULL;
        return ENOMEM;
    }

    return OK;
}

void compotypes_destroy(compotype_manager_t* x) {
    free(x->allocators);
    free(x->deallocators);

    x->allocators = NULL;
    x->deallocators = NULL;
}

errno_code_t compotypes_create(compotype_manager_t* x, compotype_allocator_fn allocFn, compotype_deallocator_fn deallocFn, compotype_t* buff) {
    if((x->len + 1) >= COMPOTYPE_SIZE)
        return ENOMEM;

    if((x->len + 1) >= x->cap) {
        size_t ns = x->cap+64;

        if(ns > COMPOTYPE_SIZE)
            ns = COMPOTYPE_SIZE;

        compotype_allocator_fn* na;
        if(!(na = realloc(x->allocators, sizeof(compotype_allocator_fn) * ns)))
            return ENOMEM;
        
        compotype_deallocator_fn* nd;
        if(!(nd = realloc(x->deallocators, sizeof(compotype_deallocator_fn) * ns)))
            return ENOMEM;
        
        x->allocators = na;
        x->deallocators = nd;
        x->cap = ns;
    }

    x->allocators[x->len] = allocFn;
    x->deallocators[x->len] = deallocFn;

    x->len++;

    *buff = x->len - 1;

    return OK;
}

int compotypes_alive(compotype_manager_t* x, compotype_t v) {
    return x->len > v;
}

void* compotypes_allocate(compotype_manager_t* x, compotype_t v) {
    return (compotypes_alive(x, v)) ? x->allocators[v]() : NULL;
}

void compotypes_deallocate(compotype_manager_t* x, compotype_t v, void* data) {
    if(x->deallocators[v] != NULL)
        x->deallocators[v](data);
}