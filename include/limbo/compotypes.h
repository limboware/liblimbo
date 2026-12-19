#ifndef LIMBO_COMPOTYPES_H
#define LIMBO_COMPOTYPES_H

#include <stdint.h>
#include <stddef.h>

#include <limbo/errs.h>
#include <limbo/mask.h>
#include <limbo/compotype.h>

#ifdef __cplusplus
extern "C" {
#endif

#define COMPOTYPE_SIZE MASK_SIZE*sizeof(mask_t)*8

typedef struct compotype_manager compotype_manager_t;

typedef void* (*compotype_allocator_fn) (void);
typedef void (*compotype_deallocator_fn) (void*);

compotype_manager_t* compotypes(void);
compotype_manager_t* compotypes_new(void);
void                 compotypes_free(compotype_manager_t*);
errno_code_t         compotypes_init(compotype_manager_t*);
void                 compotypes_destroy(compotype_manager_t*);
errno_code_t         compotypes_create(compotype_manager_t*, compotype_allocator_fn, compotype_deallocator_fn, compotype_t*);
int                  compotypes_alive(compotype_manager_t*, compotype_t);
void*                compotypes_allocate(compotype_manager_t*, compotype_t);
void                 compotypes_deallocate(compotype_manager_t*, compotype_t, void*);


#ifdef __cplusplus
}
#endif

#endif /* LIMBO_ENTITY_H */