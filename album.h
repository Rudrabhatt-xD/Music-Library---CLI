#ifndef ALBUM_H
#define ALBUM_H
#include"song.h"

typedef struct AlbumSongs{
    unsigned int song_uid;
    struct AlbumSongs *next;
}AlbumSongs;

typedef struct  Album
{
    unsigned int UID;
    char name[101];
    AlbumSongs *songs;
    struct Album *next;
}Album;

unsigned int get_next_album_uid();
Album *create_album(char *name);
Album *load_albums(char *filename, Song *song_library);
Album *add_album(Album **head, char *name);
Album *check_if_album_exist(Album *head, char *name);
void save_albums(Album *head, char *filename);
int add_song_in_album(Album *album, unsigned song_uid);
void remove_albumsong(Album *album, unsigned song_uid);
void list_albums(Album *head);
void list_albumsongs(Album *album,Song* s_lib);
Album* find_album_by_uid(Album *head, unsigned int uid);
void delete_albums(Album *head);
Album *load_album_lib(char *filename,Song *song_lib);
void save_album_lib(Album *head, char *filename);

#endif
