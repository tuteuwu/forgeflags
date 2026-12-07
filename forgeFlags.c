#include <string.h>
#include "forgeFlags.h"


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
    list->flags[list->count] = *flag;
    list->count++;
}