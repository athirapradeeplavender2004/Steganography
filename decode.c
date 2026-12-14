#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    if(argc < 3)
    {
        printf("ERROR: Not enough arguments for decoding\n");
        printf("Usage: ./a.out -d <stego.bmp> [output_name]\n");
        printf("  stego.bmp   : image that has the hidden data (must be .bmp)\n");
        printf("  output_name : name for decoded file without extension (optional, default is decoded)\n");
        return e_failure;
    }

    if(strstr(argv[2],".bmp")!=NULL)
    {
        printf("Stego file is correct\n");
        decInfo->stego_image_fname=argv[2];
    }
    else
    {
        printf("Stego file is incorrect\n");
        printf("Stego file must be a .bmp file\n");
        return e_failure;
    }

    if(argc > 3)
    {
        strcpy(decInfo->output_base_name,argv[3]);
    }
    else
    {
        strcpy(decInfo->output_base_name,"decoded");
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_stego_file(decInfo)==e_failure)
    {
        printf("ERROR: %s function failed\n","open_stego_file");
        return e_failure;
    }
    else
    {
        printf("SUCCESS: %s function completed\n","open_stego_file");
    }

    fseek(decInfo->fptr_stego_image,54,SEEK_SET);

    if(decode_magic_string(decInfo)==e_failure)
    {
        printf("ERROR: Magic string not matched, no hidden data in this image\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
    printf("SUCCESS: Magic string decoded\n");

    if(decode_secret_file_extn_size(decInfo)==e_failure)
    {
        printf("ERROR: Invalid extension size\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
    printf("SUCCESS: Extension size decoded = %d\n",decInfo->extn_size);

    decode_secret_file_extn(decInfo);
    printf("SUCCESS: Extension decoded = %s\n",decInfo->extn_output_file);

    decode_secret_file_size(decInfo);
    printf("SUCCESS: Secret file size decoded = %ld\n",decInfo->size_output_file);

    if(decode_secret_file_data(decInfo)==e_failure)
    {
        printf("ERROR: Unable to decode secret data\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
    printf("SUCCESS: Secret data decoded\n");

    /* close all the files */
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    printf("SUCCESS: Decoded successfully into %s\n",decInfo->output_fname);
    return e_success;
}

Status open_stego_file(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"rb");

    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[50];

    decode_string_from_image(magic,strlen(MAGIC_STRING),decInfo);

    /* compare with the original magic string */
    if(strcmp(magic,MAGIC_STRING)==0)
        return e_success;
    else
        return e_failure;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char arr[32];

    fread(arr,1,32,decInfo->fptr_stego_image);
    decInfo->extn_size = decode_int_from_lsb(arr);

    if(decInfo->extn_size <= 0 || decInfo->extn_size >= MAX_DECODE_SUFFIX)
        return e_failure;

    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    decode_string_from_image(decInfo->extn_output_file,decInfo->extn_size,decInfo);

    /* output file name = base name + extension */
    strcpy(decInfo->output_fname,decInfo->output_base_name);
    strcat(decInfo->output_fname,decInfo->extn_output_file);

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char arr[32];

    /* read 32 image bytes and get the file size from their LSBs */
    fread(arr,1,32,decInfo->fptr_stego_image);
    decInfo->size_output_file = decode_int_from_lsb(arr);

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char arr[8];
    char ch;

    decInfo->fptr_output = fopen(decInfo->output_fname,"wb");

    if(decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",decInfo->output_fname);
        return e_failure;
    }

    for(long i = 0; i < decInfo->size_output_file; i++)
    {
        fread(arr,1,8,decInfo->fptr_stego_image);
        ch = decode_byte_from_lsb(arr);
        fwrite(&ch,1,1,decInfo->fptr_output);
    }
    return e_success;
}

void decode_string_from_image(char *str, int size, DecodeInfo *decInfo)
{
    char arr[8];

    for(int i = 0; i < size; i++)
    {
        fread(arr,1,8,decInfo->fptr_stego_image);
        str[i] = decode_byte_from_lsb(arr);
    }
    str[size] = '\0';
}

char decode_byte_from_lsb(char *arr)
{
    char data = 0;

    for(int i = 0; i < 8; i++)
    {
        data = data | ((arr[i] & 1) << i);
    }
    return data;
}

int decode_int_from_lsb(char *arr)
{
    uint data = 0;

    for(int i = 0; i < 32; i++)
    {
        data = data | ((uint)(arr[i] & 1) << i);
    }
    return (int)data;
}