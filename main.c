/*
Name: Aakanksha Narayan Kshirsagar
Date: 18/11/2025
Description: This file controls the whole steganography program. It checks whether the user wants to encode or decode 
             and then calls the correct functions to perform the operation, showing neat messages along the way.
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char* argv[])
{
    //Find out whether user wants to encode or decode
    OperationType res = check_operation_type(argv);

    //Check for encode command and correct number of arguments
    if(argc >= 4 && argc <= 5 && (res == e_encode))
    {
        EncodeInfo encInfo;
        
        sleep(1);
        //Print header for encoding
        printf("\n=================================================================================\n");
        printf("\t\t\t🚀 STEGANOGRAPHY ENCODER 🚀\n");
        printf("---------------------------------------------------------------------------------\n");
        
        //Validate user input for encoding
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            //Show input file names 
            printf("Source Image  : %s\n", encInfo.src_image_fname);
            printf("Secret File   : %s\n", encInfo.secret_fname);
            printf("Output Stego  : %s\n", encInfo.stego_image_fname);

            sleep(1);
            printf("---------------------------------------------------------------------------------\n");
            printf("\t\t\t    Performing encoding\n");
            printf("---------------------------------------------------------------------------------\n");
            //Start actual encoding process
            if(do_encoding(&encInfo) == e_success)
            {
                sleep(1);
                //Show success message
                printf("\n=================================================================================\n");
                printf("\t🔒 %s is encoded successfully into %s file ✅\n",encInfo.secret_fname,encInfo.stego_image_fname);
                printf("=================================================================================\n");
            }
            else
            {
                sleep(1);
                //Show failure message
                printf("\n=================================================================================\n");
                printf("\t\t    ✘ Encoding failed.\n");
                printf("=================================================================================\n");
            }
        }
    }

    //Check for decode command and correct number of arguments
    else if(argc >= 3 && argc <= 4 && (res == e_decode))
    {
        DecodeInfo decInfo;

        sleep(1);
        //Display decoder header
        printf("\n=================================================================================\n");
        printf("\t\t\t🔍 STEGANOGRAPHY DECODER 🔍\n");
        printf("---------------------------------------------------------------------------------\n");
        //Validate user input for decoding
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            //Show files involved in decoding
            printf("Stego Image   : %s\n", decInfo.stego_image_fname);
            printf("Output File   : %s\n", decInfo.secret_fname);

            sleep(1);
            printf("---------------------------------------------------------------------------------\n");
            printf("\t\t\t    Performing decoding\n");
            printf("---------------------------------------------------------------------------------\n");
            //Start decoding process
            if(do_decoding(&decInfo, argv) == e_success)
            {
                sleep(1);
                //Decoding success message
                printf("\n=================================================================================\n");
                printf("\t🔓 %s is decoded successfully into %s file ✅\n", decInfo.stego_image_fname, decInfo.secret_fname);
                printf("=================================================================================\n");
            }
            else
            {
                sleep(1);
                //Decoding failed message
                printf("\n=================================================================================\n");
                printf("\t\t\t    ✘ Decoding failed.\n");
                printf("=================================================================================\n");
            }
        }
    }

    //If user gives wrong input format
    else
    {
        //Show how to use the program
        printf("Usage:\n");
        printf("  Encoding: ./a.out -e <src.bmp> <secret.txt> <output.bmp>\n");
        printf("  Decoding: ./a.out -d <stego.bmp> <output.txt>\n");
    }

    return 0;
}

OperationType check_operation_type(char *argv[])
{
    //If user types -e they want encoding
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    //If user types -d, they want decoding
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    //Neither -e nor -d program is unsupported
    return e_unsupported;
}
