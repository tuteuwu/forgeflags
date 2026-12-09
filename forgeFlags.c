#include "forgeFlags.h"
#include "decodeFlags.h"

void startFlag(FLAG* flag, char shortFlag, char* longFlag, bool argsEnabled, bool startValue)
{
    flag->shortFlag = shortFlag;
    flag->longFlag = longFlag;
    flag->argEnabled = argsEnabled;
    flag->enabled = startValue;
}


void addFlagToList(FLAGS_LIST* list, FLAG* flag)
{
    list->flags = realloc(list->flags, (list->count + 1) * sizeof(FLAG));
    list->flags[list->count] = flag;
    list->count++;
}

char** analizeArgs(char* args[], int argc, FLAGS_LIST* list, int* ptrArgc, ERROR_OUT* errorOut)
{
    return getFlagsFromArgs(args, argc, list, ptrArgc, errorOut);
}