#include <stdio.h>
#include <stdlib.h>
#include "playlist.h"

void create_playlist(Playlist *playlist_head){
    playlist_head->head=NULL;
    playlist_head->curr=NULL;
}

int add_song_to_playlist(Playlist *playlist,unsigned int song_uid, Song* song_lib){
 
playlist_node *node=malloc(sizeof(playlist_node));
if(node==NULL)return 0;
node->song_uid=song_uid;
node->next=NULL;
int flag=0;

if(playlist->head==NULL){
    playlist->head=node;
    playlist->curr=node;
}else{
    playlist_node *temp=playlist->head;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=node;
}
Song *song=find_song_by_uid( song_lib, song_uid);
if(song==NULL){
    printf("Song doesn't exists please enter the valid song.\n");
}else{
printf("Successfully added %s to playlist.\n",song->name);
}
 return 1;
}


void add_album_to_playlist(Playlist *playlist, Album *album, Song* song_lib){
    if(album==NULL){
        printf("Album is empty. Can't play any song please first add songs to album then add in playlist.\n");
        return;
    }
    AlbumSongs *temp=album->songs;
    int count=0;
    while(temp!=NULL){
        if(add_song_to_playlist(playlist, temp->song_uid,song_lib)){
            count++;
        }
        temp=temp->next;
    }
    printf("Added %d songs from album %s to playlist.\n",count,album->name);
}




void delete_curr_song(Playlist *playlist, Song* song_lib){
    int flag=0;
    if(playlist->curr==NULL){
        printf("Song not found in playlist.\n");
        return;
    }
    playlist_node *curr=playlist->head;
    playlist_node *prev=NULL;
    
    while(curr!=NULL && curr!=playlist->curr){
        prev=curr;
        curr=curr->next;
    }
    if(curr==NULL)return;
    if(prev!=NULL){
        prev->next=curr->next;
    }else{
        playlist->head=curr->next;
    }
    if(curr->next!=NULL){
       flag=1;
     }
      playlist_node *newnode=NULL;
     if(flag){
         newnode=curr->next;
     }
     else{
        newnode=playlist->head;
     }
     Song *song=find_song_by_uid(song_lib, curr->song_uid);
     printf("Song %s removed from playlist.\n",song->name);
     free(curr);
     playlist->curr=newnode;
     if(playlist->curr==NULL){
        printf("Playlist is now empty.\n");
     }else{
        Song* temp=find_song_by_uid(song_lib, playlist->curr->song_uid);
        printf("Now playing %s.\n",temp->name);
     }
}


Song* play_curr_song(Playlist *playlist, Song* song_lib){

if(playlist->curr==NULL ){
    printf("No song is currently playing.\n");
    return NULL;
}
Song *song=find_song_by_uid(song_lib, playlist->curr->song_uid);
if(song==NULL){
    printf("Song with UID %u not found in library.\n",playlist->curr->song_uid);
    
}else{
    printf("Playing: %s by %s\n",song->name,song->artist);
}


return song;
}


Song* play_next_song(Playlist *playlist, Song* song_lib ){

if(playlist->curr==NULL){
    printf("Playliat is Empty.\n");
    return NULL;
}


if(playlist->curr->next==NULL){
playlist->curr=playlist->head;
}else{
    playlist->curr=playlist->curr->next;
}
return play_curr_song(playlist,song_lib);
}


Song* play_previous_song(Playlist *playlist , Song* song_lib){
    if(playlist->curr==NULL){
        printf("Playlist is empty.\n");
        return NULL;
    }
    playlist_node *temp=playlist->head;
    if(playlist->curr ==playlist->head){
       
        while (temp->next!=NULL)
         {
            temp=temp->next;
         }
         playlist->curr=temp;
    }
else{
 while ((temp->next!=playlist->curr))
 {
    temp=temp->next;
 }
 playlist->curr=temp;
}
return play_curr_song(playlist, song_lib);

}

void free_playlist(Playlist *playlist){
    playlist_node *temp1=playlist->head;
    while(temp1!=NULL){
        playlist_node *temp=temp1;
        temp1=temp1->next;
        free(temp);
    }
    playlist->head =NULL;
    playlist->curr =NULL;
}