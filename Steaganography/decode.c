#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "decode.h"
#include "types.h"
#include "common.h"


De_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)  // function definition read and validate decode
{
    int dcount=0,j=0;
    while(argv[j]!=NULL)
    {
        dcount++;  // increments count upto null
        j++;
    }
    char arr[5];
    int a,c;
    if(dcount==4)  // if count is 4
    {
        char brr[(strlen(argv[3]))-4];
        if (strlen(argv[2]) < 6 ) // checks for strlen less than 4
            return d_failure;  // returns e_failure (1)
    a=c=0;
    int g = strlen(argv[2]) - 4; // stores the length
    for(int i=g;i<g+4;i++)
    {
        arr[a++]=argv[2][i];  // appends the argv[2]
    }
    arr[a]='\0';
    for(int i=0;argv[3][i]!=0;i++)
    {
        if(argv[3][i]!='.')  // checks for the '.' operator
        {
            brr[c++]=argv[3][i];  // appends the character upto '.' 
        }
        else
        {
            break;    // breaks out of the loop
        }
    }
    brr[c]='\0';
    if(strcmp(arr,".bmp")==0)  // checks for the extention .bmp
    {
        decInfo->stegoin_image_fname=argv[2];  // stores the argv[2]
        strcpy(decInfo->secretout_fname,brr);  // stores brr 
        return d_success;  // returns d_success (0)
    }
    else
    {
        return d_failure;  // returns d_failure (1)
    }
    }

    else if(dcount==3)
    {
        if (strlen(argv[2]) < 6) // checks for strlen less than 4
            return d_failure;  // returns d_failure (1)
    int a=0;
    int g = strlen(argv[2]) - 4; // stores the length
    for(int i=g;i<g+4;i++)
    {
        arr[a++]=argv[2][i];  // appends the argv[2]
    }
    arr[a]='\0';
    if(strcmp(arr,".bmp")==0)  // string comparison with .bmp
    {
        decInfo->stegoin_image_fname=argv[2];  // stores the 2nd argument
        strcpy(decInfo->secretout_fname,"output");  // copyies the output to decInfo->secret filename
        return d_success;  // return d_success (0)
    }
    else
    {
        return d_failure;  // returns d_failure (1)
    }
    }
    else
    {
        return d_failure;  // returns d_failure (1)
    }
}

De_Status do_decoding(DecodeInfo *decInfo)   // function call do decoding
{
    int dret = open_files_decode(decInfo);  // function call open files for decode
    if(dret==d_success)  // checks for success
    {
        printf("File opened successfully...\n");   // prints success message 
    }
    else
    {
        printf("File is not opened\n");  // prints failure message
        return d_failure;   // returns d_failure (1)
    }

    int dret1 = decode_magic_string(MAGIC_STRING,decInfo);   // function call decode magic string
    if(dret1==d_success)  // checks for success
    {
        printf("Magic string matched and decoded successfully...\n");  // prints success message
    }
    else
    {
        printf("Magic string not matched and neither decoded successfully...\n");  // prints failure message
    }
    int dret2 = decode_secret_file_extn_size(decInfo);  // function call decode secret file extn size
    if(dret2==d_success)  // checks for success
    {
        printf("Text file extension decoded successfully...\n");  // prints success message
    }
    else
    {
        printf("Text file extension decoded successfully...\n");  // prints failure message
    }
    int dret3 = decode_secret_file_extn(decInfo);  // function call decode secret file extn
    if(dret==d_success)  // checks for success
    {
        printf("Text file decoded successfully...\n");  // prints success message
    }
    else
    {
        printf("Text file not decoded successfully...\n");  // prints failure message
    }
    int dret4 = open_files_decode_txt(decInfo);  // function call open files decode txt
    if(dret4==d_success)  // checks for success
    {
        printf("Text file opened successfully..\n");  // prints success message
    }
    else
    {
        printf("Text file not opened successfully..\n");  // prints failure message
    }
    int dret5 = decode_secret_file_size(decInfo);  // function call decode secret file size
    if(dret5==d_success)  // checks for success
    {
        printf("Secret file size decoded successfully...\n");  // prints success message
    }
    else
    {
        printf("Secret file size not decode successfully...\n");  // prints failure message
    }
    int dret6 = decode_secret_file_data(decInfo);  // function call decode secret file data
    if(dret==d_success)  // checks for success
    {
        printf("Secret data decoded successfully...\n");  // prints success message
    }
    else
    {
        printf("Secret data not decoded successfully...\n");  // prints failure message
    }

}

