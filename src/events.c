#include "events.h"

static size_t find_listeners(event_manager_t* em, const char *key)
{
    for (size_t i = 0; i < em->listeners_len; i++) {
        if (strncmp((&em->listeners[i])->key, key, sizeof((&em->listeners[i])->key)) == 0) 
            return i;
    }

    return (size_t)-1;
}

static size_t find_listener(event_listeners_t* el, const event_listener_fn lis)
{
    for (size_t i = 0; i < el->len; i++) {
        if (el->container[i] == lis) 
            return i;
    }

    return (size_t)-1;
}

static event_manager_t *g_events;

event_manager_t *events(void) {
    if(!g_events)
        g_events = event_manager_new();

    return g_events;
}

event_manager_t *events_new(void) {
    return (event_manager_t *)calloc(1, sizeof(event_manager_t));
}

void events_free(event_manager_t *em)
{
    if (em) free(em);
}

errno_code_t events_init(event_manager_t *em)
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
        em->events_cap = 0;
        return EINIT;
    }

    return OK;
}

void events_destroy(event_manager_t *em)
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

    size_t idx;
    if ((idx = find_listeners(em, name)) == (size_t)(-1)) {
        pthread_mutex_unlock(&em->lock);
        return;
    }

    const event_listeners_t *listeners = &em->listeners[idx];
    const size_t n = listeners->len;
    
    if(n == 0) {
        pthread_mutex_unlock(&em->lock);
        return;
    }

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

void events_flush(event_manager_t *em)
{
    if (!em) return;

    pthread_mutex_lock(&em->lock);
    if (em->events_len == 0) {
        pthread_mutex_unlock(&em->lock);
        return;
    }

    event_t *evs     = em->events;
    size_t   evs_len = em->events_len;

    em->events = (event_t *)malloc(sizeof(event_t) * 32);
    em->events_cap = em->events ? 32 : 0;
    em->events_len = 0;

    pthread_mutex_unlock(&em->lock);

    for (size_t i = 0; i < evs_len; i++)
        events_publish(em, evs[i].name, evs[i].data);

    for (size_t i = 0; i < evs_len; i++)
        free(evs[i].data);

    free(evs);
}

void events_subscribe(event_manager_t *em, const char *key, event_listener_fn fn)
{
    if (!em || !key || !fn) return;

    pthread_mutex_lock(&em->lock);

    size_t idx;
    if ((idx = find_listeners(em, key)) == (size_t)(-1)) {
        if(em->listeners_len >= em->listeners_cap) {
            size_t new_cap = em->listeners_cap ? em->listeners_cap * 2 : 32;

            event_listeners_t *nl = (event_listeners_t *)realloc(
                em->events, 
                sizeof(event_listeners_t) * new_cap
            );

            if(!nl) {
                pthread_mutex_unlock(&em->lock);
                return;
            }

            em->listeners = nl;
            em->listeners_cap = new_cap;
        }

        event_listeners_t *l = &em->listeners[em->listeners_len++];
        snprintf(l->key, sizeof(l->key), "%s", key);
        l->container = NULL;
        l->len = l->cap = 0;

        idx = em->listeners_len - 1;
    }

    event_listeners_t *listeners = &em->listeners[idx];

    if(listeners->len >= listeners->cap) {
        size_t new_cap = listeners->cap ? listeners->cap * 2 : 32;
        event_listener_fn *nl = (event_listener_fn *)realloc(
            listeners->container, 
            sizeof(event_listener_fn) * new_cap
        );

        if(!nl) {
            pthread_mutex_unlock(&em->lock);
            return;
        }

        listeners->container = nl;
        listeners->cap       = new_cap;
    }

    listeners->container[listeners->len++] = fn;

    pthread_mutex_unlock(&em->lock);
}

void events_unsubscribe(event_manager_t *em, const char *key, event_listener_fn fn)
{
    if (!em || !key || !fn) return;

    pthread_mutex_lock(&em->lock);

    size_t idx;
    if ((idx = find_listeners(em, key)) != (size_t)-1) {
        event_listeners_t *l = &em->listeners[idx];
        size_t w = 0;
        
        for (size_t j = 0; j < l->len; j++) {
            if (l->container[j] != fn) 
                l->container[w++] = l->container[j];
        }

        l->len = w;
    }

    pthread_mutex_unlock(&em->lock);
}
