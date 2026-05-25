#include <stdio.h>
#include<string.h>
#include<stdlib.h>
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

uint get_image_size_for_bmp(FILE *fptr_image)  // function definition get image size for bmp
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);  // sets the offset position to 18

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);  // reads 1 bit for as width
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);  // reads 1 bit for as height
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;   // calculates the total size of the image
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)  // function definition read and validate
{
    int count=0,j=0;
    while(argv[j]!=NULL)  // checks upto null
    {
        count++;  // increments count upto null
        j++;
    }
    char arr[5],crr[5];  // declaration of 2 array
    int a,b,c;
    if(count==5)  // if count is 5
    {
        if (strlen(argv[2]) < 6 || strlen(argv[4]) < 6) // checks for strlen less than 4
            return e_failure;  // returns e_failure (1)
    a=c=0;
    int p = strlen(argv[2]) - 4,l = strlen(argv[4])-4; // stores the length
    for(int i=p;i<p+4;i++)
    {
        arr[a]=argv[2][i];  // appends the argv[2]
        a++;
    }
    arr[a]='\0';  // adds the null character at end
    for(int i=l;i<l+4;i++)
    {
        crr[c]=argv[4][i];  // appends the argv[4]
        c++;
    }
    crr[c]='\0'; // adds the null character at end

    if(strcmp(arr,".bmp")==0)  // checks for bmp extn
    {
        char *dot = strrchr(argv[3], '.');   // find last dot
        if(dot == NULL || strlen(dot) <= 1)
        {
            return e_failure;   // no extension or no char after dot
        }
            strcpy(encInfo->extn_secret_file, dot); //store extension in structure
            if(strcmp(crr,".bmp")==0)  // checks for bmp extn
            {
                encInfo->src_image_fname=argv[2];  // stores the argv[2] into src image
                encInfo->secret_fname=argv[3];  // stores the argv[3] into secret_fname
                encInfo->stego_image_fname=argv[4];  // stores argv[4] into stego_image_fname
                return e_success; // returns e_success (0)
            }
            else
            {
                return e_failure;  // retunrs e_failure  (1)
            }
    }
    else
    {
        return e_failure;  // retunrs e_failure  (1)
    }
    }
    else if(count==4)  // if count is 4
    {
        if (strlen(argv[2]) < 6)  // checks for strlen less than 4
            return e_failure;  // returns e_failure (1)
        a=0;
        int p = strlen(argv[2]) - 4;  // stores length of the string
        for(int i=p;i<p+4;i++)
        {
            arr[a]=argv[2][i];  // appends the argv[2]
            a++;
        }
        arr[a]='\0';
        if(strcmp(arr,".bmp")==0)  // checks for bmp extn
        {
            char *dot = strrchr(argv[3], '.');   // find last dot
            if(dot == NULL || strlen(dot) <= 1)
            {
                return e_failure;   // no extension or no char after dot
            }
                strcpy(encInfo->extn_secret_file, dot); //store extension in structure
                encInfo->src_image_fname=argv[2];   // stores the argv[2] into src image
                encInfo->secret_fname=argv[3];  // stores the argv[3] into secret_fname
                encInfo->stego_image_fname="steagoout.bmp";  // stores "steagoout.bmp" into stego_image_fname
                return e_success;  // retunrs e_success  (0)
        }
        else
        {
            return e_failure;  // retunrs e_failure  (1)
        }
    }
    else
    {
        return e_failure;  // retunrs e_failure  (1)
    }
}

