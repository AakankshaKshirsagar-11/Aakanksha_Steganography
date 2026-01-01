/*
Name: Aakanksha Narayan Kshirsagar
Date: 18/11/2025
Description: This file performs the encoding process. It hides the secret file inside the BMP image by storing
             each bit in the LSBs, writes metadata like magic string, extension, size, and finally generates the stego image.
*/

#include <stdio.h>
#include <unistd.h>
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
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}
/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

 //Open source, secret and output files
Status open_files(EncodeInfo *encInfo)
{
    //Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    //Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    //Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    //Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    //Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    //Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    printf("➤  File opened successfully\t\t\t\t✅\n");
    //No failure return e_success
    return e_success;
}

//Validate all arguments for encoding
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //Check source file exists
    if(argv[2] != NULL)
    {
        //Check BMP extension
        if(strstr(argv[2], ".bmp") != NULL)
        {
            //Store filename
            if(argv[2][0] != '.')
            {
                encInfo->src_image_fname = argv[2]; 
            }
            //Invalid file type
            else
            {
                printf("Filename is not present\n");
                return e_failure;
            }
        }
        else
        {
            printf("Only .bmp file is valid for input\n");
            return e_failure;
        }
    }
    else
    {
        printf("Enter .bmp file\n");
    }

    //Check secret file type (.txt, .c, .sh)
    if(argv[3] != NULL)
    {
        //Check if file is txt/c/sh
        if((strstr(argv[3], ".txt") || strstr(argv[3], ".c") || strstr(argv[3], ".sh")) != 0)
        {
            //Check name is valid
            if(argv[3][0] != '.')
            {
                encInfo->secret_fname = argv[3]; 
                
                //Extract secret file extension
                char* ptr = strstr(argv[3], ".");
                //printf("%s\n", ptr);
                strcpy(encInfo->extn_secret_file, ptr);
                //printf("%s\n", encInfo->extn_secret_file);
            }
            else
            {
                printf("Filename is not present\n");
                return e_failure;
            }
        }
        else
        {
            printf("only (.txt, .c, .sh) files are valid\n");
            return e_failure;
        }
    }
    else
    {
        printf("Enter .txt file\n");
        return e_failure;
    }

    //Check output stego image
    if(argv[4] != NULL)
    {
        //Check .bmp extension
        if(strstr(argv[4], ".bmp") != NULL)
        {
            //Check name validity
            if(argv[4][0] != '.')
            {
                encInfo->stego_image_fname = argv[4]; 
                
                return e_success;
            }
            else
            {
                printf("Output name is not present\n");
                return e_failure;
            }
        }
        else
        {
            printf("Only .bmp file is valid for output\n");
            return e_failure;
        }
    }
    //Use default stego filename
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
        printf("%s\n", encInfo->stego_image_fname);
    }
}