De_Status open_files_decode(DecodeInfo *decInfo)  // function definition open files decode
{
    // encoded Image file
    decInfo->fptr_stegoin_image= fopen(decInfo->stegoin_image_fname, "rb");  // open steagoout bmp image in read mode
    // Do Error handling
    if (decInfo->fptr_stegoin_image == NULL)  // checks for NULL
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stegoin_image_fname); // prints error to stderr

    	return d_failure;   // returns d_failure (1)
    }
    return d_success;  // returns d_success (0)
}

De_Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)  // function definition  decode magic string
{
    char buf[8];   // buffer of 8 character
    int len = strlen(magic_string);  // stores length of magic string
    char str[len+ 1];
    fseek(decInfo->fptr_stegoin_image,54,SEEK_SET);  // fseek moves offset position to 54 byte
    for(int i=0;i<len;i++)  // for loops runs upto len times
    {
        fread(buf,1,8,decInfo->fptr_stegoin_image);  // reads a 8 charater from the image
        str[i]=decode_byte_to_msb(buf);  // function call decode byte to msb
    }
    str[len] = '\0';  // adds null character at end of the string

    if(strcmp(str, magic_string) == 0)  // string compare with the decode str and magic string
    {
        return d_success;   // returns d_success (0)
    }
    else
    {
        return d_failure;  // returns d_failure (1)
    }
}

De_Status decode_secret_file_extn_size(DecodeInfo *decInfo) // function definition decode secret file extn size
{
    char buf[32];  // buffer of 32 character

    fread(buf,1,32,decInfo->fptr_stegoin_image);  // reads a 32 charater from the image
    decInfo->out_extn_secret_file_size=decode_size_to_msb(buf);  // function call decode size to msb and stores the secret file extn size 
}

De_Status decode_secret_file_extn(DecodeInfo *decInfo)  // function definition decode secret file extn
{
    char buf[8];   // buffer of 8 character
    int len=decInfo->out_extn_secret_file_size;  // stores the file extn size in len
    char str[len+1];  // charater string with lenght len

    for(int i=0;i<len;i++)  // for loops runs upto len times
    {
        fread(buf,1,8,decInfo->fptr_stegoin_image);   // reads a 8 charater from the image
        str[i]=decode_byte_to_msb(buf);  // function call decode byte to msb and stores the result in str
    }
    str[len]='\0';  // adds null character at end of the string
    strcat(decInfo->secretout_fname,str);  // copies str to decInfo->secretout_fname
    
    return d_success;  // returns d_success (0)
}

De_Status decode_secret_file_size(DecodeInfo *decInfo) // function definition decode secret file size
{
    char buf[32];  // buffer of 32 character
    fread(buf,1,32,decInfo->fptr_stegoin_image);  // reads a 32 charater from the image
    decInfo->Text_file_size=decode_size_to_msb(buf);  // function call decode size to msb and stores size to decInfo->Text_file_size

    return d_success;  // returns d_success (0)
}

De_Status decode_secret_file_data(DecodeInfo *decInfo)  // function definition decode secret file data
{
    char buf[8];  // buffer of 8 character
    int len = decInfo->Text_file_size;  // stores the lenght of file size lenght in len
    char ch;  // char ch 

    for(int i=0;i<len;i++)  // for loop runs for len times
    {
        fread(buf,1,8,decInfo->fptr_stegoin_image);  // reads a 8 charater from the image
        fprintf(decInfo->fptr_secret_out,"%c",decode_byte_to_msb(buf));  // function call decode byte to msb and prints to the output file
    }

    return d_success;  // returns d_success (0)
}
De_Status open_files_decode_txt(DecodeInfo *decInfo)  // function definition open files decode to txt
{
    // encoded Image file
    decInfo->fptr_secret_out= fopen(decInfo->secretout_fname, "wb");  // open steagoout bmp image in read mode
    // Do Error handling
    if (decInfo->fptr_secret_out == NULL)  // checks for NULL
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secretout_fname); // prints error to stderr

    	return d_failure;  // returns d_failure (1)
    }
    return d_success;  // returns d_success (0)

}

De_Status decode_byte_to_msb(char *image_buffer)  // function definition decode byte to msb
{
    int sum=0;  // sum intializes to 0
    for(int i=0;i<8;i++)  // runs loop upto 8 times for decode
    {
        sum<<=1; // left shift with 1
        sum|=image_buffer[i]&1;  // sums up with the 0th lsb bit to msb bit one by one
    }

   return (char)sum;  // returns the sum in char form
}

De_Status decode_size_to_msb(char *imageBuffer)
{
    int sum=0;  // sum intializes to 0
    for(int i=0;i<32;i++)  // runs loop upto 8 times for decode
    {
        sum<<=1;  // left shift with 1
        sum|=imageBuffer[i]&1;  // sums up with the 0th lsb bit to msb bit one by one
    }

    return sum;   // returns sum as integer
}

