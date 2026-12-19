#ifndef ILIMBO_COMPONENTS_H
#define ILIMBO_COMPONENTS_H

#include <limbo/components.h>
#include <limbo/events.h>
#include <limbo/entities.h>
#include <limbo/compotypes.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct component_manager {
    void**  container[COMPOTYPE_SIZE];
    size_t  container_cap[COMPOTYPE_SIZE];
};

#endif