#include "components.h"

static component_manager_t g_components;

component_manager_t* components(void) {
    return &g_components;
}

component_manager_t* components_new(void) {
    return calloc(1, sizeof(component_manager_t));
}

void components_free(component_manager_t* x) {
    if(x) free(x);
}

errno_code_t components_init(component_manager_t* x) {
    memset(x->container, 0, sizeof(x->container));
    memset(x->container_cap, 0, sizeof(x->container_cap));

    return OK;
}

void components_destroy(component_manager_t* x) {
    for(compotype_t i = 0; i < COMPOTYPE_SIZE; i++) {
        if(x->container[i] != NULL) {
            events_publish(events(), "components.free", (compotype_t*)(&i));
            free(x->container[i]);
        }
    }
}

// @param e - must be alive
errno_code_t components_create(component_manager_t* x, entity_t e, compotype_t t, component_t* buff) {
    size_t id = entity_id(e);

    if(id >= x->container_cap[e]) {
        size_t ns = id - x->container_cap[e];

        void* nc;
        if(!(nc = realloc(x->container[e], ns)))
            return ENOMEM;

        x->container[e] = nc;
        x->container_cap[e] = ns;
    }

    // must be deallocated before (on components_remove)
    if(x->container[e][id] != NULL)
        return EINVAL;
        
    if(!(x->container[e][id] = compotypes_allocate(compotypes(), t)))
        return ENOMEM;

    mask_set(entities_mask(entities(), e), t);

    *buff = component_create(e, t);

    return OK;
}

errno_code_t components_remove(component_manager_t* x, component_t v) {
    if(!components_alive(x, v))
        return EINVAL;

    compotypes_deallocate(compotypes(), component_type(v), x->container[component_type(v)][entity_id(component_entity(v))]);

    x->container[component_type(v)][entity_id(component_entity(v))] = NULL;

    mask_remove(entities_mask(entities(), component_entity(v)), component_type(v));

    return OK;
}

int components_alive(component_manager_t* x, component_t v) {
    return (x->container_cap[component_type(v)] > entity_id(component_entity(v))
        && x->container[component_type(v)][entity_id(component_entity(v))] != NULL
        && entities_alive(entities(), component_entity(v)));
}