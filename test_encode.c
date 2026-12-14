#include <stdio.h>
#include <string.h>
#include "types.h"
#include "encode.h"
#include "decode.h"

int main(int argc,char **argv)
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if(argc<4)
    {
        printf("ERROR: Command not found\n");
        printf("Did you mean:\n");
        printf("  Encoding : ./a.out -e <source.bmp> <secret.txt> [stego.bmp]\n");
        printf("  Decoding : ./a.out -d <stego.bmp> [output_name]\n");
        return e_failure;
    }

    if(check_operation_type(argv)==e_encode)
    {
        printf("We choosed encoding\n");

        if(argc < 4)
        {
            printf("ERROR: Not enough arguments for encoding\n");
            printf("Usage: ./a.out -e <source.bmp> <secret.txt> [stego.bmp]\n");
            printf("  source.bmp : image to hide the data in (must be .bmp)\n");
            printf("  secret.txt : text file to hide (must be .txt)\n");
            printf("  stego.bmp  : output image (optional, default is stego.bmp)\n");
            return e_failure;
        }

        if(read_and_validate_encode_args(argv,&encInfo)==e_success)
        {
            printf("Read and validate successfull\n");
            do_encoding(&encInfo);
        }
        else
        {
            printf("Read and validate unsuccessfull\n");
            return e_failure;
        }
    }
    else if(check_operation_type(argv)==e_decode)
    {
        printf("We choosed decoding\n");

        if(argc < 3)
        {
            printf("ERROR: Not enough arguments for decoding\n");
            printf("Usage: ./a.out -d <stego.bmp> [output_name]\n");
            printf("  stego.bmp   : image that has the hidden data (must be .bmp)\n");
            printf("  output_name : name for the decoded file without extension (optional, default is decoded)\n");
            return e_failure;
        }
        if(read_and_validate_decode_args(argc,argv,&decInfo)==e_success)
        {
            printf("Read and validate successfull\n");
            do_decoding(&decInfo);
        }
        else
        {
            printf("Read and validate unsuccessfull\n");
            return e_failure;
        }
    }
    else
    {
        printf("Unsupported \n");
        return e_failure;
    }
    return e_success;
    
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    return e_unsupported;
    
}