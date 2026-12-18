#ifndef ILIMBO_COMPOTYPES_H
#define ILIMBO_COMPOTYPES_H

#include <limbo/compotypes.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct compotype_manager {
    compotype_allocator_fn *container;

    size_t len;
    size_t cap;
};

#endif