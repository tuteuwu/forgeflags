#ifndef FLAGS_H
#define FLAGS_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct
{
  int length;
  char *flags;
  bool *enabledFlags;
} FLAGS;

int FlagParse(FLAGS *flg, int *argc, char *argv[]);
FLAGS CreateFlags(size_t count);
void ClearFlags(FLAGS *flg);

#endif