Status do_encoding(EncodeInfo *encInfo)  // function definition do encoding
{
    
    int ret = open_files(encInfo);  // function call open files
    if(ret==e_success)  // checks for success
    {
        printf("File opened successfully...\n");  // prints the success msg
    }
    else
    {
        printf("File is not opened\n");  // prints the failure msg
        return e_failure;  // returns e_failure (1) 
    }

    int ret1=check_capacity(encInfo); // function definition check capacity
    if(ret1==e_success)  // checks for success
    {
        printf("Capacity Checked successfully and with in memory image...\n");  // prints the success msg
    }
    else
    {
        printf("Capacity checked and the image size less...\n");  // prints the failure msg
    }

    int ret2 = copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image); // function call copy bmp header
    if(ret2==e_success)  // checks for success
    {
        printf("Header file is copied successfully to the destination image...\n");  // prints the success msg
    }
    else
    {
        printf("Header file is not copied...\n");  // prints the failure msg
    }

    int ret3=encode_magic_string(MAGIC_STRING,encInfo); // function call encode magic string 
    if(ret3==e_success)  // checks for success
    {
        printf("Magic string encoded successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Magic string not encoded...\n");  // prints the failure msg
    }

    int ret4 = encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo);  // function call encode secret  file extn size
    if(ret4==e_success)  // checks for success
    {
        printf("Secret file extension size encoded successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Secret file extention size not encoded...\n");  // prints the failure msg
    }

    int ret5 = encode_secret_file_extn(encInfo->extn_secret_file,encInfo);  // function call encode secret file extn
    if(ret5==e_success) // checks for success
    {
        printf("Secret file extention encoded successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Secret file extention not encoded...\n");  // prints the failure msg
    }

    int ret6 = encode_secret_file_size(encInfo->size_secret_file,encInfo);  // function call encode secret file size
    if(ret6==e_success)  // checks for success
    {
        printf("Secret file size encoded successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Secret file size not encoded successfully...\n");  // prints the failure msg
    }

    int ret7=encode_secret_file_data(encInfo); // function call encode secret file data
    if(ret7==e_success)  // checks for success
    {
        printf("Secret file data encoded successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Secret file data not encode successfully...\n");  // prints the failure msg
    }

    int ret8 = copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image); // function call copy remaining data
    if(ret8==e_success)  // checks for success
    {
        printf("Remaining data gets copied successfully...\n");  // prints the success msg
    }
    else
    {
        printf("Remaining data not copied successfully...\n");  // prints the failure msg
    }

}

Status open_files(EncodeInfo *encInfo)  // function definition open files
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");  // open bmp image in read mode
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)  // checks for NULL
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname); // prints error to stderr

    	return e_failure;  // returns e_failure (1)
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");  // open secret file in read mode
    // Do Error handling
    if (encInfo->fptr_secret == NULL)  // checks for NULL
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname); // prints error to stderr

    	return e_failure;  // returns e_failure (1)
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");  // open stego image in write mode
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)  // checks for NULL
    {                                                                                                      
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);  // prints error to stderr

    	return e_failure;  // returns e_failure (1)
    }

    // No failure return e_success
    return e_success;  // returns e_success (0)
}

