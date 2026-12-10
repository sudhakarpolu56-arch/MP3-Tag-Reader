
/*name:polu sudhakar
id:26018_370
project name:mp3 tag READER
start date:27/9/2026
end date:8/10/2026*/

#include <stdio.h>
#include <string.h>
#include "view.h"



int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage:\n");
        printf("  %s -v <filename>\n", argv[0]);
        printf("  %s -e <-t|-a|-A|-y|-g|-c> <filename> <value>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        printf("WE ARE IN VIEW OPERATION\n");
        view(argv[2]);
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
        {
            printf("Usage: %s -e <-t|-a|-A|-y|-g|-c> <filename> <value>\n", argv[0]);
            return 1;
        }

        char flag = argv[2][1]; // extract t/a/A/y/g/c
        printf("WE ARE IN EDIT OPERATION\n");
        edit_tags(argv[3], flag, argv[4]);
    }
    else if (strcmp(argv[1], "-h") == 0)
    {
        printf("\nMP3 TAG READER AND EDITOR\n");
        printf("-------------------------\n");
        printf("Usage:\n");
        printf("  %s -v <filename>                  View MP3 tags\n", argv[0]);
        printf("  %s -e -t <filename> <value>      Edit Title\n", argv[0]);
        printf("  %s -e -a <filename> <value>      Edit Artist\n", argv[0]);
        printf("  %s -e -A <filename> <value>      Edit Album\n", argv[0]);
        printf("  %s -e -y <filename> <value>      Edit Year\n", argv[0]);
        printf("  %s -e -g <filename> <value>      Edit Genre\n", argv[0]);
        printf("  %s -e -c <filename> <value>      Edit Composer\n", argv[0]);
        printf("  %s -h                            Help\n", argv[0]);
        printf("\n");
    }
    else
    {
        printf("Invalid operation: %s\n", argv[1]);
        printf("Use '%s -h' for help.\n", argv[0]);
    }
    

    return 0;
}
