#include <stdio.h>

#include "libflags.h"

int main(int argc, char *argv[])
{
  FLAGS newFlags;
  newFlags = CreateFlags(2);
  newFlags.flags[0] = 'l';
  newFlags.flags[1] = 'v';

  int out = FlagParse(&newFlags, &argc, argv);
  if (out != 0)
  {
    printf("Not valid Flags\n");
    return 1;
  }
  for (int i = 0; i < newFlags.length; i++)
  {
    printf("Flag: %c State: %s\n", newFlags.flags[i], newFlags.enabledFlags[i] ? "true" : "false");
  }
  for (int i = 0; i < argc; i++)
  {
    printf("Argv[%d]: %s\n", i, argv[i]);
  }

  ClearFlags(&newFlags);
  return 0;
}
