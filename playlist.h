#ifndef PLAYLIST_H
#define PLAYLIST_H
#include "song.h"
#include "album.h"

typedef struct playlist_node{
    unsigned int song_uid;  
    struct playlist_node *next;
    
}playlist_node;

typedef struct Playlist
{
    playlist_node *head;
    playlist_node *curr;
}Playlist;

void create_playlist(Playlist *playlist_head);
int add_song_to_playlist(Playlist *playlist_head, unsigned int song_uid, Song* song_lib);
void delete_curr_song(Playlist *playlist_head , Song* song_lib);
void add_album_to_playlist(Playlist *playlist_head, Album *album,Song * song_lib);
Song* play_next_song(Playlist *playlist_head,Song* song_lib);
Song* play_previous_song(Playlist *playlist_head, Song* song_lib);
Song* play_curr_song(Playlist *playlist_head, Song* song_lib);
void free_playlist(Playlist *playlist_head);

#endif