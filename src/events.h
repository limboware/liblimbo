#ifndef ILIMBO_EVENTS_H
#define ILIMBO_EVENTS_H

#include <limbo/events.h>

#include <pthread.h>

typedef struct {
    char key[32];

    event_listener_fn* container;
    size_t             len;
    size_t             cap;
} event_listeners_t;

typedef struct {
    char  name[32];
    void* data;
    size_t size;
} event_t;

struct event_manager {
    event_listeners_t* listeners;
    size_t             listeners_len;
    size_t             listeners_cap;

    event_t*           events;
    size_t             events_len;
    size_t             events_cap;

    pthread_mutex_t  lock;
};


static event_listeners_t *find_listeners(event_manager_t *em, const char *key)
{
    
    for (size_t i = 0; i < em->listeners_len; i++) {
        if (strncmp(em->listeners[i].key, key, sizeof(em->listeners[i].key)) == 0) 
            return &(em->listeners[i]);
    }

    return NULL;
}

static event_manager_t *g_events;

event_manager_t *events(void) {
    if(!g_events)
        g_events = event_manager_new();

    return g_events;
}

event_manager_t *event_manager_new(void) {
    return (event_manager_t *)calloc(1, sizeof(event_manager_t));
}

void event_manager_free(event_manager_t *em)
{
    if (em) free(em);
}

errno_code_t event_manager_init(event_manager_t *em)
{
    if (!em) 
        return EINVAL;

    memset(em, 0, sizeof(event_manager_t));

    em->events = (event_t *)malloc(sizeof(event_t) * 32);

    if (!em->events) 
        return ENOMEM;
    
    em->events_cap = 32;

    if (pthread_mutex_init(&em->lock, NULL) != 0) {
        free(em->events);
        em->events = NULL;
        return EINIT;
    }

    return OK;
}

void event_manager_destroy(event_manager_t *em)
{
    if (!em) return;

    pthread_mutex_lock(&em->lock);

    for (size_t i = 0; i < em->listeners_len; i++) {
        free(em->listeners[i].key);
        free(em->listeners[i].container);
    }
    
    free(em->listeners);

    em->listeners = NULL;
    em->listeners_len = em->listeners_cap = 0;

    for (size_t i = 0; i < em->events_len; i++) {
        em->events[i].name[0] = 0;
        free(em->events[i].data);
    }

    free(em->events);

    em->events = NULL;
    em->events_len = em->events_cap = 0;

    pthread_mutex_unlock(&em->lock);

    pthread_mutex_destroy(&em->lock);
}

void events_publish_async(event_manager_t *em, const char *name, void *data, size_t size)
{
    if (!em || !name || (data != NULL && size > 0) || (data == NULL && size == 0)) return;

    void *pbuff = NULL;

    if(data) {
        if(!(pbuff = malloc(size)))
            return;

        memcpy(pbuff, data, size);
    }

    pthread_mutex_lock(&em->lock);

    if (em->events_len >= em->events_cap) {
        size_t new_cap = em->events_cap ? em->events_cap * 2 : 32;
        
        event_t *ne = (event_t *)realloc(em->events, sizeof(event_t) * new_cap);

        if (!ne) {
            pthread_mutex_unlock(&em->lock);
            // free(name_copy);
            // free(data_copy);
            return;
        }

        em->events = ne;
        em->events_cap = new_cap;
    }

    event_t *ev = &em->events[em->events_len++];
    snprintf(ev->name, sizeof(ev->name), "%s", name);
    ev->data = pbuff;
    ev->size = size;

    pthread_mutex_unlock(&em->lock);
}

void events_publish(event_manager_t *em, const char *name, void *data)
{
    if (!em || !name) return;

    pthread_mutex_lock(&em->lock);

    event_listeners_t *listeners;
    if (!(listeners = find_listeners(em, name)) || listeners->len == 0) {
        pthread_mutex_unlock(&em->lock);
        return;
    }

    const size_t n = listeners->len;

    event_listener_fn *fns;
    if (!(fns = (event_listener_fn *)malloc(sizeof(event_listener_fn) * n))) {
        pthread_mutex_unlock(&em->lock);
        return;
    }

    for (size_t i = 0; i < n; i++) 
        fns[i] = listeners->container[i];

    pthread_mutex_unlock(&em->lock);

    for (size_t i = 0; i < n; i++) 
        fns[i](name, data);

    free(fns);
}

#endif