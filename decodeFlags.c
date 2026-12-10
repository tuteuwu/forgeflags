#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "forgeFlags.h"

typedef enum
{
    NULL_FLAG,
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
    TOKEN* t = calloc(argc, sizeof(TOKEN));

    for (int i = 0; i < argc; i++)
    {
        t[i].value = args[i];
    }

    return t;
}

ERROR_OUT decodeShortFlag(TOKEN* tokens, int where, FLAGS_LIST* list, int t_count)
{
    ERROR_OUT out = {
        .errorType = NO_ERROR,
        .tokenValue = tokens[where].value,
    };
    bool flagFinded = false;
    int findedArgs = 0;
    int count = strlen(tokens[where].value);
    if(count < 2)
    {
        out.errorType = UNKNOWN_FLAG;
        return out;
    }
    for (int i = 1; i < count; i++)
    {
        flagFinded = false;
        for (int j = 0; j < list->count; j++)
        {
            if (list->flags[j]->shortFlag == tokens[where].value[i])
            {
                flagFinded = true;
                list->flags[j]->enabled = true;
                if (list->flags[j]->argEnabled)
                {
                    if (where + 1 + findedArgs < t_count){
                        list->flags[j]->argument = tokens[where + 1 + findedArgs].value;
                        tokens[where + 1 + findedArgs].type = ARGUMENT;
                        findedArgs++;
                    } else
                    {
                        out.errorType = NO_ARGUMENT;
                        return out;
                    }
                    
                }
            }
        }
        if (!flagFinded)
        {
            out.errorType = UNKNOWN_FLAG;
            return out;
        }
    }
    
    return out;
}

ERROR_OUT decodeLongFlag(TOKEN* tokens, int where, FLAGS_LIST* list, int t_count)
{
    ERROR_OUT out = {
        .errorType = NO_ERROR,
        .tokenValue = tokens[where].value,
    };
    bool flagFinded = false;
    int t_Length = strlen(tokens[where].value);
    char* tokenString = malloc(
        sizeof(char) *
        ( t_Length - 1 )
    );
    for (int i = 2; i < t_Length; i++)
    {
        tokenString[i - 2] = tokens[where].value[i];
    }
    tokenString[t_Length - 2] = '\0';
    for (int i = 0; i < list->count; i++)
    {
        if (strcmp(tokenString, list->flags[i]->longFlag) == 0)
        {
            flagFinded = true;
            list->flags[i]->enabled = true;
            if (list->flags[i]->argEnabled)
            {
                if (where + 1 < t_count)
                {
                    list->flags[i]->argument = tokens[where + 1].value;
                    tokens[where + 1].type = ARGUMENT;
                } else
                {
                    out.errorType = NO_ARGUMENT;
                    out.tokenValue = tokens[where].value;
                    goto DECODE_LONG_FLAG_OUT;
                }
            }
        }
    }
    if (!flagFinded) out.errorType = UNKNOWN_FLAG;
DECODE_LONG_FLAG_OUT:
    free(tokenString);
    return out;
}

ERROR_OUT analizeTokens(TOKEN* tokens, int count, FLAGS_LIST* list)
{
    ERROR_OUT out = {
        .errorType = NO_ERROR,
        .tokenValue = NULL,
    };
    for (int i = 0; i < count && out.errorType == NO_ERROR; i++)
    {
        if (tokens[i].type != ARGUMENT && tokens[i].type != OTHER )
        {
            if (tokens[i].value[0] == '-')
            {
                if (tokens[i].value[1] == '-')
                {
                    out = decodeLongFlag(tokens, i, list, count);
                    tokens[i].type = LONG_FLAG;
                } else 
                {
                    out = decodeShortFlag(tokens, i, list, count);
                    tokens[i].type = SHORT_FLAG;
                }
            } else
            {
                tokens[i].type = OTHER;
            }
        }
    }
    return out;
}

TOKEN* getTokensByType(TOKEN* tokens, int count, T_TYPE type, int* coincidences)
{
    TOKEN* buffer = NULL;
    *coincidences = 0;
    for (int i = 0; i < count; i++)
    {
        if (tokens[i].type == type)
        {
            (*coincidences)++;
            buffer = realloc(buffer, *coincidences * sizeof(TOKEN));
            buffer[*coincidences - 1] = tokens[i];
        }
    }
    return buffer;
}

char** getFlagsFromArgs(char* args[], int argc, FLAGS_LIST* list, int* ptrArgc, ERROR_OUT* errorOut)
{
    char** out;
    TOKEN* tokens = TokenizeArgs(args, argc);

    *errorOut = analizeTokens(tokens, argc, list);
    TOKEN* t_others = getTokensByType(tokens, argc, OTHER, ptrArgc);
    out = malloc(*ptrArgc * sizeof(char*));

    for (int i = 0; i < *ptrArgc; i++)
    {
        out[i] = t_others[i].value;
    }
    free(t_others);
    free(tokens);
    return out;
}
