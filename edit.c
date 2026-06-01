#include "header.h"
#include<stdlib.h>

void MP3_edit(FILE *fp,char *required_tag,char *new_value)
{
    char buffer[100];
    char tag[5];
    FILE *fp1,*fp2;
   
    fp1 = fopen("sample.mp3","rb"); // Open original file in read mode
    fp2 = fopen("temp.mp3","wb");   // Open temp file in write mode

    // Check if files opened successfully
    if(fp1 == NULL || fp2 == NULL)
    {
        printf("File open error\n");
        return;
    }

    fread(buffer,10,1,fp1); //read first 10 bytes
    fwrite(buffer,10,1,fp2); //write header to new file

    // for(int i=0;i<10;i++)
    // {
    //     printf("%02X ",(unsigned char)buffer[i]);   //to confirm it is copied or not
    // }  
       //
       // printf("\n");

       while(1)  // Loop to read each frame
       {
       char tag[5];
       if(fread(tag,1,4,fp1)!=4) 
       break;
       tag[4] ='\0';
       if(tag[0]=='\0')
       break;

       unsigned char size_bytes[4];  //converting big to little
       fread(size_bytes,1,4,fp1);  
       int size = (size_bytes[0] <<21) |
                  (size_bytes[1] <<16) |
                  (size_bytes[2] <<8)  |
                  (size_bytes[3] );
        if(size <=0 || size > 1000000)  // Safety check
        {
            printf("Invalid framesize detected\n");
            break;
        }  //this is for safety prevents malloc crash (it tells how many bytes to allocate) bcz malloc size is dangerous.

        char flags[2];
        fread(flags,1,2,fp1); //2 bytes of flag 1 byte null

        char *info = malloc(size+1);  //why size+1 sometimes frame data is treated like a string (end with '\0')prevent overflow
        if(info == NULL)  //you are writing into 0th address so to prevent segmentation fault add printf
        {
            printf("Memory allocation failed\n");
            break;
        }

        fread(info,1,size,fp1);

        if(strcmp(tag,required_tag)==0)
        {
            printf("Tag found: %s\n",tag);

            int new_size = 1+strlen(new_value);

            unsigned char new_size_bytes[4]; 
              new_size_bytes[0] = (new_size >> 24) & 0XFF;
              new_size_bytes[1] = (new_size >> 16) & 0XFF;
              new_size_bytes[2] = (new_size >> 8) & 0XFF;
              new_size_bytes[3] =  new_size & 0XFF;   
              
            fwrite(tag,1,4,fp2);  //write new tag into new file
            fwrite(new_size_bytes,1,4,fp2);
            fwrite(flags,1,2,fp2);  //copying flags without changing
            unsigned char encoding = 0x00;
            fwrite(&encoding,1,1,fp2); // one byte  for text frame like how it is stored
            fwrite(new_value,1,strlen(new_value),fp2);
            free(info); //why free bcz memory allocated in heap so or memory leak happens
            continue;

        }
        else   //copy old or remaining info
        {
            fwrite(tag,1,4,fp2);
            fwrite(size_bytes,1,4,fp2);
            fwrite(flags,1,2,fp2);
            fwrite(info,1,size,fp2); 
            free(info);
             
        }
    }
      //copy remaining data
    int ch;
    while((ch=getc(fp1))!=EOF)
    {
        putc(ch,fp2);
    }

    fclose(fp1);
    fclose(fp2);

    remove("sample.mp3");
    rename("temp.mp3","sample.mp3");

    printf("Tag updated successfully!\n");



}