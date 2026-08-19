#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h" // Contains user defined types

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    uint extn_size;
    char secret_file_extn[5];
    uint size_of_secret_file;

    /* output Image Info */
    char output_image_fname[50];
    FILE *fptr_output;

} DecodeInfo;

/* Encoding function prototype */

/* Check operation type */
// OperationType check_operation_type(char *argv[]);

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decinfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decinfo);

Status skip_bmp_header(FILE *fptr_stego_image);
/* check capacity */
// Status check_capacity(EncodeInfo *encInfo);

/* Get image size */
// uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
// uint get_file_size(FILE *fptr);

/* Copy bmp image header */
// Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Store Magic String */
Status decode_magic_string(DecodeInfo *decinfo);

/* Encode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decinfo);

Status decode_lsb_to_int(int *size, char *image_buffer);

/* Encode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decinfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *decinfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *decinfo);

/* Encode function, which does the real encoding */
// Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);

/* Encode a byte into LSB of image data array */
Status decode_lsb_to_byte(char *data, char *image_buffer);

/* Copy remaining image bytes from src to stego image after encoding */
// Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
