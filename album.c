    #include<stdio.h>
    #include<stdlib.h>
    #include<string.h>
    #include "song.h"
    #include "album.h"

    unsigned int a_uid_count=1;


    unsigned int get_next_album_uid(){

        return a_uid_count++;
    }

    Album *create_album(char *name){
        Album *album_head = malloc(sizeof(Album));
        if(album_head==NULL)return NULL;
        
        album_head->UID=get_next_album_uid();
        strcpy(album_head->name,name);
        album_head->songs=NULL;
        album_head->next=NULL;
        return album_head;
    }


    Album *add_album(Album **head, char *name){
        // if(check_if_album_exist(*head,name)){
        //     printf("Album with name %s already exists\n",name);
        //     return NULL;
        // }
        Album *new=create_album(name);
        if(new==NULL)return NULL;
        new->next =NULL;
        if(*head==NULL){
            *head=new;
            
        }else{
            Album *temp=*head;
            while (temp->next!=NULL)
            {
                temp=temp->next;
            }
            temp->next=new;
        }
        
        return new;
    }



    Album *check_if_album_exist(Album *head,char *name){
        while (head!=NULL)
        {
            if(strcmp(head->name,name)==0)return head;
            head=head->next;
        }
        return NULL;
    }

    Album* find_album_by_uid(Album *head, unsigned int uid){
    Album* temp= head;
    while(temp!=NULL){
        if(temp->UID==uid){
            return temp;
        }
        temp=temp->next;
    }
    return NULL;
    }




    int add_song_in_album(Album *album, unsigned int song_uid){
        if(album==NULL)return 0;
        AlbumSongs *temp1=album->songs;
        while(temp1!=NULL){
            if(temp1->song_uid==song_uid){
                printf("Song already exists in album %s.\n",album->name);
                
                return 0;
            }
            temp1=temp1->next;
        }
        AlbumSongs *new=malloc(sizeof(AlbumSongs));
        if(new==NULL)return 0;
        new->song_uid=song_uid;
       new->next=NULL;
        if(album->songs==NULL){
            album->songs=new;
        }else{
            AlbumSongs *temp2=album->songs;
            while (temp2->next!=NULL)
            {
                temp2=temp2->next;
            }
            temp2->next=new;
        }
        return 1;
    }

    void list_albums(Album *head){
        if(head==NULL){
            printf("No albums available.\n");
            return;
        }
        printf("Listing all albums:\n");
        int count =1;
        Album *temp=head;
        while(temp!=NULL){
        
            printf("%d. %s.\n",count++,temp->name);
            temp=temp->next;
        }
    }

    void list_albumsongs(Album *album , Song* s_lib){
        if(album==NULL){
            printf("Album not found.\n");
            return;
        }
        printf("Songs in album %s: \n",album->name);
        AlbumSongs *temp=album->songs;
        int count=1;
        while(temp!=NULL){
            Song *song=find_song_by_uid(s_lib, temp->song_uid);
            if(song!=NULL){
                printf("%d. %s by %s.\n",song->UID,song->name,song->artist);
            }
            temp=temp->next;
        }
    }

    void remove_albumsong(Album *album, unsigned int song_uid){
        int flag=0;
        if(album==NULL)return;
        AlbumSongs *temp1=album->songs;
        AlbumSongs *temp2=NULL;
        while (temp1!=NULL)
        {   
            if(temp1->song_uid==song_uid){
                if(temp2!=NULL){
                    temp2->next=temp1->next;

                }
                else{
                    album->songs=temp1->next;
                }
            free (temp1);
                flag=1;
                break;
           
            }
            temp2=temp1;
            temp1=temp1->next;
        }
        if(flag){
            printf("Song has been removed successfully from album %s.\n",album->name);
        }else{
            printf("Song not found in album %s.\n",album->name);
        }

    }

    void save_albums(Album *head, char *filename){
        FILE *album=fopen(filename,"w");
        if(album==NULL){
            printf("No file exists to save Album.\n");
            return;
        }
        Album *temp_album=head;
        while(temp_album!=NULL){
            fprintf(album,"ALBUM:%u|%s\n",temp_album->UID,temp_album->name);
            AlbumSongs *temp_song=temp_album->songs;
            fprintf(album,"Songs:\n");
            while(temp_song!=NULL){
                fprintf(album,">%u\n",temp_song->song_uid);
                temp_song=temp_song->next;
            }
            fprintf(album,"\n");
            temp_album=temp_album->next;
        }

        fclose(album);
    }


    Album * load_albums(char *filename, Song *song_lib){
        FILE *album=fopen(filename,"r");
        if(album==NULL){
            printf("There doesn't exist file named %s.\n",filename);
            return NULL;
        }

        Album *head=NULL;
        Album *temp=NULL;
        char line[257];
        unsigned int max_uid=0;
        while(fgets(line,sizeof(line),album)){
            line[strcspn(line,"\n")]=0;
            if(strncmp(line,"ALBUM:",6)==0){
                char *album_st=line+6;
                char *s=strchr(album_st,'|');
                if(s!=NULL){
                *s='\0';
                 unsigned int uid=atoi(album_st);
                 if(uid>max_uid)
                 {
                    max_uid=uid;
                }

                char album_name[101];
               
                strncpy(album_name,s+1,sizeof(album_name)-1);
                album_name[sizeof(album_name)-1]='\0';
               
                temp=add_album(&head,album_name);
                if(temp!=NULL){
                    temp->UID=uid;
                }
            }
            }
            else if(strncmp(line,"Songs:",6)==0){
                continue;
            }
            else if(line[0]=='>'){
            
                unsigned int song_uid=atoi(line+1);
                if(temp!=NULL){
                    add_song_in_album (temp,song_uid);
                }
            }

        }
        fclose(album);
        if(max_uid>=a_uid_count){
            a_uid_count=max_uid+1;
        }
        return head;
    }


    void delete_albums(Album *head){
    while(head!=NULL){
            AlbumSongs *curr_song=head->songs;
        
        while(curr_song!=NULL){
            AlbumSongs *temp_song=curr_song;
            curr_song=curr_song->next;
            free(temp_song);
        }
        Album *temp_album=head;
        head=head->next;
        free(temp_album);
    }
    }
    Album *load_album_lib(char *filename, Song *song_lib){
        return load_albums(filename,song_lib);
    }
    void save_album_lib(Album *head, char *filename){
        save_albums(head,filename);
    }