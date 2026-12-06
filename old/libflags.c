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

int DecodeFlags(size_t c, char *input, FLAGS *flg);
int FlagParse(FLAGS *flg, int *argc, char *argv[]);

FLAGS CreateFlags(size_t count){
  FLAGS f;
  f.length = count;
  f.flags = malloc(count * sizeof(char));
  f.enabledFlags = calloc(count, sizeof(bool));
  return f;
}

void ClearFlags(FLAGS *flg) {
  free(flg->flags);
  free(flg->enabledFlags);

  flg->flags = NULL;
  flg->enabledFlags = NULL;
  flg->length = 0;
}

int FlagParse(FLAGS *flg, int *argc, char *argv[]) {
  int j = 1;
  for (int i = 1; i < *argc; i++) {
    if (argv[i][0] == '-'){
      int result = DecodeFlags(strlen(argv[i]), argv[i], flg);
      if(result != 0) return result;
    } else {
      argv[j] = argv[i];
      j++;
    }
  }
  argv[j] = NULL;
  *argc = j;
  return 0;
}

int DecodeFlags(size_t c, char *input, FLAGS *flg) {
  for (int i = 1; i < c; i++){
    bool found = false;
    for (int j = 0; j < flg->length; j++){
      if(input[i] == flg->flags[j]){
        flg->enabledFlags[j] = true;
        found = true;
        break;
      }
    }
    if(!found)
      return 1;
  }
  return 0;
}