#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

int main(int argc, char *argv[])
{
    // ./a.out 
    //validate argc > 1
  int ret = check_operation_type(argv[1]);

   if(ret == e_encode)
   {
    if(argc == 4 || argc == 5)
    {
      printf("Encoding is selected\n");
      EncodeInfo encInfo;    //Structure var for Encoding
      if(read_and_validate_encode_args(argv,&encInfo) == e_success)
      {
         printf("Read and validation Success\n");
         if(do_encoding(&encInfo) == e_success)
           {
            printf("Encoding is Success\n");
	    return e_success;
	   }
	 else
	   {
	   printf("Encoding Failed\n");
	   return e_failure;
	   }		
       }
       else
       {
	printf("Read and validation Failed\n");
	return e_failure;
       }
      }
     else
     {
        printf("Invalid Arguments.\n");
          return 1;
     }		      	
   }
   else if(ret == e_decode)
   {
      printf("Decoding is selected\n");
      DecodeInfo decInfo;   //Structure var for Decoding
     if(read_and_validate_decode_args(argv,&decInfo) == e_success)
     {
       printf("Read and validation Success\n");
       if(do_decoding(&decInfo) == e_success)
       {
          printf("Decoding is Success\n");
          return e_success;
        }
       else
       {
          printf("Decoding Failed\n");
	   return e_failure;
       }  
     }
     else
     {
        printf("Read and Validation Failed\n");
        return e_failure;
      }
   }
  
   else
   {
     printf("Invalid Operation\n");
     return e_failure;
   }
   
    return 0;
}
OperationType check_operation_type(char *argv)
{
   //argv---> -e--> return e_encode
    if(strcmp(argv,"-e")==0)
       return e_encode;
   //argv-->  -d--->return e_docode
    else if(strcmp(argv, "-d")==0)
	return e_decode;
   //other options=> return e_unsupported
     else
       return e_unsupported;
}
