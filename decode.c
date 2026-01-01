/*
Name: Aakanksha Narayan Kshirsagar
Date: 18/11/2025
Description: This file handles the entire decoding process. It reads hidden data from the stego BMP image, extracts
             the file extension, size, and content using LSB decoding, and finally reconstructs the original secret file.
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/*Validate all user-given arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //Store argv for later use
    decInfo->argv = argv; 

    //Check if stego image filename is provided
    if(argv[2] != NULL)
    {
        //Check if file ends with .bmp
        if(strstr(argv[2], ".bmp") != NULL)
        {
            //Check if filename is valid
            if(argv[2][0] != '.')
            {
                decInfo->stego_image_fname = argv[2];
            }
            else
            {
                printf("Filename is not present\n");
                return e_failure;
            }
        }
        //Reject non-bmp files
        else
        {
            printf("Error: Only .bmp file allowed for stego image\n");
            return e_failure;
        }
    }
    //Missing input file
    else
    {
        printf("Error: Stego image not provided\n");
        return e_failure;
    }

    //Check if output filename is provided
    if(argv[3] != NULL)
    {
        strcpy(decInfo->secret_fname, argv[3]);
    }
    else
    {
        //Use default output name
        strcpy(decInfo->secret_fname, "output.txt");
        printf("Output filename not provided. Using default: output.txt\n");
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo, char *argv[])
{
    //Open stego image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        printf("Error: Cannot open stego image %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    
    //Skip BMP header bytes
    if(skip_bmp_header(decInfo->fptr_stego_image) == e_success)
    {
        sleep(1);
        //Decode magic string
        if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)
        {
            sleep(1);
            //Decode secret file extension size
            if(decode_secret_file_extn_size(&decInfo->extn_size, decInfo) == e_success)
            {
                sleep(1);
                //Decode extension
                if(decode_secret_file_extn(decInfo->extn_secret_file, decInfo->extn_size, decInfo) == e_success)
                {
                    sleep(1);
                    //Open output file with correct extension
                    if(open_image_file(decInfo, decInfo->argv) == e_success)
                     {
                        sleep(1);
                        //Decode secret file size
                        if(decode_secret_file_size(&(decInfo->secret_file_size), decInfo) == e_success)
                        {
                            sleep(1);
                            //Decode secret file content
                            if(decode_secret_file_data(decInfo) == e_success)
                            {
                                sleep(1);
                                printf("\n📄 Output file created: \"%s\"\n", decInfo->secret_fname);
                                return e_success;
                            }
                            else
                            {
                                printf("Error: occurred while decoding secret file data\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("Error: occurred while decoding secret file size\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Error: occurred while opening output file with extension\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Error: occurred while decoding secret file extension\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Error: occurred while decoding secret file extension size\n");
                return e_failure;
            }
        }
        else
        {
            printf("Error: occurred while decoding magic string\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error: occurred while skipping BMP header\n");
        return e_failure;
    }
}

Status open_image_file(DecodeInfo *decInfo, char *argv[])
{
    char temp[100];

     //Check if user provided output filename
    if(argv[3] != NULL)
    {
        //Remove extension if present
        if(strstr(argv[3], ".") != NULL)
            {
                char *name = strstr(argv[3], ".");
                *name = '\0';
            }
        //printf("output file name : %s\n",argv[3]);
        strcpy(temp, argv[3]);
        //printf("temp = %s\n",temp);              
    }

    //Use default output name
    else
    {
        strcpy(temp, "output");     
    }

    //Append extension (.txt, .c, .jpg, etc) 
    strcat(temp, decInfo->extn_secret_file);

    //Store filename in structure
    strcpy(decInfo->secret_fname, temp);

    //Open output file for writing
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");

    //Check if file opened successfully
    if(decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        printf("ERROR: Unable to open output file %s\n", decInfo->secret_fname);
        return e_failure;
    }

    printf("✅ Image file opened successfully\n");
    printf("\t➤  Opened image file: %s\n",decInfo->secret_fname);
    return e_success;
}

Status skip_bmp_header(FILE *fptr_image)
{
    //Move file pointer to start
    rewind(fptr_image);     

    //Skip 54-byte BMP header
    fseek(fptr_image,54,SEEK_CUR);

    //Check if pointer moved correctly
    if(ftell(fptr_image) == 54)
    {
        return e_success;
    }
    else
    {
        printf("Error: Failed to skip BMP header\n");
        return e_failure;
    }
}

//Decode one character from 8 LSBs
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    char byte = 0;

    //Rebuild byte using LSB bits
    for(int i = 0; i < 8; i++)
    {
        byte = byte | ((image_buffer[i] & 1) << i);
    }
   
    *data = byte;
    return e_success;
}

//Decode integer using 32 LSBs
Status decode_int_from_lsb(int *data, char *image_buffer)
{
    int value = 0;

    //Rebuild integer from 32 bits
    for(int i = 0; i < 32; i++)
    {
        value = value | ((image_buffer[i] & 1) << i);
    }

    *data = value;
    return e_success;
}

//Decode magic string from image
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_char = 0;

    int len = strlen(magic_string);

    //Loop through each character
    for(int i = 0; i < len; i++)
    {
        //Read 8 bytes from image
        if(fread(image_buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            printf("Error: Unable to read image data while decoding magic string\n");
            return e_failure;
        }

        //Decode 1 character
        if(decode_byte_from_lsb(&decoded_char,image_buffer) != e_success)
        {
            printf("Error: decode_byte_from_lsb failed\n");
            return e_failure;
        }

        //Check if decoded char matches with original magic string
        if(decoded_char != magic_string[i])
        {
            printf("Error: Magic string mismatch! Expected '%c', got '%c'\n",
            magic_string[i], decoded_char);
            return e_failure;
        }
    }

    printf("✅ Magic string decoded successfully\n");
    printf("\t➤  Decoded magic string: %s\n", magic_string);
    return e_success;
}

//Decode extension size
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    char buffer[32];

    //Read 32 bytes from stego image 
    if(fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf("Error: Failed to read extension size bytes\n");
        return e_failure;
    }

    //Convert bits to integer
    if(decode_int_from_lsb(size, buffer) != e_success)
    {
        printf("Error: decode_int_from_lsb failed\n");
        return e_failure;
    }
    decInfo->extn_size = *size;
    printf("✅ Secret file extension size decoded successfully");

    printf("\n\t➤  Secret file extension size: %d\n",*size);
    return e_success;
}

//Decode extension characters
Status decode_secret_file_extn(char *file_extn, int size, DecodeInfo *decInfo)
{
    char image_buffer[8];

    //Decode extension byte-by-byte
    for(int i = 0; i < size; i++)
    {
        // Read 8 bytes from stego image 
        if(fread(image_buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            printf("Error: Failed to read extension bytes\n");
            return e_failure;
        }

        // Decode 1 byte from 8 LSBs 
        if(decode_byte_from_lsb(&file_extn[i], image_buffer) != e_success)
        {
            printf("Error: decode_byte_from_lsb failed\n");
            return e_failure;
        }
    }

    //NULL-Termination extension string
    file_extn[size] = '\0';

    printf("✅ Secret file extension decoded successfully");
    printf("\n\t➤  Secret file extension: %s\n", decInfo->extn_secret_file);
    return e_success;
}

//Decode size of secret file
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo)
{
    char buffer[32];
    int temp;

    //Read 32 bytes from stego image
    if(fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        printf("Error: Failed to read secret file size bytes\n");
        return e_failure;
    }

    //Convert to integer using LSBs 
    if( decode_int_from_lsb(&temp, buffer)!= e_success)
    {
        printf("Error: decode_int_from_lsb failed for file size\n");
        return e_failure;
    }
    *file_size = (long)temp;

    //Store in structure for later use
    decInfo->secret_file_size = *file_size;

    printf("✅ Secret file size decoded successfully");
    printf("\n\t➤  Decoded secret file size: %ld\n",decInfo->secret_file_size);
    //printf("\t➤  Decoded extension: \"%s\"  \n\t➤  Decoded extension size = %d\n", decInfo->extn_secret_file, decInfo->extn_size);
    return e_success;
}

//Decode secret data bytes
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;

    //Loop for each byte of hidden file
    for(int i = 0; i < decInfo->secret_file_size; i++)
    {
        //Read 8 bytes from stego image 
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        //Decode 1 byte from 8 LSBs 
        if(decode_byte_from_lsb(&ch, image_buffer) != e_success)
        {
            printf("Error: Failed to decode secret file data\n");
            return e_failure;
        }

        //Write decoded character to output file
        fwrite(&ch,1,1,decInfo->fptr_secret);
    }

    printf("✅ Secret file data decoded successfully\n");
    return e_success;
}
