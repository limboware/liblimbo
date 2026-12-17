#ifndef LIMBO_ERRS_H
#define LIMBO_ERRS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    OK       =  0,
    EINVAL   = -1,
    ENOMEM   = -2,
    EINIT    = -3,
    EINTL    = -4
} errno_code_t;

#ifdef __cplusplus
}
#endif

#endif