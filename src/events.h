#ifndef ILIMBO_EVENTS_H
#define ILIMBO_EVENTS_H

#include <limbo/events.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>

typedef struct event_listeners {
    char key[32];

    event_listener_fn* container;
    size_t             len;
    size_t             cap;
} event_listeners_t;

typedef struct event {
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

#endif