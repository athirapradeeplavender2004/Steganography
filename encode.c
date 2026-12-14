#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp")!=NULL)
    {
        printf("Source file is correct\n");
        encInfo->src_image_fname=argv[2];
    }
    else
    {
        printf("Source file is incorrect\n");
        return e_failure;
    }

    if(strstr(argv[3],".txt")!=NULL)
    {
        printf("Secret file is correct\n");
        encInfo->secret_fname=argv[3];
        strcpy(encInfo->extn_secret_file,".txt");
    }
    else
    {
        printf("secret file is incorrect\n");
        return e_failure;
    }

    if(strstr(argv[4],".bmp")!=NULL)
    {
        printf("Stego file is correct\n");
        encInfo->stego_image_fname=argv[4];
    }
    else
    {
        encInfo->stego_image_fname="stego.bmp";
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return e_failure;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    if(check_capacity(encInfo)==e_failure)
    {
        printf("ERROR: No required capacity\n");
        return e_failure;
    }
    else
    {
        printf("SUCCESS: Capacity is checked and okay\n");
    }

    rewind(encInfo->fptr_src_image);

    copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("SUCCESS: Header copied\n");

    encode_magic_string(MAGIC_STRING,encInfo);
    printf("SUCCESS: Magic string encoded\n");

    encode_secret_file_extn(encInfo->extn_secret_file,encInfo);
    printf("SUCCESS: Secret file extension encoded\n");

    /* encode the secret file size */
    encode_secret_file_size(encInfo->size_secret_file,encInfo);
    printf("SUCCESS: Secret file size encoded\n");

    encode_secret_file_data(encInfo);
    printf("SUCCESS: Secret file data encoded\n");

    copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("SUCCESS: Remaining image data copied\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    printf("SUCCESS: Encoded successfully\n");
    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{

    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
  
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    uint req_capacity;

    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    printf("INFO: Image size = %u\n",encInfo->image_capacity);

    encInfo->size_secret_file= get_file_size(encInfo->fptr_secret);
    rewind(encInfo->fptr_secret);
    printf("INFO: Secret file size = %lu\n",encInfo->size_secret_file);

    req_capacity=strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file;
    printf("INFO: The required minimum capacity = %u\n",req_capacity*8);
    if(encInfo->image_capacity>req_capacity*8)
    return e_success;
    else
    return e_failure;

}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];
    fread(arr, 1, 54, fptr_src_image);
    fwrite(arr, 1, 54, fptr_dest_image);
    return e_success;
}

void encode_string_to_image(const char *str, int size, EncodeInfo *encInfo)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        fread(arr,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(str[i], arr);
        fwrite(arr,1,8,encInfo->fptr_stego_image);
    }
}

Status encode_byte_to_lsb(char data, char *arr)
{
    for(int i = 0 ; i < 8; i++)
    {
        char get = (data>>i) & 1;
        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | get;
    }
    return e_success;
}

void encode_int_to_lsb(int data, char *arr)
{
    for(int i = 0 ; i < 32; i++)
    {
        char get = (data>>i) & 1;
        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | get;
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(MAGIC_STRING, strlen(MAGIC_STRING),encInfo);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(strlen(file_extn), arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);

    encode_string_to_image(file_extn,strlen(file_extn),encInfo);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 1, 32, encInfo->fptr_src_image);
    encode_int_to_lsb(file_size, arr);
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char str[encInfo->size_secret_file+1];
    fread(str, 1,encInfo->size_secret_file, encInfo->fptr_secret);
    encode_string_to_image(str,encInfo->size_secret_file,encInfo);
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;
    while(fread(&buffer,1,1,fptr_src)==1)
    {
        fwrite(&buffer,1,1,fptr_dest);
    }
    return e_success;
}