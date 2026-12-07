#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "forgeFlags.h"

typedef enum
{
    SHORT_FLAG,
    LONG_FLAG,
    ARGUMENT,
    OTHER,
} T_TYPE;

typedef struct 
{
    char* value;
    T_TYPE type;
} TOKEN;

TOKEN* TokenizeArgs(char* args[], int argc)
{
    TOKEN* t = malloc(argc * sizeof(TOKEN));

    for (int i = 0; i < argc; i++)
    {
        t[i].value = args[i];
    }

    return t;
}

void decodeShortFlag(TOKEN* tokens, int where, FLAGS_LIST* list)
{
    int findedArgs = 0;
    int count = strlen(tokens[where].value);
    for (int i = 1; i < count; i++)
    {
        for (int j = 0; j < list->count; j++)
        {
            if (list->flags[j].shortFlag == tokens[where].value[i])
            {
                list->flags[j].enabled = true;
                if (list->flags[j].argEnabled)
                {
                    list->flags[j].argument = tokens[where + 1 + findedArgs].value;
                    tokens[where + 1 + findedArgs].type = ARGUMENT;
                }
            }
        }
    }
}

void analizeTokens(TOKEN* tokens, int count, FLAGS_LIST* list)
{
    for (int i = 0; i < count; i++)
    {
        if (tokens[i].type != ARGUMENT && tokens[i].type != OTHER )
        {
            if (tokens[i].value[0] == '-')
            {
                if (tokens[i].value[1] == '-')
                {
                   // Decode long flag

                   tokens[i].type = LONG_FLAG;
                } else 
                {
                    // Decode Short Flags
                    decodeShortFlag(tokens, i, list);
                    tokens[i].type = SHORT_FLAG;
                }
            } else
            {
                tokens[i].type = OTHER;
            }
        }
    }
}


void getFlagsFromArgs()
{
    
}
