#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "log.h"

void log_command(char *command) {
    FILE *LOG = fopen("log.txt", "a"); 
    fprintf(LOG, "%s\n", command);
    fclose(LOG);
}