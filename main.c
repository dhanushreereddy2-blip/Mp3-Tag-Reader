/*
Description:
Name     : Dhanushree Reddy.M.Y
Code Name: MP3 Tag Reader
Date     : 25/02/2026
*/


#include<stdio.h>
#include "header.h"

int main()
{
      FILE *fp;
      if((fp = fopen("sample.mp3","rb"))==NULL)  // Open the MP3 file in read binary mode
      {
          printf("file not found\n");
          return 1;
      }

      char buffer[4];  // Buffer to check whether file is MP3 (ID3 tag)
      fread(buffer,3,1,fp);
      buffer[3]='\0';
    
      if(strcmp(buffer,"ID3")!=0) 
      {
        printf("It is  not an MP3 file\n");
         fclose(fp);
       return 10;
      }
     rewind(fp);    // Move file pointer back to beginning

    char option[10];      // Store user option
    printf("Select the option(-v/-e/-h):\n");
    scanf("%s",option);     // Read user choice
    if(strcmp(option,"-v") == 0)
    {
        MP3_view(fp);  
    }
    else if(strcmp(option,"-e") == 0)
    {    
        char tag[5];
        char required_tag[5];
        char new_value[100];
        printf("Enter what you want to edit(-t/-a/-A/-y/-g/-c):");
        scanf("%s",tag);

    /* Map user option to corresponding ID3 tag*/
      if(strcmp(tag,"-t")==0) 
         strcpy(required_tag,"TIT2"); // Title
      else if(strcmp(tag,"-a")==0)
         strcpy(required_tag,"TPE1");  // Artist
      else if(strcmp(tag,"-A")==0)
          strcpy(required_tag,"TALB");  // Album
      else if(strcmp(tag,"-y")==0)
          strcpy(required_tag,"TYER");   // Year
      else if(strcmp(tag,"-g")==0)
          strcpy(required_tag,"TCON"); // Genre
      else if(strcmp(tag,"-c")==0)
          strcpy(required_tag,"COMM");//comment
        else
        {
         printf("Invalid edit option\n");
         return 0;
        }

         printf("Enter the new value:");  //enter new tag
         getchar(); //clear leftover newline
         fgets(new_value,sizeof(new_value),stdin);


        MP3_edit(fp,required_tag,new_value);
    }
    else if(strcmp(option,"-h") == 0) // If user selects help option
    {    
        printf("MP3 help selected\n");
       MP3_help(fp); // Call help function
    }
    else
    {
        printf("Invalid choice\n");
    }
    fclose(fp);
    return 0;
}