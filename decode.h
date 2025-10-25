#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include <string.h>
#include <stdio.h>

typedef struct DecodeInfo
{
   /* Stego image Info */
   char *stego_image_fname;  
   FILE *fptr_stego_image;
 
   /*output image Info */
   char output_image_fname[100];
   FILE *fptr_output_image;
   
   int extn_size;              // Size of secret file extension
   int file_size;

} DecodeInfo;


/* Decoding function prototype */

/* Check operation type */
OperationType check_operation_type(char argv[]);
 
/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status OPEN_files(DecodeInfo *decInfo);

/* Store Magic String */
Status decode_magic_string(char *magic_string,DecodeInfo *decInfo);

/* Decode secret file extn size */
Status decode_secret_file_extn_size(int *extn_size, DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte from LSB of image data array */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode size from LSB of image data array */
Status decode_size_from_lsb(int *size,char *image_buffer);

Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);

#endif