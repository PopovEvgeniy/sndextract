#include "sndextract.h"
#include "format.h"
#include "exitcode.h"

void show_intro();
void show_message(const char *message);
void show_error(const char *message);
void show_progress(const unsigned long int start,const unsigned long int stop);
void check_name(const char *name,const char *message,const int code);
FILE *open_input_file(const char *name);
FILE *create_output_file(const char *name);
void close_output_file(FILE *output);
void read_data(void *data,const size_t length,FILE *input);
void write_data(const void *data,const size_t length,FILE *output);
unsigned long int get_position(FILE *target);
void go_offset(FILE *target,const unsigned long int offset);
char *get_memory(const size_t length);
void check_signature(const char *signature);
unsigned long int get_file_size(FILE *target);
void data_dump(FILE *input,FILE *output,const size_t length);
void fast_data_dump(FILE *input,FILE *output,const size_t length);
void write_output_file(FILE *input,const char *name,const size_t length);
size_t get_name_without_extension_length(const char *source);
char *get_name_without_extension(const char *name);
char *get_name(const unsigned long int index,const char *name_without_extension,const char *extension);
head read_head(FILE *target);
subhead read_subhead(FILE *target);
void extract(FILE *input,const char *name);
void extract_last(FILE *input,const char *name,const unsigned long int snd_size);
void work(const char *file);

int main(int argc, char *argv[])
{
 show_intro();
 switch (argc)
 {
  case 1:
  show_error("You must give a target file name as the command-line argument!");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
  case 2:
  show_message("Working...");
  work(argv[1]);
  show_message("The work has been finished");
  break;
  default:
  show_error("You gave too many command-line arguments");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
 }
 return 0;
}

void show_intro()
{
 putchar('\n');
 puts("SND EXTRACT 2.8");
 puts("Mugen sound extractor by Popov Evgeniy Alekseyevich, 2008-2026 years");
 puts("This program is distributed under the GNU GENERAL PUBLIC LICENSE (version 2 or later) terms");
}

void show_message(const char *message)
{
 putchar('\n');
 puts(message);
}

void show_error(const char *message)
{
 fputc('\n',stderr);
 fputs(message,stderr);
 fputc('\n',stderr);
}

void show_progress(const unsigned long int start,const unsigned long int stop)
{
 putchar('\r');
 printf("Amount of the extracted files: %lu from %lu",start,stop);
 fflush(stdout);
}

void check_name(const char *name,const char *message,const int code)
{
 size_t length=0;
 if (name!=NULL)
 {
  length=strlen(name);
 }
 if (length==0)
 {
  show_error(message);
  exit(code);
 }

}

FILE *open_input_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The input file name is empty",EMPTY_SOURCE_NAME_ERROR);
 target=fopen(name,"rb");
 if (target==NULL)
 {
  show_error("Can't open the input file");
  exit(OPEN_FILE_ERROR);
 }
 return target;
}

FILE *create_output_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The output file name is empty",EMPTY_TARGET_NAME_ERROR);
 target=fopen(name,"wb");
 if (target==NULL)
 {
  show_error("Can't create the output file");
  exit(CREATE_FILE_ERROR);
 }
 return target;
}

void close_output_file(FILE *output)
{
 if (fclose(output)!=0)
 {
  show_error("Can't close the output file correctly");
  exit(CLOSE_FILE_ERROR);
 }

}

void read_data(void *data,const size_t length,FILE *input)
{
 if (fread(data,sizeof(char),length,input)<length)
 {
  show_error("Can't read data!");
  exit(READ_DATA_ERROR);
 }

}

void write_data(const void *data,const size_t length,FILE *output)
{
 if (fwrite(data,sizeof(char),length,output)<length)
 {
  show_error("Can't write data!");
  exit(WRITE_DATA_ERROR);
 }

}

unsigned long int get_position(FILE *target)
{
 long long int position=0;
 position=file_tell(target);
 if (position==-1)
 {
  show_error("Can't get the current position");
  exit(GET_FILE_POSITION_ERROR);
 }
 return position;
}

void go_offset(FILE *target,const unsigned long int offset)
{
 if (file_seek(target,offset,SEEK_SET)!=0)
 {
  show_error("Can't jump to the target offset");
  exit(SET_FILE_POSITION_ERROR);
 }

}

char *get_memory(const size_t length)
{
 char *memory=NULL;
 memory=(char*)calloc(length,sizeof(char));
 if (memory==NULL)
 {
  show_error("Can't allocate memory");
  exit(MEMORY_ALLOCATION_ERROR);
 }
 return memory;
}

void check_signature(const char *signature)
{
 if (strncmp(signature,"ElecbyteSnd",12)!=0)
 {
  show_error("The invalid format");
  exit(INVALID_FORMAT_ERROR);
 }

}

