/*
Name: Aakanksha Narayan Kshirsagar
Date: 18/11/2025
Description: This file defines everything needed to decode hidden data from a stego image.
*/

#include <stdio.h>

#ifndef DECODE_H
#define DECODE_H

#include "types.h"   // Contains user defined types

/*
 * Structure to store information required for
 * decoding stego image to extract secret file
 */
typedef struct _DecodeInfo
{
    /* Stego Image info */
    char **argv; 
    char *stego_image_fname;      // Input stego image filename
    FILE *fptr_stego_image;       // file pointer for stego image
    uint image_capacity;          // store stego image capacity

    /* Output (decoded secret) file info */
    char secret_fname[50];        // decoded secret file name
    FILE *fptr_secret;            // file pointer for output secret file
    char extn_secret_file[5];
    int extn_size;                // decoded extension of secret file
    long secret_file_size;        // decoded secret file size

} DecodeInfo;


/* Read and validate Decode args */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo, char *argv[]);

/* Open files */
Status open_image_file(DecodeInfo *decInfo, char *argv[]);

/* Skip header (move fp from 0 → 54) */
Status skip_bmp_header(FILE *fptr);

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode extension size (32 bits = 32 bytes in LSB) */
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo);

/* Decode extension characters */
Status decode_secret_file_extn(char *file_extn, int size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo);

/* Decode actual secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode 1 byte from 8 LSBs */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode integer from 32 LSBs */
Status decode_int_from_lsb(int *data, char *image_buffer);

Status decode_size_to_lsb_long(char *image_buffer,long int *size);

#endif
