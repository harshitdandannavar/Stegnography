#include <stdio.h>
#include "types.h"
#include "common.h"
#include "decode.h"
#include <string.h>

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo)
{
    // check whether the . is present
    char *ptr = strchr(argv[2], '.');
    // if yes the check for.bmp
    if (ptr != NULL && strcmp(ptr, ".bmp") == 0)
    {
        // if .bmp is present stego_image_fname=argv[2];
        decinfo->stego_image_fname = argv[2];
    }
    else
    {
        e_failure;
    }
    if (argv[3] != NULL)
    {
        // if you argv[3]is present than copy it to output file name
        strcpy(decinfo->output_image_fname, strtok(argv[3], "."));
    }
    else
    {
        // if not then set default name as output
        strcpy(decinfo->output_image_fname, "output");
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decinfo)
{
    // open required files
    if (open_decode_files(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Unable to open files\n");

        // return e_failure
        return e_failure;
    }

    // skip bmp header
    if (skip_bmp_header(decinfo->fptr_stego_image) == e_failure)
    {
        // print error message
        printf("ERROR: Failed to skip BMP header\n");

        // return e_failure
        return e_failure;
    }

    // decode magic string
    if (decode_magic_string(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Magic string mismatch\n");

        // return e_failure
        return e_failure;
    }

    // decode extension size
    if (decode_secret_file_extn_size(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Failed to decode extension size\n");

        // return e_failure
        return e_failure;
    }

    // decode extension
    if (decode_secret_file_extn(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Failed to decode extension\n");

        // return e_failure
        return e_failure;
    }

    // decode secret file size
    if (decode_secret_file_size(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Failed to decode file size\n");

        return e_failure;
    }

    // decode secret file data
    if (decode_secret_file_data(decinfo) == e_failure)
    {
        // print error message
        printf("ERROR: Failed to decode file data\n");

        return e_failure;
    }
}
Status open_decode_files(DecodeInfo *decinfo)
{
    // open stego_image_file in read in binary mode
    decinfo->fptr_stego_image = fopen(decinfo->stego_image_fname, "rb");

    if (decinfo->fptr_stego_image == NULL)
    {
        return e_failure;
    }
    return e_success;
}
Status skip_bmp_header(FILE *fptr_stego_image)
{
    // to skip first 54 bytes of bmp
    fseek(fptr_stego_image, 54, SEEK_SET);
    return e_success;
}
Status decode_magic_string(DecodeInfo *decinfo)
{
    char buffer[8];
    char ch;
    char magic_string[3];

    // run loop for 2times
    for (int i = 0; i < 2; i++)
    {
        // read 8 bytes from stego_image
        fread(buffer, 8, 1, decinfo->fptr_stego_image);

        // decode 8 bytes
        decode_lsb_to_byte(&ch, buffer);

        // assign decoded char to magic string
        magic_string[i] = ch;
    }
    magic_string[2] = '\0';
    // printf("%s",magic_string);
    char user_magic_string[3];

    // ask user to enter magic string
    printf("Enter the magic string: ");
    scanf("%s", user_magic_string);

    // compare decoded magic string and original magic string
    if (strcmp(user_magic_string, MAGIC_STRING) == 0)
    {
        // if yes compare user entered magic string and decoded magic string
        if (strcmp(user_magic_string, magic_string) == 0)
        {
            return e_success;
        }
        else
        {
            printf("Magic string not matched\n");
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
}
Status decode_lsb_to_byte(char *ch, char *buffer)
{
    *ch = 0;
    // run lopop for 8 times
    for (int i = 0; i < 8; i++)
    {
        // take char from lsb and store it in ch
        *ch = (*ch << 1) | (buffer[i] & 1);
    }
    return e_success;
}
Status decode_lsb_to_int(int *data, char *buffer)
{
    *data = 0;
    // run loop for 32 times
    for (int i = 0; i < 32; i++)
    {
        // left shift data by 1
        *data = (*data << 1) | (buffer[i] & 1);
    }
    return e_success;
}
Status decode_secret_file_extn_size(DecodeInfo *decinfo)
{
    char buffer[32];

    // read 32 bytes from stego image to store it in buffer
    fread(buffer, 32, 1, decinfo->fptr_stego_image);

    // decode all 32 bytes and store in extn_size
    decode_lsb_to_int(&decinfo->extn_size, buffer);

    // to print extension size
    printf("Extension size: %d\n", decinfo->extn_size);
}
Status decode_secret_file_extn(DecodeInfo *decinfo)
{
    char buffer[8];
    char data;

    // run a loop for extn_size times to decode extension
    for (int i = 0; i < decinfo->extn_size; i++)
    {
        // read 8bytes from a stego image and store in buffer
        fread(buffer, 8, 1, decinfo->fptr_stego_image);

        // decode all 8 bytes and store it in data
        decode_lsb_to_byte(&data, buffer);

        // assign data to secret file extn
        decinfo->secret_file_extn[i] = data;
    }

    decinfo->secret_file_extn[decinfo->extn_size] = '\0';

    // to print extension
    printf("Extension: %s\n", decinfo->secret_file_extn);
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decinfo)
{
    char buffer[32];

    // read 32 bytes from stego image to store it in buffer
    fread(buffer, 32, 1, decinfo->fptr_stego_image);

    // decode all 32 bytes and store in extn_size
    decode_lsb_to_int(&decinfo->size_of_secret_file, buffer);

    // to print extension size
    printf("Extension size: %d\n", decinfo->extn_size);
}
Status decode_secret_file_data(DecodeInfo *decinfo)
{
    // concatenate output file with extension
    strcat(decinfo->output_image_fname, decinfo->secret_file_extn);

    // open files in write mode
    decinfo->fptr_output = fopen(decinfo->output_image_fname, "w");

    // validation for a file
    if (decinfo->fptr_output == NULL)
    {
        return e_failure;
    }
    char buffer[8];
    char data;

    // run loop for output file size times
    for (int i = 0; i < decinfo->size_of_secret_file; i++)
    {
        // read 8 bytes from stego image and store into buffer
        fread(buffer, 8, 1, decinfo->fptr_stego_image);

        // decode 8 bytes
        decode_lsb_to_byte(&data, buffer);

        // print the decoded byte in file
        fputc(data, decinfo->fptr_output);
    }
    // close the file
    fclose(decinfo->fptr_output);

    e_success;
}
