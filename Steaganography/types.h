#ifndef TYPES_H
#define TYPES_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    e_success,   // value is 0
    e_failure  // value is 1
} Status;

typedef enum
{
    d_success,  // value is 0
    d_failure  // value is 1
} De_Status;

typedef enum
{
    e_encode, // value is 0
    e_decode,  // value is 1
    e_unsupported  // value is 2
} OperationType;

#endif