Status check_capacity(EncodeInfo *encInfo)  // function call check capacity
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); // function call get image size and store value in image capacity

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret); // function call get secret file size and store in size secret

    if((encInfo->image_capacity) >  16 + 32 + 32 + 32 + 54 + encInfo->size_secret_file*8 ) // checks for image size is greater than extns,header, scret file size
    {
        return e_success;  // returns e_success (0)
    }
    else
    {
        return e_failure;  // returns e_failure (1)
    }
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)  // function defintion copy bmp header 
{
    rewind(fptr_src_image); // sets the offset position to 0th point
    char buffer[54];  // taking buffer of 54 character
    fread(buffer,1,54,fptr_src_image);  // reading the src image bits to buffer
    fwrite(buffer,1,54,fptr_dest_image); // writing to dest image from the buffer

    return e_success;  // returns e_success (0) 
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)  // function definiton encode magic string
{
    char buf[8];  // buffer for 8 byte
    for(int i=0;i<strlen(magic_string);i++)  // runs the loop for lenght of magic string times
    {
        fread(buf,8,1,encInfo->fptr_src_image);  // reads the 8 byte from the src image
        encode_byte_to_lsb(magic_string[i],buf);  // function call encode to lsb 
        fwrite(buf,1,8,encInfo->fptr_stego_image);  // writes the data of 8 byte from buffer to the stego image
    }
    return e_success;  // return e_success (0)
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)  // function definition encode ext file size
{
    char ext_file_size[32];  // buffer for 32 byte
    fread(ext_file_size,1,32,encInfo->fptr_src_image);  // reads the 32 byte from the src image
    encode_size_to_lsb(size,ext_file_size);   // function call size to lsb
    fwrite(ext_file_size,1,32,encInfo->fptr_stego_image);  // writes the data of 32 byte from buffer to the stego image
    return e_success;  // return e_success (0)
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)  // function definiton encode file extn
{
    char ext_file[8];  // buffer for 8 byte
    for(int i=0;i<strlen(file_extn);i++)  // runs the loop for lenght of file_extn times
    {
        fread(ext_file,1,8,encInfo->fptr_src_image);  // reads the 8 byte from the src image
        encode_byte_to_lsb(file_extn[i],ext_file);  // function call encode to lsb
        fwrite(ext_file,1,8,encInfo->fptr_stego_image); // writes the data of 8 byte from buffer to the stego image
    }
    return e_success;  // return e_success (0)
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)  // function definition encode secret file size
{
    char txt_file_size[32];  // buffer for 32 byte
    fread(txt_file_size,1,32,encInfo->fptr_src_image); // reads the 32 byte from the src image
    encode_size_to_lsb(file_size,txt_file_size);  // function call size to lsb
    fwrite(txt_file_size,1,32,encInfo->fptr_stego_image); // writes the data of 32 byte from buffer to the stego image
    return e_success;  // return e_success
}
Status encode_secret_file_data(EncodeInfo *encInfo)  // function definition encode serect file data
{
    char secret_data_bit;
    char ext_file_data[8];  // buffer for 8 byte
    rewind(encInfo->fptr_secret);  // sets the offset position to 0th position
    for(int i=0;i<encInfo->size_secret_file;i++)   // loop runs the encInfo->size_secret_file length times
    {
        fread(&secret_data_bit,1,1,encInfo->fptr_secret);  // reads 1 byte from the secret file
        fread(ext_file_data,1,8,encInfo->fptr_src_image);  // reads 8 byte from src_image
        encode_byte_to_lsb(secret_data_bit,ext_file_data); // function call encode to lsb
        fwrite(ext_file_data,1,8,encInfo->fptr_stego_image);  // writes the data of 8 byte from buffer to the stego image
    }
    return e_success;  // returns e_success
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)  // function call copy remaining data
{
    char s[1000];
    int ch;  // declare int ch
    while((ch=fread(s,1,sizeof(s),fptr_src))>0)  // runs the loop upto the end of file
    {
        fwrite(s,1,ch,fptr_dest);  // copy the remaining data into dest image (stego image)
    }

    return e_success;  // return e_success (0)
}

Status encode_byte_to_lsb(char data, char *image_buffer)  // function definition encode byte to lsb
{
    for(int i=7,j=0;i>=0,j<=7;i--,j++)  // loop runs 8 times
    {
        image_buffer[j]= (((data >> i) & 1 ) | (image_buffer[j] & ~(1<<0)));  // takes msb bit of data and encodes into lsb of image buffer one by one
    }
}

Status encode_size_to_lsb(int size, char *imageBuffer)  // function defition encode size to lsb
{
    for(int i=31,j=0;i>=0,j<=31;i--,j++)  // loop runs 32 times
    {
        imageBuffer[j]= (((size >> i) & 1 ) | (imageBuffer[j] & ~(1<<0))); // takes msb bit of data and encodes into lsb of image buffer one by one
    }
}

uint get_file_size(FILE *fptr) // function definition get file size
{
    fseek(fptr, 0, SEEK_END);  // to set the offset to end of the file
    int size = ftell(fptr);  // counts the no of character
    return size;  // returns the size
}
