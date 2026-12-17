#ifndef LIMBO_EVENTS_H
#define LIMBO_EVENTS_H

#include <stdint.h>
#include <stddef.h>

#include <limbo/errs.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*event_listener_fn)(const char *name, void *data);

typedef struct event_manager event_manager_t;

event_manager_t* events(void);
event_manager_t* event_manager_new(void);
void             event_manager_free(event_manager_t *em);
errno_code_t     event_manager_init(event_manager_t *em);
void             event_manager_destroy(event_manager_t *em);
void             events_publish(event_manager_t *em,const char *name, void *data);
void             events_publish_async(event_manager_t *em, const char *name, void *data, size_t size);
void             events_flush(event_manager_t *em);
size_t           events_pending_count(event_manager_t *em);
uint64_t         events_subscribe(event_manager_t *em, const char *key, event_listener_fn fn);
void             events_unsubscribe(event_manager_t *em, uint64_t id);

#ifdef __cplusplus
}
#endif

#endif /* LIMBO_EVENTS_H */
