/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: float_util.c */
/* utility to generate or read a file of float data to test pipes */
#include <stdio.h>
#include <string.h>
/*  #include <sys/file.h>   not available on the PC  */
#include "pc_file.h"		/*  PC Substitute for above */
void exit();
char *malloc();


main(argc, argv)
int argc;
char *argv[];
{
   char choice[20], filename[100];

   if(argc == 1)  {
      printf("Usage: %s [write | read] [filename]\n", argv[0]);
      puts("Enter w to create a file, r to read:");
      gets(choice);
   }
   else 
      strcpy(choice, argv[1]);
   if(argc > 2)
      strcpy(filename, argv[2]);
   else
      strcpy(filename, "");

   if(choice[0] == 'w')
      write_floats(filename);
   else
      read_floats(filename);
}

write_floats(file)
char file[];
{
   char filename[100];
   int filehand;
   long num, i;
   float *buf, x;
   
   strcpy(filename, file);
   if(strlen(filename) == 0) {
      puts("enter name of data file to create");
      gets(filename);
   }
   filehand = open(filename, O_CREAT | O_TRUNC | O_WRONLY, 0777);
   if(filehand == 0) {
      fprintf(stderr, "Cannot open file %s for write\n", filename);
      exit(0);
   }
   puts("enter number of data items desired");
   fscanf(stdin, "%ld", &num);
   buf = (float *)malloc(sizeof(float) * num);
   for(i=0, x=1.1; i < num; i++, x+=0.4567) {  /* insert arbitrary numbers */
      buf[i] =  x;
      printf("%f\n", buf[i]);
   }
   write(filehand, (char *)buf, (int)(sizeof(float) * num) );    
   close(filehand);
}


read_floats(file)
char file[];
{
   char filename[100];
   int filehand;
   long num, i, total, bytesread, numread;
   float *buf;

   strcpy(filename, file);
   if(strlen(filename) == 0) {
      puts("enter name of data file to read");
      gets(filename);
   }
   filehand = open(filename, O_RDONLY);
   if(filehand == 0) {
      fprintf(stderr, "Cannot open file %s for read", filename);
      exit(0);
   }
   num = 5; total = 0;
   buf = (float *)malloc(sizeof(float) * num);
   while((bytesread = 
              read(filehand, (char *)buf, (int)(sizeof(float) * num) )) > 0) {
      numread = bytesread/sizeof(float);
      for(i=0; i < numread; i++)
         printf("%f  ", buf[i]);
      puts("");
      total+=numread;
   }
   printf("Total read: %ld\n", total);
   close(filehand);
}
