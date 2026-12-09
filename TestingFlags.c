#include <stdio.h>
#include <stdlib.h>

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
	ERROR_OUT err = {0};
	argv = analizeArgs(argv, argc, &f_list, &argc, &err);
	
	// Tests : 

	if(err.errorType != NO_ERROR)
	{
		char* errorText = "Unknown flag";
		if(err.errorType == NO_ARGUMENT) errorText = "No argument";

		printf("Error at: %s.\n %s\n", err.tokenValue, errorText);
		free(argv);
		return 1;
	}

	printf("Flag l long -> %s\n", f_long.enabled ? "true" : "false" );
	printf("Flag v verbose -> %s\n", f_verbose.enabled ? "true" : "false" );
	printf("Flag n name -> %s ; arg = %s\n", f_name.enabled ? "true" : "false", f_name.argument);

	for (int i = 0; i < argc; i++)
	{
		printf("Argv[%d] = %s\n", i, argv[i]);
	}


	free(argv);
  	return 0;
}
