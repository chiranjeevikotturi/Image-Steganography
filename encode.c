#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions of encoding */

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
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;     //size of pixel is 3=> to get data in bytes
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo)
{
      //argv[2]==> source.bmp
       if(strcmp ( strchr(argv[2],'.'), ".bmp") == 0)
       {
	  encInfo -> src_image_fname = argv[2];
       }
        else
             return e_failure;
 
	//argv[3] ==> persent or not,(empty or not)
        if(argv[3] != NULL && strchr(argv[3],'.'))
	{
	     encInfo->secret_fname = argv[3];
	      //extract the extn and store into structure member extn_secret_file
             char *ext = strchr(argv[3], '.');
             if (ext != NULL)
              {
               strcpy(encInfo->extn_secret_file, ext);
              }
	}
        else
            return e_failure;


	//argv[4] ==> present or not
	//            present ==> extn ==>.bmp
	//	    not present ==> give a default name
	if(argv[4] != NULL && strchr(argv[4],'.'))
	{
	  if(strcmp ( strchr(argv[4 ],'.'), ".bmp") == 0)
	  {
	     encInfo -> stego_image_fname = argv[4];
	  }
	  else
		return e_failure;
	}
	else
        {
		encInfo -> stego_image_fname = "Stego.bmp";
	}
	 return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
   if(open_files(encInfo) == e_success)
   {
     printf("Open files is success\n");
   }
   else
   {
     printf("Open files is Failed\n");
     return e_failure;	
   }
   if(check_capacity(encInfo ) == e_success)
   { 
      printf("Check capacity is Success\n");
    }
    else
    {
       printf("Check capacity is failed\n");
       return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
       printf("BMP header is copied to o/p file\n");
    }
    else
    {
        printf("BMP header is not copied to o/p file\n");
        return e_failure;
     }
     if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
     {
        printf("Magic string encoded Successfully\n");
     }
     else
     {
         printf("Magic string Encodiung Failed\n");
         return e_failure;
      }
      if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)
      {
          printf("extn_secret file %s\n",encInfo->extn_secret_file);
          printf("strlen(encInfo->extn_secret_file) %lu\n",strlen(encInfo->extn_secret_file));
          printf("Secret file extn size encoded Successfully\n");
      }
      else
      {
           printf("Secret file extn size encoding Failed\n");
	   return e_failure;
      }
      if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
      {
         printf("Secret file extension encoded successfully\n");
      }
      else
      {
         printf("Secret file extension encoding failed\n");
         return e_failure;
      }
      if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
      {
         printf("Secret file size encoded Successfully\n");
      }
      else
      {
         printf("Secret file size encoding failed\n");
         return e_failure;
      }
      if(encode_secret_file_data(encInfo) == e_success)
      {
         printf("Secret file data encoded Successfully\n");
      }
      else 
      {  
          printf("Secret file data encoding Failed\n");
	  return e_failure;
      }
      if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
      {
         printf("Copy remaining data is Success\n");
         return e_success;
      }
      else
      {
         printf("Copy remianing data Failed\n");
         return e_failure;
      }
      fclose(encInfo->fptr_secret);            
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo-> size_secret_file = get_file_size(encInfo->fptr_secret);  //find size of secret file
    
    printf("size_secret_file =%lu\n" , encInfo->size_secret_file);
    
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); //size of RGB data
    
    if((strlen(MAGIC_STRING) * 8) + 32 + (strlen(encInfo->extn_secret_file) * 8) + 32 + (encInfo->size_secret_file * 8 ) < encInfo->image_capacity)
            return e_success;
    else 
      	    return e_failure;	

}

uint get_file_size(FILE *fptr)
{
   fseek(fptr,0,SEEK_END);
   return ftell(fptr);
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
   char buffer[54];
   rewind(fptr_src_image);
   //copy first 54 bytes from src to dest
   fread(buffer, 54, 1, fptr_src_image);
   fwrite(buffer, 1, 54, fptr_stego_image);
   return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
   if(encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
       return e_success;
   else
       return e_failure;
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
   char buffer[8];	
   for (int i =0;i < size;i++)
   {
     fread(buffer, 8, 1, fptr_src_image);	   
     encode_byte_to_lsb(data[i], buffer);
     fwrite(buffer, 1, 8, fptr_stego_image);
   } 
   return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
  for(int i = 0; i < 8; i++)
     image_buffer[i] = (image_buffer[i] & 0xfe) | (data & (1 << i)) >> i;
}
Status encode_size_to_lsb(int size, char *image_buffer)
{
  for(int i = 0;i < 32 ;i++)
     image_buffer[i] = (image_buffer[i] & 0xfe) | (size & (1 << i)) >> i;
}

Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
  char buffer[32];
  fread(buffer, 32, 1, encInfo->fptr_src_image);
  encode_size_to_lsb(extn_size, buffer);
  fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
  return e_success;
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
  if(encode_data_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
     return e_success;
  else
     return e_failure;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
   char buffer[32];
   fread(buffer, 32, 1, encInfo->fptr_src_image);
   encode_size_to_lsb(file_size , buffer);
   fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
   return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
   fseek(encInfo->fptr_secret, 0, SEEK_SET);
   char buffer[encInfo->size_secret_file];
   fread(buffer, encInfo->size_secret_file, 1, encInfo->fptr_secret);
   if(encode_data_to_image(buffer, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
      return e_success;
   else
      return e_failure;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
  char ch;
  while(fread(&ch, 1, 1, fptr_src) != 0)
  fwrite(&ch, 1, 1,fptr_dest);
  //we can use feof also
  //fgetc, fputc
  return e_success;
}

