#ifndef LIMBO_COMPONENT_MASK_H
#define LIMBO_COMPONENT_MASK_H

#include <stdint.h>
#include <stddef.h>

#include <limbo/compotype.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MASK_SIZE 32

typedef uint16_t mask_t;

mask_t* mask_new(void);
void mask_set(mask_t* x, compotype_t v);
int  mask_contains(mask_t* x, compotype_t v);
void mask_remove(mask_t* x, compotype_t v);
void mask_reset(mask_t* x);
int  mask_empty(mask_t* x);
int  mask_format(mask_t*, char *, size_t);
void mask_free(mask_t*);

#ifdef __cplusplus
}
#endif

#endif /* LIMBO_COMPONENT_MASK_H */