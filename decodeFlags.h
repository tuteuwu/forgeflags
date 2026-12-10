#ifndef DECODE_FLAGS_H
#define DECODE_FLAGS_H

#include "forgeFlags.h"

char** getFlagsFromArgs(char* args[], int argc, FLAGS_LIST* list, int* ptrArgc, ERROR_OUT* errorOut);

#endif