Status do_encoding(EncodeInfo *encInfo)
{
    //Start opening necessary files
    if(open_files(encInfo) == e_success)
    {
        sleep(1);
        //Check if image has enough space
        if(check_capacity(encInfo) == e_success)
        {
            sleep(1);
            //Start with copying BMP header
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                sleep(1);
                //Encode magic string
                if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    sleep(1);
                    //Encode extension size
                    if(encode_secret_file_extrn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)
                    {
                        sleep(1);
                        //Encode actual extension
                        if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            sleep(1);
                            //Encode secret file size
                            if(encode_secret_file_size(encInfo->seceret_file_size, encInfo) == e_success)
                            {
                                sleep(1);
                                //Encode actual secret file data
                                if(encode_secret_file_data(encInfo) == e_success)
                                {
                                    sleep(1);
                                    //Copy all leftover pixels
                                    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
                                    {
                                        sleep(1);
                                        return e_success;
                                    }
                                    else
                                    {
                                        printf("❎Error: occured while copying remaining image data\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("❎ Error: occured while encoding secret file data\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("❎ Error: occured while encoding secret file size\n");
                            }
                        }
                        else
                        {
                            printf("❎ Error: occured while encoding secret file extension\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("❎ Error: occured while encoding secret file extension size\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("❎ Error: occured while encoding magic string\n");
                    return e_failure;
                }
            }
            else
            {
                printf("❎ Error: occured while copying header file\n");
                return e_failure;
            }
        }
        else
        {
            printf("❎ Error: %s file don't have enough size to encode\n", (encInfo->src_image_fname));
            return e_failure;
        }
    }
    else
    {
        printf("❎ Error: occured while opening the file\n");
        return e_failure;
    }
}

Status check_capacity(EncodeInfo *encInfo)
{
    //Calculate total image capacity
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    
    //Get magic string length
    int magic_string_len = strlen(MAGIC_STRING);

    //Get extension length
    int Extn_secret_len = strlen(encInfo->extn_secret_file);

    //Get secret file size in bytes
    encInfo->seceret_file_size = get_file_size(encInfo->fptr_secret);

    //Calculate total required bytes for encoding
    long Encoding_things = 54 + (magic_string_len + 4 + Extn_secret_len + 4 + encInfo->seceret_file_size) * 8;

    //Check if image can hold everything
    if(Encoding_things < encInfo->image_capacity)
    {
        //printf("%u\n", encInfo->image_capacity);
        //printf("%ld\n", Encoding_things);
        printf("➤  Capacity checked successfully\t\t\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    //Reset file pointers to start
    rewind(fptr_src_image);
    rewind(fptr_dest_image);

    //Create buffer for BMP header (54 bytes)
    char buffer[54];

    //Read header from original image
    fread(buffer, 54, 1, fptr_src_image);
    //Write header to stego image
    fwrite(buffer, 54, 1, fptr_dest_image);
    
    //Check if header written properly
    if((ftell(fptr_src_image)) == (ftell(fptr_dest_image)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //Encode each bit of the byte into 8 pixels
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = ((image_buffer[i] & ~1) | ((data >> i) & 1));
    }
    return e_success;
}

Status encode_int_to_lsb(int data, char *image_buffer)
{
    //Encode 32-bit integer into 32 pixels
    for(int i = 0; i < 32; i++)
    {
        image_buffer[i] = ((image_buffer[i] & ~1) | ((data >> i) & 1));
    }
    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    //Temporary 8-byte pixel buffer
    char image_buffer[8];

    //Encode each character
    for(int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], image_buffer);
        fwrite(image_buffer, 8, 1, fptr_stego_image);
    }

    //Check if writing is synced properly
    if((ftell(fptr_src_image)) == (ftell(fptr_stego_image)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //Encode magic signature to image
    if(encode_data_to_image(MAGIC_STRING, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("➤  Magic string encoded successfully\t\t\t✅\n");
        return e_success;
    }
    else
    {
        e_failure;
    }
}

Status encode_secret_file_extrn_size(int size, EncodeInfo *encInfo)
{
    //Buffer to store 32 pixels
    char buffer[32];

    //Read 32 bytes from image
    fread(buffer, 32, 1, encInfo->fptr_src_image);

    //Encode integer to 32 LSBs
    encode_int_to_lsb(size, buffer);

    //Write modified pixels back
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    //Check sync correctness
    if((ftell(encInfo->fptr_src_image)) == (ftell(encInfo->fptr_stego_image)))
    {
        printf("➤  Secret file extension size encoded successfully\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    //Encode extension characters byte by byte
    if(encode_data_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        printf("➤  secret file extension encoded successfully\t\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_size(long size, EncodeInfo *encInfo)
{
    //Buffer to store 32 bytes of image
    char buffer[32];

    //Read pixels
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    //Encode file size in LSBs
    encode_int_to_lsb(size, buffer);
    //Write back encoded data
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    //Check correctness
    if((ftell(encInfo->fptr_src_image)) == (ftell(encInfo->fptr_stego_image)))
    {
        printf("➤  Secret file size encoded successfully\t\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //Buffer for full secret file
    char buffer[encInfo->seceret_file_size];

    //Move secret file pointer to start
    rewind(encInfo->fptr_secret);
    
    //Read secret file into buffer
    if(fread(buffer, encInfo->seceret_file_size, 1, encInfo->fptr_secret) != 1)
    {
        printf("Error while reading the bytes \n");
        return e_failure;
    }

    //Encode file data into image LSBs
    if(encode_data_to_image(buffer, encInfo->seceret_file_size, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("➤  Secret file data encoded successfully\t\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    //Copy remaining image bytes one by one
    char buffer[1];
    while (fread(buffer, 1, 1, fptr_src) == 1)
    {
        fwrite(buffer, 1, 1, fptr_dest);
    }

    //Check if reached end correctly
    if((ftell(fptr_src)) == (ftell(fptr_dest)))
    {
        printf("➤  Copied remaining image data successfully\t\t✅\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}