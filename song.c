#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "song.h"

unsigned int s_uid_count=1;



unsigned int get_next_song_uid(){

    return s_uid_count++;
}       

Song *create_song(char *name , char *artist )
{
    Song *song= malloc (sizeof(Song));
    if(song == NULL)return NULL;
    else{
        song->UID=get_next_song_uid();
        strcpy(song->name,name);
        strcpy(song->artist , artist);
        song->next=NULL;
        return song;
    }
}
Song *load_songs(char *filename)
{
    FILE *fp=fopen(filename,"r");
    if(fp==NULL){
        printf("There doesn't exist file named %s. Please add a text file containg songs to move further\n",filename);
        return NULL;
    }
    Song *head=NULL;
    Song *temp1= NULL;
    char line[257];
    while (fgets(line,sizeof(line),fp)){
        line [strcspn(line , "\n")]=0;


        char *fd=strchr(line,'-');
        if(fd==NULL) continue;

     

        unsigned long long name_len = fd -line;
        unsigned long long artist_len = strlen(fd+1);
        char song_name[201],artist[101];
        if(name_len>=sizeof(song_name) || artist_len>=sizeof(artist)){
            printf("Maximum char limit excceded\n");
            continue;
        }
        strncpy(song_name,line ,name_len);
        song_name[name_len]='\0';
        strncpy(artist,fd+1,artist_len);
        artist[artist_len]='\0';
    Song *song = create_song(song_name, artist);
    if(head==NULL)head=temp1=song;
    else{
        temp1->next=song;
        temp1=song;
    }
    }
fclose(fp);
return head;
}

void list_songs(Song *head){
    if(head==NULL){
      printf(" File is empty. Please load the file which contains songs.\n");
      return;
    }
    int count =1;
    Song *temp2 =head;
    while (temp2!=NULL){
        printf("%u. %s by %s\n",temp2->UID,temp2->name,temp2->artist);
        temp2=temp2->next;
    }
}
Song* check_if_song_exist(Song *head,char *name){
    Song *temp3=head;
    while (temp3!=NULL){
        if(strcmp(temp3->name,name)==0){
         return temp3;
        }
        temp3=temp3->next;
    }
    return NULL;
}

Song* find_song_by_uid(Song *head, unsigned int uid){
  Song* temp= head;
  while(temp!=NULL){
    if(temp->UID==uid){
        return temp;
    }
    temp=temp->next;
  }
  return NULL;
}

void delete_songs(Song *head){
    Song *temp4 =head;
    while (temp4!=NULL){
        Song *temp = temp4;
        temp4=temp4->next;
        free(temp);
    }
}
Song *load_song_lib(char *filename){
    return load_songs(filename);
}


