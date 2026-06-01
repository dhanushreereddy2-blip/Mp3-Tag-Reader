#include "header.h"//it is user defined so it is in double code

void MP3_view(FILE *fp)
{
    /* Skip first 10 bytes (ID3 header)*/
    fseek(fp,10,SEEK_SET);//fseek(fp,7,SEEK_CUR);  

    for(int i=0;i<6;i++)   
     {
    char str[5];
    fread(str,4,1,fp);// Read 4 bytes (frame name)
    str[4]='\0';//it will print TIT2

     /*Reverse bytes (big endian to little endian)*/
    int size;  //reading next 4 bytes
    unsigned char b[4];
    fread(b,4,1,fp);
    for(int i=0;i<4/2;i++)
    {
        char temp = b[i];
        b[i] = b[3-i];
        b[3-i] = temp;
    }
    size = *(int*)b;  //treat these 4 bytes as int or read bytes as an integer // Convert 4 bytes into integer size

    // Check for zero byte (not actually used further)
    for(int i=0;i<4;i++)
    {
        if(b[i] == 0)
        break;
    }
   
    fseek(fp,2,SEEK_CUR);// Skip 2 flag bytes

    unsigned char encoding;// To store text encoding type
    fread(&encoding,1,1,fp); // one byte  for text frame like how it is stored

    char str1[size];
    fread(str1,size-1,1,fp);
    str1[size-1] = '\0';
    
    int len = strlen(str1);  //to remove newline or extra line after editing
    if(len > 0 && str1[len-1] == '\n')
    {
        str1[len - 1] = '\0';
    }

    printf("%s: %s\n",str,str1);   // Print frame name and value
    }

}