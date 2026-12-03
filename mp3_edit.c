#include "mp3_header.h"


#include "mp3_header.h"

int is_edit_tag(char *option, char *tag)
{
    if (strcmp(option, "-t") == 0 && strcmp(tag, "TIT2") == 0)
        return 1;
    else if (strcmp(option, "-a") == 0 && strcmp(tag, "TPE1") == 0)
        return 1;
    else if (strcmp(option, "-A") == 0 && strcmp(tag, "TALB") == 0)
        return 1;
    else if (strcmp(option, "-y") == 0 && strcmp(tag, "TYER") == 0)
        return 1;
    else if (strcmp(option, "-C") == 0 && strcmp(tag, "TCON") == 0)
        return 1;
    else if (strcmp(option, "-c") == 0 && strcmp(tag, "COMM") == 0)
        return 1;

    return 0;
}

void edit(struct MP3 *mp3)
{
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");
    mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");

    if (mp3->org_mp3_fptr == NULL || mp3->dup_mp3_fptr == NULL)
    {
        printf(RED "ERROR: Unable to open MP3 file.\n" RESET);

        if (mp3->org_mp3_fptr != NULL)
            fclose(mp3->org_mp3_fptr);

        if (mp3->dup_mp3_fptr != NULL)
            fclose(mp3->dup_mp3_fptr);

        return;
    }

    // COPY ID3 HEADER
    char header[10];

    if (fread(header, 1, 10, mp3->org_mp3_fptr) != 10)
    {
        printf(RED "ERROR: Unable to read ID3 header.\n" RESET);
        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);
        remove("temp.mp3");
        return;
    }

    // CHECK ID3V2.3 FORMAT
    if (memcmp(header, "ID3", 3) != 0 || header[3] != 3)
    {
        printf(RED "ERROR: Only ID3v2.3 files are supported.\n" RESET);
        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);
        remove("temp.mp3");
        return;
    }

    fwrite(header, 1, 10, mp3->dup_mp3_fptr);

    // GET ORIGINAL ID3 TAG SIZE
    unsigned int tag_size;

    tag_size = ((unsigned char)header[6] << 21) |
               ((unsigned char)header[7] << 14) |
               ((unsigned char)header[8] << 7) |
               (unsigned char)header[9];

    long tag_end = 10 + tag_size;

    // STORE NEW ID3 TAG SIZE
    unsigned int new_tag_size = 0;

    int edited = 0;
    int error = 0;

    while (ftell(mp3->org_mp3_fptr) < tag_end)
    {
        char tag[5];
        unsigned int size;
        unsigned char size_bytes[4];
        char flags[2];

        // READ FRAME ID
        if (fread(tag, 1, 4, mp3->org_mp3_fptr) != 4)
            break;

        tag[4] = '\0';

        // CHECK FOR PADDING
        if (tag[0] == '\0')
            break;

        // READ ORIGINAL FRAME SIZE
        if (fread(size_bytes, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            error = 1;
            break;
        }

        size = ((unsigned int)size_bytes[0] << 24) |
               ((unsigned int)size_bytes[1] << 16) |
               ((unsigned int)size_bytes[2] << 8) |
               (unsigned int)size_bytes[3];

        // READ FRAME FLAGS
        if (fread(flags, 1, 2, mp3->org_mp3_fptr) != 2)
        {
            error = 1;
            break;
        }

        // CHECK FRAME SIZE
        if (size > tag_end - ftell(mp3->org_mp3_fptr))
        {
            error = 1;
            break;
        }

        // ALLOCATE MEMORY FOR FRAME DATA
        char *data = calloc(size ? size : 1, 1);

        if (data == NULL)
        {
            error = 1;
            break;
        }

        if (fread(data, 1, size, mp3->org_mp3_fptr) != size)
        {
            free(data);
            error = 1;
            break;
        }

        if (is_edit_tag(mp3->edit_option, tag))
        {
            unsigned int new_size;

            // CALCULATE NEW FRAME SIZE
            if (strcmp(tag, "COMM") == 0)
            {
                if (size < 4)
                {
                    free(data);
                    error = 1;
                    break;
                }

                // COMMENT FRAME:
                // ENCODING + LANGUAGE + EMPTY DESCRIPTION + NEW TEXT
                new_size = strlen(mp3->changing_text) + 5;

                // WRITE FRAME ID
                fwrite(tag, 1, 4, mp3->dup_mp3_fptr);

                // WRITE NEW FRAME SIZE
                unsigned char new_size_bytes[4];

                new_size_bytes[0] = (new_size >> 24) & 0xFF;
                new_size_bytes[1] = (new_size >> 16) & 0xFF;
                new_size_bytes[2] = (new_size >> 8) & 0xFF;
                new_size_bytes[3] = new_size & 0xFF;

                fwrite(new_size_bytes, 1, 4, mp3->dup_mp3_fptr);

                // WRITE FLAGS
                fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

                // WRITE ENCODING BYTE (ISO-8859-1)
                fputc(0, mp3->dup_mp3_fptr);

                // WRITE ORIGINAL LANGUAGE
                fwrite(data + 1, 1, 3, mp3->dup_mp3_fptr);

                // WRITE EMPTY DESCRIPTION
                fputc(0, mp3->dup_mp3_fptr);

                // WRITE NEW COMMENT
                fwrite(mp3->changing_text, 1,
                       strlen(mp3->changing_text), mp3->dup_mp3_fptr);
            }
            else
            {
                if (size < 1)
                {
                    free(data);
                    error = 1;
                    break;
                }

                new_size = strlen(mp3->changing_text) + 1;

                // WRITE FRAME ID
                fwrite(tag, 1, 4, mp3->dup_mp3_fptr);

                // WRITE NEW FRAME SIZE
                unsigned char new_size_bytes[4];

                new_size_bytes[0] = (new_size >> 24) & 0xFF;
                new_size_bytes[1] = (new_size >> 16) & 0xFF;
                new_size_bytes[2] = (new_size >> 8) & 0xFF;
                new_size_bytes[3] = new_size & 0xFF;

                fwrite(new_size_bytes, 1, 4, mp3->dup_mp3_fptr);

                // WRITE FLAGS
                fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

                // WRITE ENCODING BYTE
                fwrite(data, 1, 1, mp3->dup_mp3_fptr);

                // WRITE NEW TEXT
                fwrite(mp3->changing_text, 1,
                       strlen(mp3->changing_text), mp3->dup_mp3_fptr);
            }

            new_tag_size += 10 + new_size;
            edited = 1;
        }
        else
        {
            // COPY UNCHANGED FRAME
            fwrite(tag, 1, 4, mp3->dup_mp3_fptr);
            fwrite(size_bytes, 1, 4, mp3->dup_mp3_fptr);
            fwrite(flags, 1, 2, mp3->dup_mp3_fptr);
            fwrite(data, 1, size, mp3->dup_mp3_fptr);

            new_tag_size += 10 + size;
        }

        free(data);
    }

    if (error || !edited)
    {
        if (!edited)
            printf(RED "ERROR: Requested tag not found.\n" RESET);
        else
            printf(RED "ERROR: Problem reading MP3 frames.\n" RESET);

        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);
        remove("temp.mp3");
        return;
    }

    // UPDATE ID3 HEADER SIZE
    unsigned char new_header_size[4];

    new_header_size[0] = (new_tag_size >> 21) & 0x7F;
    new_header_size[1] = (new_tag_size >> 14) & 0x7F;
    new_header_size[2] = (new_tag_size >> 7) & 0x7F;
    new_header_size[3] = new_tag_size & 0x7F;

    // MOVE TO HEADER SIZE POSITION
    fseek(mp3->dup_mp3_fptr, 6, SEEK_SET);

    // WRITE UPDATED HEADER SIZE
    fwrite(new_header_size, 1, 4, mp3->dup_mp3_fptr);

    // MOVE TO END OF TEMP FILE
    fseek(mp3->dup_mp3_fptr, 0, SEEK_END);

    // MOVE ORIGINAL FILE POINTER TO AUDIO DATA
    fseek(mp3->org_mp3_fptr, tag_end, SEEK_SET);

    // COPY REMAINING AUDIO DATA
    char buffer[1024];
    size_t bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer),
                          mp3->org_mp3_fptr)) > 0)
    {
        if (fwrite(buffer, 1, bytes, mp3->dup_mp3_fptr) != bytes)
        {
            error = 1;
            break;
        }
    }

    // CHECK FOR READ ERROR
    if (ferror(mp3->org_mp3_fptr))
        error = 1;

    // CLOSE BOTH FILES
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);

    if (error)
    {
        printf(RED "ERROR: Unable to copy MP3 audio data.\n" RESET);
        remove("temp.mp3");
        return;
    }

    // REPLACE ORIGINAL MP3 FILE WITH TEMP FILE
    if (rename("temp.mp3", mp3->mp3_filename) == 0)
    {
        printf(GREEN "MP3 TAG UPDATED SUCCESSFULLY!\n" RESET);
    }
    else
    {
        perror("rename");
    }
}
