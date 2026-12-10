#include <stdio.h>
#include <string.h>
#include "view.h"


void edit_tags(char *file_name, char choice, char *value)
{
    FILE *source, *destination;
    unsigned char id3_header[10], frame_id[5], frame_size[4], frame_flags[2], encode;
    char content[200];
    int update_done = 0;

    source = fopen(file_name, "rb");
    if (!source) { printf("ERROR: Unable to open file\n"); return; }

    destination = fopen("temp.mp3", "wb");
    if (!destination) { printf("ERROR: Unable to create temp file\n"); fclose(source); return; }

    fread(id3_header, 1, 10, source);
    fwrite(id3_header, 1, 10, destination);

    for (int count = 0; count < 6; count++)
    {
        unsigned int frame_length;
        unsigned int modified_length;
        unsigned char modified_size[4];
        int match = 0;

        if (fread(frame_id, 1, 4, source) != 4) break;
        frame_id[4] = '\0';

        fread(frame_size, 1, 4, source);
        frame_length = ((unsigned int)frame_size[0] << 24) |
                       ((unsigned int)frame_size[1] << 16) |
                       ((unsigned int)frame_size[2] << 8) |
                       frame_size[3];

        fread(frame_flags, 1, 2, source);
        fread(&encode, 1, 1, source);

        // Match choice to frame
        if (choice == 't' && strcmp((char *)frame_id, "TIT2") == 0) 
            match = 1;
        else if (choice == 'a' && strcmp((char *)frame_id, "TPE1") == 0) 
            match = 1;
        else if (choice == 'A' && strcmp((char *)frame_id, "TALB") == 0)
            match = 1;
        else if (choice == 'y' && strcmp((char *)frame_id, "TYER") == 0)
            match = 1;
        else if (choice == 'g' && strcmp((char *)frame_id, "TCON") == 0) 
            match = 1;
        else if (choice == 'c' && strcmp((char *)frame_id, "COMM") == 0) 
            match = 1;

        if (!match)
        {
            fwrite(frame_id, 1, 4, destination);
            fwrite(frame_size, 1, 4, destination);
            fwrite(frame_flags, 1, 2, destination);
            fwrite(&encode, 1, 1, destination);

            if (frame_length > 1)
            {
                fread(content, 1, frame_length - 1, source);
                fwrite(content, 1, frame_length - 1, destination);
            }
        }
        else
        {
            modified_length = strlen(value) + 1;
            modified_size[0] = (modified_length >> 24) & 0xFF;
            modified_size[1] = (modified_length >> 16) & 0xFF;
            modified_size[2] = (modified_length >> 8) & 0xFF;
            modified_size[3] = modified_length & 0xFF;

            fwrite(frame_id, 1, 4, destination);
            fwrite(modified_size, 1, 4, destination);
            fwrite(frame_flags, 1, 2, destination);
            fwrite(&encode, 1, 1, destination);
            fwrite(value, 1, strlen(value), destination);

            if (frame_length > 1)
                fseek(source, frame_length - 1, SEEK_CUR);

            update_done = 1;
        }
    }

    // Copy rest of file
    {
        unsigned char block[1024];
        size_t read_count;
        while ((read_count = fread(block, 1, sizeof(block), source)) > 0)
            fwrite(block, 1, read_count, destination);
    }

    fclose(source);
    fclose(destination);

    if (update_done)
    {
        remove(file_name);
        rename("temp.mp3", file_name);

        printf("\n==========================================\n");
        printf("       Tag updated successfully\n");
        printf("==========================================\n");

        printf("\nUpdated Tag:\n");
        switch (choice)
        {
            case 't': printf("Title   : %s\n", value); break;
            case 'a': printf("Artist  : %s\n", value); break;
            case 'A': printf("Album   : %s\n", value); break;
            case 'y': printf("Year    : %s\n", value); break;
            case 'g': printf("Genre   : %s\n", value); break;
            case 'c': printf("Comment : %s\n", value); break;
        }
    }
    else
    {
        remove("temp.mp3");
        printf("\nSelected tag not found\n");
    }
}
