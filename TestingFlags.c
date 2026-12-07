#include <stdio.h>

#include "forgeFlags.h"

FLAG f_long;
FLAG f_verbose;
FLAG f_name;

FLAGS_LIST f_list = {0};

void initFlags()
{
	startFlag(&f_long, 'l', "long", false, false);
	startFlag(&f_verbose, 'v', "verbose", false, false);
	startFlag(&f_name, 'n', "name", true, false);

	addFlagToList(&f_list, &f_long);
	addFlagToList(&f_list, &f_verbose);
	addFlagToList(&f_list, &f_name);
}

int main(int argc, char *argv[])
{
	initFlags();

  	return 0;
}
