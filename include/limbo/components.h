#ifndef LIMBO_COMPONENTS_H
#define LIMBO_COMPONENTS_H

#include <stdint.h>
#include <stddef.h>

#include <limbo/errs.h>
#include <limbo/entity.h>
#include <limbo/compotype.h>
#include <limbo/component.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct component_manager component_manager_t;

component_manager_t* components(void);
component_manager_t* components_new(void);
void                 components_free(component_manager_t*);
errno_code_t         components_init(component_manager_t*);
void                 components_destroy(component_manager_t*);
errno_code_t         components_create(component_manager_t*, entity_t, compotype_t, component_t*);
errno_code_t         components_remove(component_manager_t*, component_t);
int                  components_alive(component_manager_t*, component_t);


#ifdef __cplusplus
}
#endif

#endif /* LIMBO_ENTITY_H */