#ifndef FLAGS_H
#define FLAGS_H

#include <stdlib.h>
#include <stdbool.h>

typedef struct
{
    char shortFlag;
    char* longFlag;
    bool argEnabled;
    char* argument;
    bool enabled;
} FLAG;

typedef struct
{
    FLAG** flags;
    size_t count;
} FLAGS_LIST;


void startFlag(FLAG* flag, char shortFlag, char* longFlag, bool argsEnabled, bool startValue);
void addFlagToList(FLAGS_LIST* list, FLAG* flag);

char** analizeArgs(char* args[], int argc, FLAGS_LIST* list, int* ptrArgc);

#endif