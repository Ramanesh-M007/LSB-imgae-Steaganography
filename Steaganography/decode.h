#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

typedef struct _DecodeInfo
{
    /* Stego_out Image Info */
    char *stegoin_image_fname;
    FILE *fptr_stegoin_image;

    /* Output secret File Info */
    char secretout_fname[100];
    FILE *fptr_secret_out;
    uint out_extn_secret_file_size;
    uint Text_file_size;


} DecodeInfo;

/* Decoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate decode args from argv */
De_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
De_Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
De_Status open_files_decode(DecodeInfo *decInfo);

/* Store Magic String */
De_Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode secret file size */
De_Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extenstion */
De_Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files for text */
De_Status open_files_decode_txt(DecodeInfo *decInfo);

/* Decode secret file size */
De_Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data*/
De_Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a size into MSB of string data array */
De_Status decode_size_to_msb(char *imageBuffer);

/* Decode a byte into MSB of string data array */
De_Status decode_byte_to_msb(char *image_buffer);


#endif