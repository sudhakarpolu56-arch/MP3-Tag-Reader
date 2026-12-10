#include <stdio.h>
#include <string.h>
#include "view.h"

// Helper function to swap bytes for size
static void swap(unsigned int *size)
{
    char *ptr = (char *)size;

    char temp = *(ptr);
    *(ptr) = *(ptr + 3);
    *(ptr + 3) = temp;

    temp = *(ptr + 1);
    *(ptr + 1) = *(ptr + 2);
    *(ptr + 2) = temp;
}


void view(char *filename)
{
    FILE *mp3_fp = fopen(filename, "rb");
    if (!mp3_fp)
    {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    fseek(mp3_fp, 10, SEEK_SET);

    char Tag[5];
    unsigned int size = 0;
    char data_cont[256];

    // Initialize all tags
    char title[256] = "Not found";
    char artist[256] = "Not found";
    char album[256] = "Not found";
    char year[256] = "Not found";
    char composer[256] = "Not found";
    char genre[256] = "Not found";

    for (int i = 0; i < 6; i++)
    {
        fread(Tag, 4, 1, mp3_fp);
        Tag[4] = '\0';

        fread(&size, 4, 1, mp3_fp);
        fseek(mp3_fp, 3, SEEK_CUR);

        swap(&size);

        //fseek(mp3_fp, 1, SEEK_CUR);

        fread(data_cont, size - 1, 1, mp3_fp);
        data_cont[size - 1] = '\0';

        if (strcmp(Tag, "TIT2") == 0) 
            strcpy(title, data_cont);
        else if (strcmp(Tag, "TPE1") == 0) 
            strcpy(artist, data_cont);
        else if (strcmp(Tag, "TALB") == 0) 
            strcpy(album, data_cont);
        else if (strcmp(Tag, "TYER") == 0) 
            strcpy(year, data_cont);
        else if (strcmp(Tag, "COMM") == 0) 
            strcpy(composer, data_cont);
        else if (strcmp(Tag, "TCON") == 0) 
            strcpy(genre, data_cont);
    }

    fclose(mp3_fp);

    // Print all six tags in order
    printf("Title    : %s\n", title);
    printf("Artist   : %s\n", artist);
    printf("Album    : %s\n", album);
    printf("Year     : %s\n", year);
    printf("Composer : %s\n", composer);
    printf("Genre    : %s\n", genre);
}

