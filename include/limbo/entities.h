#ifndef LIMBO_ENTITIES_H
#define LIMBO_ENTITIES_H

#include <stdint.h>
#include <stddef.h>

#include <limbo/errs.h>
#include <limbo/mask.h>
#include <limbo/entity.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct entity_manager entity_manager_t;

entity_manager_t* entities(void);
entity_manager_t* entities_new(void);
void              entities_free(entity_manager_t*);
errno_code_t      entities_init(entity_manager_t*);
void              entities_destroy(entity_manager_t*);
errno_code_t      entities_create(entity_manager_t*, entity_t*);
errno_code_t      entities_remove(entity_manager_t*, entity_t); 
mask_t*           entities_mask(entity_manager_t*, entity_t);
int               entities_alive(entity_manager_t*, entity_t);
errno_code_t      entities_snap(entity_manager_t*, entity_t*, size_t);
size_t            entities_count(entity_manager_t*);

#ifdef __cplusplus
}
#endif

#endif /* LIMBO_EVENTS_H */
