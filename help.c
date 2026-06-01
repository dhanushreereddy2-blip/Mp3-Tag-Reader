#include "header.h"

void MP3_help(FILE *fp)
{
   printf("\n ---------MP3 TAG READER HELP FUNCTION--------\n"); // Display help header

   printf("Enter -v to view all MP3 tags\n");// Option to view tags
   printf("Enter -e to edit all MP3 tags\n");// Option to edit tags
   printf("Enter -h to display help menu\n");// Option to show help tags
  
   printf("\nENTER TAG TO EDIT:\n");
   printf("Enter -t to Edit the tag Title\n");
   printf("Enter -a to Edit the tag Artist\n");
   printf("Enter -A to Edit the tag Album\n");
   printf("Enter -y to Edit the tag Year\n");
   printf("Enter -g to Edit the tag Genre\n");
   printf("Enter -c to Edit the tag Comment\n");

   printf("\nExample:\n");  // Example usage section
   printf("Enter option (-v / -e / - h): -e\n");
   printf("Enter what you want to edit (-t/-a/-A/-y/-g/-c):-t\n");
}