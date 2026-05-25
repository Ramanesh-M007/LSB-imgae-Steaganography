
// Name : Ramanesh M
// Batch : 25039 - 003
// Date of completion : 14/02/2026


#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *argv[]) // function definition check operation
{
    if(strcmp(argv[1],"-e") == 0)  // checks for it is encode
    {
        return e_encode;  // returns e_encode (0)
    }
    else if(strcmp(argv[1],"-d") == 0)  // checks for it is decode
    {
        return e_decode;  // returns e_decode (1)
    }
    else // if neither encode nor decode
    {
        return e_unsupported;  // returns unsupported (2)
    }
}


int main(int argc, char *argv[])  // main function which has argc and argv
{
    EncodeInfo encInfo;  // struct definition encode
    DecodeInfo decInfo;  // struct definition decode

    int ret = check_operation_type(argv);  // function call chech_operation_type
    if(ret==e_encode) // if it is success
    {
        int ret1 = read_and_validate_encode_args(argv, &encInfo);  // function call read and validate args
        if(ret1==e_success)  // if it is success
        {
            printf("Read and Validation done successfully...\n");
            int ret2 = do_encoding(&encInfo);  // function call do_encoding
            if(ret2==e_failure) // if it failure
            {
                exit(0);  // terminate program.
            }
            
        }
        else // if it is failure 
        {
            printf("Required argument is insufficient!!!  Pass atleast 4 \n");  // error msg
            exit(0);  // terminates program
        }
    }
    else if(ret==e_decode)
    {
        int deret1 = read_and_validate_decode_args(argv, &decInfo);  // function call read and validate decode 
        if(deret1==d_success)
        {
            printf("Read and Validation done successfully...\n");
            int dret2 = do_decoding(&decInfo);
            if(dret2==e_failure) // if it failure
            {
                exit(0);  // terminate program.
            }
        }
        else // if it is failure 
        {
            printf("Required argument is insufficient!!!  Pass atleast 3 \n");  // error msg
            exit(0);  // terminates program
        }
    }
    else // if it is unsupported 
    {
        printf("Unsupported format type give encode or decode...\n");
        exit(0);  // terminates the program
    }
    
    return 0;
}
