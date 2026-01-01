/*
Name: Aakanksha Narayan Kshirsagar
Date: 18/11/2025
Description: This file stores all basic custom types used by the project.
*/

#ifndef TYPES_H
#define TYPES_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    e_success,
    e_failure
} Status;

typedef enum
{
    e_encode,
    e_decode,
    e_unsupported
} OperationType;

#endif
