#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * decoding secret file from stego Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_DECODE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* Stego Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output (decoded secret) File Info */
    char output_base_name[50];                  /* name without extension */
    char output_fname[70];                      /* base name + extension */
    FILE *fptr_output;
    int extn_size;
    char extn_output_file[MAX_DECODE_SUFFIX];
    long size_output_file;

} DecodeInfo;


/* Decoding function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointer for stego image */
Status open_stego_file(DecodeInfo *decInfo);

/* Decode magic string and check it */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data and write it to the output file */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode size characters from the image into str */
void decode_string_from_image(char *str, int size, DecodeInfo *decInfo);

/* Decode a byte from LSB of image data array */
char decode_byte_from_lsb(char *arr);

/* Decode an integer from LSB of image data array */
int decode_int_from_lsb(char *arr);

#endif