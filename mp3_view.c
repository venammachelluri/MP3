#include "mp3_header.h"

void view(struct MP3 *mp3)
{
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if (mp3->org_mp3_fptr == NULL)
    {
        printf(RED "ERROR: Unable to open MP3 file.\n" RESET);
        return;
    }

    print_tag_data(mp3->org_mp3_fptr);

    fclose(mp3->org_mp3_fptr);
}

void print_tag_data(FILE *org_mp3_fptr)
{
    char tag[5];
    int size;

    fseek(org_mp3_fptr, 10, SEEK_SET);

    printf(YELLOW "\n--------------- MP3 TAG DETAILS ---------------\n" RESET);

    for (int i = 0; i < 6; i++)
    {
        if (fread(tag, 1, 4, org_mp3_fptr) != 4)
            break;

        tag[4] = '\0';

        if (strcmp(tag, "TIT2") != 0 &&
            strcmp(tag, "TPE1") != 0 &&
            strcmp(tag, "TALB") != 0 &&
            strcmp(tag, "TYER") != 0 &&
            strcmp(tag, "TCON") != 0 &&
            strcmp(tag, "COMM") != 0)
        {
            break;
        }

        if (fread(&size, 4, 1, org_mp3_fptr) != 1)
            break;

        toggle_endianess(&size);

        fseek(org_mp3_fptr, 2, SEEK_CUR);

        if (size <= 0)
            break;

        char *data = calloc(size + 1 , sizeof(char));

        if (data == NULL)
        {
            printf(RED "ERROR: Memory allocation failed.\n" RESET);
            break;
        }

        if (fread(data, 1, size, org_mp3_fptr) != (size_t)size)
        {
            printf(RED "ERROR: Unable to read frame data.\n" RESET);
            free(data);
            break;
        }

        printf(MAGENTA "%-10s : " RESET, tag_to_name(tag));
        printf(CYAN "%s\n" RESET, data +1 );

        free(data);
    }
}
char *tag_to_name(char *tag)
{
    if (strcmp(tag, "TIT2") == 0)
        return "Title";

    else if (strcmp(tag, "TPE1") == 0)
        return "Artist";

    else if (strcmp(tag, "TALB") == 0)
        return "Album";

    else if (strcmp(tag, "TYER") == 0)
        return "Year";

    else if (strcmp(tag, "TCON") == 0)
        return "Genre";

    else if (strcmp(tag, "COMM") == 0)
        return "Comment";

    return "Unknown";
}

void toggle_endianess(int *size)
{
    char *ptr = (char *)size;
    char temp;

    temp = ptr[0];
    ptr[0] = ptr[3];
    ptr[3] = temp;

    temp = ptr[1];
    ptr[1] = ptr[2];
    ptr[2] = temp;
}