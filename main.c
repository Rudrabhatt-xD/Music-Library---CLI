#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "song.h"
#include "album.h"
#include "playlist.h"
#include "log.h"

void banner() {
    printf("===================================================\n");
    printf("             !_C-Unplugged Music App_!              \n");
    printf("        Ultimate C Programming Assignment!!!       \n");
    printf("===================================================\n");
}
void display_menu() {
    printf("\n---------------------------------------------\n");
    printf("|                Main Menu                    |\n");
    printf("-----------------------------------------------\n");
    printf("|  1. List all songs                          |\n");
    printf("|  2. List all albums                         |\n");
    printf("|  3. View songs in an album                  |\n");
    printf("|  4. Create a new album                      |\n");
    printf("|  5. Add song to album                       |\n");
    printf("|  6. Delete song from album                  |\n");
    printf("|  7. Add song to playlist                    |\n");
    printf("|  8. Add whole album to playlist             |\n");
    printf("|  9. Play next song                          |\n");
    printf("| 10. Play previous song                      |\n");
    printf("| 11. Play current song                       |\n");
    printf("| 12. Remove current song from playlist       |\n");
    printf("| 13. Show log                                |\n");
    printf("| 14. Clear log                               |\n");
    printf("| 15. Exit                                    |\n");
    printf("-----------------------------------------------\n");
    printf("Enter your choice (0-15): ");
    printf("> ");
    // printf("\n");
}

int main() {
    banner();

    Song *song_library = load_songs("song.txt");
    if (song_library==NULL) {
        printf("File is empty. Please give song conatianing file.\n");
        return 1;
    }else{

        printf("Songs loaded successfully.\n");
        printf("Albums loaded successfully.\n");
    }

    Album *album_head = load_albums("album_storage.txt", song_library);
    
    Playlist playlist;

    create_playlist(&playlist);

    display_menu();

int c;
int flag=0;
    while (1) {
      int a =scanf("%d", &c);
      if(a!=1){
        printf("Invalid input. Please enter a number.\n");
        while (getchar() != '\n');
        display_menu();
        continue;
    }
    
    if(c<0 || c>15){
        printf("Invalid choice. Please enter a number between 0 and 15.\n");
        continue;
    }
    else if(c==1){
        log_command("List all songs");
        printf("Listing all songs:\n");
        list_songs(song_library);

    }
    else if(c==2){
        log_command("List all albums");
        list_albums(album_head);
    }
    else if(c==3){
        log_command("View songs in an album");
        unsigned int album_uid;
        list_albums(album_head);
        if(album_head==NULL){
            continue;
        }
        printf("Enter album ID: ");
        int b=scanf("%u", &album_uid);
        if(b!=1){
            printf("Invalid input. Please enter a valid album ID.\n");
            while (getchar() != '\n');
            display_menu();
            continue;
        }else{
        Album *album = find_album_by_uid(album_head, album_uid);
        if (album == NULL) {
            printf("Album not found.\n");
        } else {
        
            list_albumsongs(album, song_library);
        }
    }
}
    else if(c==4){
        log_command("Add a new album");
        char name[101];
        printf("(Use '_' instead of spaces) Enter album name: "); 
        scanf("%s", name);  
    
        if (add_album(&album_head, name)!= NULL) {
           
            save_albums(album_head, "album_storage.txt");
            printf("New album added successfully.\n");
        } else {
            printf("Failed to create a new album.\n");
        }
    }
    else if(c==5){
        log_command("Add song to album");
        unsigned int album_uid, song_uid;
        list_albums(album_head);
        printf("Enter album ID: ");
        scanf("%u", &album_uid);
        printf("Listing all Songs:\n");
        list_songs(song_library);
        printf("Enter song ID: ");
        scanf("%u", &song_uid);
        Album *album = find_album_by_uid(album_head, album_uid);
        if (album == NULL) {
            printf("Album not found.\n");
        } else if (add_song_in_album(album, song_uid)) {
            printf("Successfully adde song to the album %s.\n",album->name);
            save_albums(album_head, "album_storage.txt");
        } else {
            printf("Song already exists in the album.\n");
        }
    }
    else if(c==6){
        log_command("Delete song from album");
        unsigned int album_uid, song_uid;
        list_albums(album_head);

        printf("Enter album ID: ");
        scanf("%u", &album_uid);
       list_albumsongs(find_album_by_uid(album_head, album_uid), song_library);
        printf("Enter song ID: ");
        scanf("%u", &song_uid);
        Album *album = find_album_by_uid(album_head, album_uid);
        if (album == NULL) {
            printf("Album not found.\n");
        } else {
            remove_albumsong(album, song_uid);
            save_albums(album_head, "album_storage.txt");
        }
    }
    else if(c==7){
        log_command("Add song to playlist");
        unsigned int song_uid;
        list_songs(song_library);
        printf("Enter song ID: ");
        scanf("%u", &song_uid);
        add_song_to_playlist(&playlist, song_uid, song_library);
    }
    else if(c==8){
        log_command("Add whole album to playlist");
        unsigned int album_uid;
        list_albums(album_head);
        printf("Enter album ID: ");
        scanf("%u", &album_uid);
        Album *album = find_album_by_uid(album_head, album_uid);
        if (album == NULL) {
            printf("Album not found.\n");
        } else {

            add_album_to_playlist(&playlist, album, song_library);
        }
    }
    else if(c==9){
        log_command("Play next song");
        play_next_song(&playlist, song_library);
    }
    else if(c==10){
        log_command("Play previous song");
        play_previous_song(&playlist, song_library);
    }
    else if(c==11){
        log_command("Play current song");
        play_curr_song(&playlist, song_library);
    }
    else if(c==12){
        log_command("Remove current song from playlist");
        delete_curr_song(&playlist, song_library);
    }
    else if(c==13){
        log_command("Show log");
        FILE *fp = fopen("log.txt", "r");
        if (fp == NULL) {
            printf("Log file not found or empty.\n");
        } else {
            printf("=== Command History ===\n");
            char line[512];
            while (fgets(line, sizeof(line), fp)) {
                printf("%s", line);
            }
            fclose(fp);
            printf("=== End of Log ===\n");
        }
    }
    else if(c==14){
        log_command("Clear log");
        FILE *fp = fopen("log.txt", "w");  
        if (fp == NULL) {
            printf("Error: Could not clear log file.\n");
        } else {
            fclose(fp);
            printf("Log file cleared.\n");
            log_command("Log cleared");  
        }
    }
    else if(c==15){
        log_command("Exit application");
        printf("Exiting C-Unplugged... Goodbye!\n");
        flag = 1;
        break;
    }
    else{
        printf("Invalid choice. Please enter a number between 0 and 15.\n");
    }
    display_menu();
}
if(flag==1){
 delete_songs(song_library);
 delete_albums(album_head);
 free_playlist(&playlist);   
}
    return 0;
}



