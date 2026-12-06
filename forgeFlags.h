#ifndef FLAGS_H
#define FLAGS_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct
{
    char shortFlag;
    char* longFlag;
    char* argument;
    bool enabled;
} FLAG;





#endif