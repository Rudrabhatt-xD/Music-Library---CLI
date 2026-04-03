#ifndef SONG_H
#define SONG_H
 
typedef struct Song{
    unsigned int UID;
    char name[201];
    char artist[100];
  struct Song *next;
}Song;
Song *create_song(char *name , char *artist );
Song *load_songs(char *filename);
void save_songs(Song *head, char filename);
void list_songs(Song *head);
Song* check_if_song_exist(Song *head,char *name); 
Song *find_song_by_uid(Song *head, unsigned int uid);
void delete_songs(Song *head);
Song *load_song_lib(char *filename);
unsigned int get_next_song_uid();

#endif