unsigned long int get_file_size(FILE *target)
{
 long long int length=-1;
 if (file_seek(target,0,SEEK_END)!=0)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 length=file_tell(target);
 if (length==-1)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 if (file_seek(target,0,SEEK_SET)!=0)
 {
  show_error("Can't rewind the file!");
  exit(REWIND_FILE_ERROR);
 }
 if (length>INT_MAX)
 {
  show_error("The file is too big");
  exit(BIG_FILE_ERROR);
 }
 return length;
}

void data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 size_t current=0;
 size_t elapsed=0;
 size_t block=4096;
 buffer=get_memory(block);
 for (current=0;current<length;current+=block)
 {
  elapsed=length-current;
  if (elapsed<block)
  {
   block=elapsed;
  }
  read_data(buffer,block,input);
  write_data(buffer,block,output);
 }
 free(buffer);
}

void fast_data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 buffer=(char*)malloc(length);
 if (buffer==NULL)
 {
  data_dump(input,output,length);
 }
 else
 {
  read_data(buffer,length,input);
  write_data(buffer,length,output);
  free(buffer);
 }

}

void write_output_file(FILE *input,const char *name,const size_t length)
{
 FILE *output=NULL;
 output=create_output_file(name);
 fast_data_dump(input,output,length);
 close_output_file(output);
}

size_t get_name_without_extension_length(const char *source)
{
 size_t index=0;
 size_t position=0;
 size_t length=0;
 if (source!=NULL)
 {
  length=strlen(source);
 }
 for (index=length;index>0;--index)
 {
  position=index-1;
  if ((source[position]==DIRECTORY_SEPARATOR)||(source[position]==UNIX_DIRECTORY_SEPARATOR))
  {
   break;
  }
  if (source[position]=='.')
  {
   if (position>0)
   {
    if ((source[position-1]!=DIRECTORY_SEPARATOR) && (source[position-1]!='.'))
    {
     if (source[position-1]!=UNIX_DIRECTORY_SEPARATOR)
     {
      length=position;
      break;
     }

    }

   }

  }

 }
 return length;
}

char *get_name_without_extension(const char *name)
{
 char *result=NULL;
 size_t length=0;
 length=get_name_without_extension_length(name);
 if (length>0)
 {
  result=get_memory(length+1);
  strncpy(result,name,length);
 }
 return result;
}

char *get_name(const unsigned long int index,const char *name_without_extension,const char *extension)
{
 char *name=NULL;
 size_t length=0;
 if (name_without_extension!=NULL)
 {
  if (extension!=NULL)
  {
   length=strlen(name_without_extension)+strlen(extension)+12;
   name=get_memory(length+1);
   sprintf(name,"%s%lu%s",name_without_extension,index,extension);
  }

 }
 return name;
}

head read_head(FILE *target)
{
 head snd_head;
 read_data(&snd_head,sizeof(head),target);
 check_signature(snd_head.signature);
 return snd_head;
}

subhead read_subhead(FILE *target)
{
 subhead snd_subhead;
 read_data(&snd_subhead,sizeof(subhead),target);
 return snd_subhead;
}

void extract(FILE *input,const char *name)
{
 unsigned long int length=0;
 subhead snd_subhead;
 snd_subhead=read_subhead(input);
 length=snd_subhead.next_offset-get_position(input);
 write_output_file(input,name,(size_t)length);
 go_offset(input,snd_subhead.next_offset);
}

void extract_last(FILE *input,const char *name,const unsigned long int snd_size)
{
 unsigned long int length=0;
 unsigned long int position=0;
 position=get_position(input)+(unsigned long int)sizeof(subhead);
 go_offset(input,position);
 length=snd_size-get_position(input);
 write_output_file(input,name,(size_t)length);
}

void work(const char *file)
{
 unsigned long int index=0;
 unsigned long int snd_size=0;
 FILE *input=NULL;
 char *wave_name=NULL;
 char *name_without_extension=NULL;
 head snd_head;
 name_without_extension=get_name_without_extension(file);
 input=open_input_file(file);
 snd_size=get_file_size(input);
 snd_head=read_head(input);
 go_offset(input,snd_head.first_offset);
 for (index=0;index<snd_head.amount-1;++index)
 {
  show_progress(index+1,snd_head.amount);
  wave_name=get_name(index+1,name_without_extension,".wav");
  extract(input,wave_name);
  free(wave_name);
 }
 show_progress(index+1,snd_head.amount);
 wave_name=get_name(index+1,name_without_extension,".wav");
 extract_last(input,wave_name,snd_size);
 free(wave_name);
 free(name_without_extension);
 fclose(input);
}