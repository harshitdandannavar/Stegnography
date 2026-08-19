#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encinfo)
{
    char *ptr;
    ptr = strchr(argv[2], '.');
    // check in argv[2] .bmp present or not
    if (ptr != NULL && strcmp(ptr, ".bmp") == 0)
    {
        // update into structure
        encinfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    // check in argv[3] . is present or not
    if (argv[3] != NULL)
    {
        // update into structure
        encinfo->secret_fname = argv[3];
    }
    else
    {
        return e_failure;
    }

    // check argv[4] is NULL or not
    if (argv[4] != NULL)
    {
        // if not NULL
        // check in argv[4] .bmp is present or not
        ptr = strchr(argv[4], '.');
        if (ptr != NULL && strcmp(ptr, ".bmp") == 0)
        {
            // update into structure
            encinfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        // if it is NULL
        // store default name
        // encInfo->stego_image_fname = stego.bmp;
        encinfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encinfo)
{
    // open all required files
    if (open_files(encinfo) == e_failure)
    {
        printf("ERROR: Unable to open files\n");
        return e_failure;
    }

    // check image capacity is enough or not
    if (check_capacity(encinfo) == e_failure)
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }

    // copy 54 bytes bmp header
    if (copy_bmp_header(encinfo->fptr_src_image, encinfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy BMP header\n");
        return e_failure;
    }

    // encode magic string
    if (encode_magic_string(MAGIC_STRING, encinfo) == e_failure)
    {
        printf("ERROR: Failed to encode magic string\n");
        return e_failure;
    }
    // get the len of the extension
    char *ptr = strchr(encinfo->secret_fname, '.');
    strcpy(encinfo->extn_secret_file, ptr);

    // encode secret file extension size
    if (encode_secret_file_extn_size(strlen(encinfo->extn_secret_file), encinfo) == e_failure)
    {
        printf("ERROR: Failed to encode secret file extension size\n");
        return e_failure;
    }

    // encode secret file extension
    if (encode_secret_file_extn(encinfo->extn_secret_file, encinfo) == e_failure)
    {
        printf("ERROR: Failed to encode secret file extension\n");
        return e_failure;
    }

    printf("Secret file size = %ld\n", encinfo->size_secret_file); // print opt
    printf("Secret extension = %s\n", encinfo->extn_secret_file);  // print opt

    // encode secret file size
    if (encode_secret_file_size(encinfo->size_secret_file, encinfo) == e_failure)
    {
        printf("ERROR: Failed to encode secret file size\n");
        return e_failure;
    }

    // encode secret file data
    if (encode_secret_file_data(encinfo) == e_failure)
    {
        printf("ERROR: Failed to encode secret file data\n");
        return e_failure;
    }

    // copy remaining image data
    if (copy_remaining_img_data(encinfo->fptr_src_image, encinfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy remaining image data\n");
        return e_failure;
    }

    // return success
    return e_success;
}
Status check_capacity(EncodeInfo *encinfo)
{
    // encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encinfo->image_capacity = get_image_size_for_bmp(encinfo->fptr_src_image);

    // encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    encinfo->size_secret_file = get_file_size(encinfo->fptr_secret);

    if (encinfo->image_capacity > ((2 + 4 + 4 + 4 + encinfo->size_secret_file) * 8))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
uint get_file_size(FILE *fptr)
{
    // get the file size by using fseek and ftell
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}
Status copy_bmp_header(FILE *src_image, FILE *dest_image)
{
    char buffer[54];
    // rewind() both src and dest address
    rewind(src_image);
    rewind(dest_image);

    // read the 54 bytes for src
    // fread(buffer, 54, 1, fptr_src_image)
    fread(buffer, 54, 1, src_image);
    // write the 54 bytes into dest //fwrite()
    fwrite(buffer, 54, 1, dest_image);
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encinfo)
{
    char buffer[8];
    // loop for magic string len times
    for (int i = 0; i < strlen(magic_string); i++)
    {
        // read the 8bytes of data from beautiful.bmp and store into image buffer
        fread(buffer, 8, 1, encinfo->fptr_src_image);
        // encode_byte_to_lsb(magic_string[i],image_buffer)
        encode_byte_to_lsb(magic_string[i], buffer);
        // write the image_buffer 8bytes of data into stego.bmp
        fwrite(buffer, 8, 1, encinfo->fptr_stego_image);
    }
    return e_success;
}
Status encode_byte_to_lsb(char data, char *buffer)
{
    int bit;
    for (int i = 0; i < 8; i++)
    {
        // clear LSB
        buffer[i] = buffer[i] & 0xFE;

        // get one bit from data
        bit = (data >> (7 - i)) & 1;

        // store bit in image byte
        buffer[i] = buffer[i] | bit;
    }
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encinfo)
{
    char image_buffer[32];
    // get the etension from seceret file

    // read the 32 bytes of data from beautiful.bmp store into image buffer
    fread(image_buffer, 32, 1, encinfo->fptr_src_image);

    // encode_int_to_lsb(len_of_extn, image_buffer);
    encode_int_to_lsb(size, image_buffer);

    // write the 32bytes of encoded data into stego.bmp
    fwrite(image_buffer, 32, 1, encinfo->fptr_stego_image);

    return e_success;
}
Status encode_int_to_lsb(int size, char *image_buffer)
{
    int bit;

    for (int i = 0; i < 32; i++)
    {
        // clear LSB
        image_buffer[i] = image_buffer[i] & 0xFE;

        // get one bit from size
        bit = (size >> (31 - i)) & 1;

        // store bit into image byte
        image_buffer[i] = image_buffer[i] | bit;
    }
    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encinfo)
{
    char image_buffer[8];

    for (int i = 0; i < strlen(file_extn); i++)
    {
        // read 8bytes from source image
        fread(image_buffer, 8, 1, encinfo->fptr_src_image);

        // encode one extension character into 8 image bytes
        encode_byte_to_lsb(file_extn[i], image_buffer);

        // write encoded data into stego image
        fwrite(image_buffer, 8, 1, encinfo->fptr_stego_image);
    }
    return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encinfo)
{
    char image_buffer[32];

    // read 32 bytes from source image
    fread(image_buffer, 32, 1, encinfo->fptr_src_image);

    // encode file size into image buffer
    encode_int_to_lsb(file_size, image_buffer);

    // write encoded bytes into output image
    fwrite(image_buffer, 32, 1, encinfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encinfo)
{
    char image_buffer[8];
    int ch;

    // read secret file till EOF
    while ((ch = fgetc(encinfo->fptr_secret)) != EOF)
    {
        // read 8 bytes from source image
        fread(image_buffer, 8, 1, encinfo->fptr_src_image);

        // encode one character
        encode_byte_to_lsb(ch, image_buffer);

        // write encoded bytes into output image
        fwrite(image_buffer, 8, 1, encinfo->fptr_stego_image);
    }
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{

    char ch;

    // read one byte at a time from src image
    while (fread(&ch, 1, 1, fptr_src) > 0)
    {
        // write the same byte into stego image
        fwrite(&ch, 1, 1, fptr_dest);
    }

    return e_success;
}
