#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include <string.h>

/* Function Definitions of decoding */

Status OPEN_files(DecodeInfo *decInfo)
{
  //Open stego image file
  decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"rb");
  //Do Error handling
  if(decInfo->fptr_stego_image == NULL)
  { 
     perror("fopen");
     fprintf(stderr, "ERROR: Unable to open the file %s\n",decInfo->stego_image_fname);
     return e_failure;
  } 
     return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strcmp (strchr(argv[2],'.'), ".bmp") == 0)
    {
       decInfo->stego_image_fname = argv[2];
    }
    else
        return e_failure;

    //argv[3] ==> present or not,(empty or not)
    if(argv[3] !=NULL)
    {  
       char *ch;
       strcpy(ch,strtok(argv[3],".");
       strncpy(decInfo->output_image_fname, ch, sizeof(decInfo->output_image_fname) - 1);
       decInfo->output_image_fname[sizeof(decInfo->output_image_fname) - 1] = '\0';;
    }
    else
    {
        strncpy(decInfo->output_image_fname, "output",sizeof(decInfo->output_image_fname) - 1);
    }

        return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
   if(OPEN_files(decInfo) == e_success)
   {
      printf("Open files is Success\n");
   }
   else
   {
      printf("Open files is Failed\n");
      return e_failure;
   }
   fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
   
   if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)
   {
       printf("Magic string decoded Successfully\n");
   }
   else
   {
         printf("Magic string Decoding Failed\n");
         return e_failure;
   }

   if(decode_secret_file_extn_size(&decInfo->extn_size,decInfo) == e_success)
   {
         printf("Secret file extn size decoded Successfully\n");
   }
   else
   {
         printf("Secret file extn size Decoding Failed\n");
         return e_failure;
   }

   char file_extn[decInfo->extn_size + 1];
   if(decode_secret_file_extn(file_extn, decInfo) == e_success)
   {
      printf("Secret file extn  decoded Successfully\n");

      int available_space = sizeof(decInfo->output_image_fname) - strlen(decInfo->output_image_fname) - 1;	
      strncat(decInfo->output_image_fname, file_extn, available_space);
      printf("Final output filename: %s\n", decInfo->output_image_fname);
      
   }
   else
   {
       printf("Secret file extn Decoding Failed\n");
       return e_failure;
   }

    decInfo->fptr_output_image = fopen(decInfo->output_image_fname, "wb");
    if (decInfo->fptr_output_image == NULL)
    {
         fprintf(stderr, "Error: Unable to open output file %s for writing\n",decInfo->output_image_fname);
         return e_failure;
    }

    // Decode secret file size
    if (decode_secret_file_size(&decInfo->file_size, decInfo) == e_success)
    {
        printf("Secret file size decoded successfully.\n");
    }
    else
    {
        printf("Failed to decode secret file size.\n");
        return e_failure;
    }

    // Decode secret file data
    if (decode_secret_file_data(decInfo) == e_success)
    {
        printf("Secret file data decoded successfully.\n");
        return e_success;
    }
    else
    {
        printf("Failed to decode secret file data.\n");
        return e_failure;
    }
    fclose(decInfo->fptr_stego_image);
}

Status decode_magic_string(char *magic_string,DecodeInfo *decInfo)
{
  char decoded_magic[strlen(MAGIC_STRING) + 1];
  if(decode_data_from_image(decoded_magic, strlen(MAGIC_STRING), decInfo->fptr_stego_image) == e_success)
   {
      decoded_magic[strlen(MAGIC_STRING)] ='\0'; 
      if(strcmp(decoded_magic, MAGIC_STRING) == 0)
      { 
          printf("Magic string is found : %s\n",decoded_magic);
          return e_success;
      }
       else
       { 
           printf("Magic String does not match.\n");
           return e_failure;
       }
     }
    else
     {
         printf("Error: Failed to decode magic string from image.\n");
          return e_failure;
      }
}
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
  
  char buffer[8];
  for(int i=0; i<size;i++)
  {
    fread(buffer, 1, 8, fptr_stego_image);
    decode_byte_from_lsb(&data[i], buffer);
  }
  return e_success;
}
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;
  for(int i=0; i < 8; i++)
  {
      *data = (image_buffer[i] & 1) << i | *data;
  }
  return e_success;
}
Status decode_size_from_lsb(int *size, char *image_buffer)
{
   *size = 0;
  for(int i = 0; i < 32; i++)
  {
     *size = ((image_buffer[i] & 1) << i) | *size;
  }
   return e_success;
}
Status decode_secret_file_extn_size(int *extn_size, DecodeInfo *decInfo)
{ 
  char buffer[32];
  fread(buffer, 1, 32, decInfo->fptr_stego_image);
  decode_size_from_lsb(extn_size, buffer);
  printf("Secret file extension  size: %d\n",*extn_size);
  return e_success;
}
Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo) 
{
   if(decode_data_from_image(file_extn, decInfo->extn_size, decInfo->fptr_stego_image) == e_success)
   {
      file_extn[decInfo->extn_size] = '\0';  // Null terminate the extension
      printf("Decoded secret file extension: %s\n", file_extn);
      return e_success;
    }
   else
      return e_failure;
}
Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo)
{
   char buffer[32];
   fread(buffer, 1, 32, decInfo->fptr_stego_image);
   decode_size_from_lsb(file_size , buffer);
   printf("secret file size: %d bytes\n",*file_size);
   return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
   char buffer[decInfo->file_size];
   if(decode_data_from_image(buffer, decInfo->file_size, decInfo->fptr_stego_image) == e_success)
   {	
      fwrite(buffer, decInfo->file_size, 1, decInfo->fptr_output_image);
      //printf("Secret file data decoded successfully.\n");
      return e_success;
   }
   else
      return e_failure;
}



