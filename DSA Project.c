#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// STRUCTURE DEFINITION
// ============================================================================

// Structure to represent a single song node in the linked list
struct Song {
    char title[100];        // Song title (up to 100 characters)
    char artist[50];        // Artist name (up to 50 characters)
    int duration;           // Duration in seconds
    struct Song* next;      // Pointer to next song node
};

// ============================================================================
// FUNCTION DECLARATIONS (Forward declarations)
// ============================================================================

struct Song* createSong(char title[], char artist[], int duration);
void insertAtEnd(struct Song** head, char title[], char artist[], int duration);
void insertAtBeginning(struct Song** head, char title[], char artist[], int duration);
void insertAtPosition(struct Song** head, char title[], char artist[], int duration, int position);
void deleteSong(struct Song** head, char title[]);
void displayPlaylist(struct Song* head);
int countSongs(struct Song* head);
void searchSong(struct Song* head, char title[]);
void freePlaylist(struct Song** head);

// ============================================================================
// MAIN FUNCTION - Entry point of the program
// ============================================================================

int main() {
    struct Song* playlist = NULL;   // Initialize empty playlist
    int choice, duration, position;
    char title[100], artist[50];

    // Display welcome message
    printf("\n");
    printf("================================================================================\n");
    printf("                    MUSIC PLAYLIST APPLICATION\n");
    printf("                  Using Singly Linked List in C\n");
    printf("================================================================================\n");

    // Main menu loop - continues until user exits
    while(1) {
        printf("\n");
        printf("--- MAIN MENU ---\n");
        printf("1. Add song at the END of playlist\n");
        printf("2. Add song at the BEGINNING of playlist\n");
        printf("3. Add song at SPECIFIC POSITION\n");
        printf("4. Delete a song\n");
        printf("5. Display entire playlist\n");
        printf("6. Search for a song\n");
        printf("7. Count total songs\n");
        printf("8. Exit program\n");
        printf("\nEnter your choice (1-8): ");
        scanf("%d", &choice);
        getchar();  // Consume the newline character left by scanf

        // Switch case to handle menu options
        switch(choice) {
            // ================================================================
            // CASE 1: Add song at the end
            // ================================================================
            case 1:
                printf("\n--- ADD SONG AT END ---\n");
                printf("Enter song title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline character

                printf("Enter artist name: ");
                fgets(artist, sizeof(artist), stdin);
                artist[strcspn(artist, "\n")] = 0;

                printf("Enter duration (in seconds): ");
                scanf("%d", &duration);

                insertAtEnd(&playlist, title, artist, duration);
                printf("\n✓ Song added at the end successfully!\n");
                break;

            // ================================================================
            // CASE 2: Add song at the beginning
            // ================================================================
            case 2:
                printf("\n--- ADD SONG AT BEGINNING ---\n");
                printf("Enter song title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;

                printf("Enter artist name: ");
                fgets(artist, sizeof(artist), stdin);
                artist[strcspn(artist, "\n")] = 0;

                printf("Enter duration (in seconds): ");
                scanf("%d", &duration);

                insertAtBeginning(&playlist, title, artist, duration);
                printf("\n✓ Song added at the beginning successfully!\n");
                break;

            // ================================================================
            // CASE 3: Add song at specific position
            // ================================================================
            case 3:
                printf("\n--- ADD SONG AT SPECIFIC POSITION ---\n");
                printf("Enter song title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;

                printf("Enter artist name: ");
                fgets(artist, sizeof(artist), stdin);
                artist[strcspn(artist, "\n")] = 0;

                printf("Enter duration (in seconds): ");
                scanf("%d", &duration);

                printf("Enter position (starting from 1): ");
                scanf("%d", &position);

                insertAtPosition(&playlist, title, artist, duration, position);
                break;

            // ================================================================
            // CASE 4: Delete a song
            // ================================================================
            case 4:
                printf("\n--- DELETE SONG ---\n");
                printf("Enter song title to delete: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;

                deleteSong(&playlist, title);
                break;

            // ================================================================
            // CASE 5: Display entire playlist
            // ================================================================
            case 5:
                displayPlaylist(playlist);
                break;

            // ================================================================
            // CASE 6: Search for a song
            // ================================================================
            case 6:
                printf("\n--- SEARCH SONG ---\n");
                printf("Enter song title to search: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;

                searchSong(playlist, title);
                break;

            // ================================================================
            // CASE 7: Count total songs
            // ================================================================
            case 7:
                {
                    int total = countSongs(playlist);
                    printf("\n--- TOTAL SONGS ---\n");
                    printf("Total songs in your playlist: %d\n", total);
                }
                break;

            // ================================================================
            // CASE 8: Exit program
            // ================================================================
            case 8:
                printf("\n");
                freePlaylist(&playlist);  // Free all allocated memory
                printf("================================================================================\n");
                printf("   Thank you for using Music Playlist Application!\n");
                printf("   Goodbye! 🎵\n");
                printf("================================================================================\n");
                return 0;  // Exit program

            // ================================================================
            // DEFAULT: Invalid choice
            // ================================================================
            default:
                printf("\n⚠ Invalid choice! Please enter a number between 1 and 8.\n");
        }
    }

    return 0;
}

// ============================================================================
// FUNCTION DEFINITIONS
// ============================================================================

/*
Function: createSong
Purpose: Create a new song node with the given data
Parameters:
    - title: song title
    - artist: artist name
    - duration: song duration in seconds
Returns: Pointer to the newly created song node
*/
struct Song* createSong(char title[], char artist[], int duration) {
    // Step 1: Allocate memory for new song node
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));

    // Step 2: Check if memory allocation was successful
    if(newSong == NULL) {
        printf("\n✗ Memory allocation failed! Could not create new song.\n");
        return NULL;
    }

    // Step 3: Copy song data into the new node
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    newSong->duration = duration;
    newSong->next = NULL;  // New node doesn't point to anything yet

    return newSong;  // Return pointer to newly created node
}

/*
Function: insertAtEnd
Purpose: Insert a new song at the end of the playlist
Parameters:
    - head: double pointer to the head of the list (to modify if needed)
    - title: song title
    - artist: artist name
    - duration: song duration
*/
void insertAtEnd(struct Song** head, char title[], char artist[], int duration) {
    // Step 1: Create a new song node
    struct Song* newSong = createSong(title, artist, duration);

    // Step 2: Check if creation was successful
    if(newSong == NULL) {
        return;
    }

    // Step 3: If playlist is empty, make new song the head
    if(*head == NULL) {
        *head = newSong;
        return;
    }

    // Step 4: Traverse to find the last node
    // The last node has next pointer pointing to NULL
    struct Song* temp = *head;
    while(temp->next != NULL) {
        temp = temp->next;
    }

    // Step 5: Link the last node to the new song
    temp->next = newSong;
}

/*
Function: insertAtBeginning
Purpose: Insert a new song at the beginning of the playlist
Parameters:
    - head: double pointer to the head of the list
    - title: song title
    - artist: artist name
    - duration: song duration
*/
void insertAtBeginning(struct Song** head, char title[], char artist[], int duration) {
    // Step 1: Create a new song node
    struct Song* newSong = createSong(title, artist, duration);

    // Step 2: Check if creation was successful
    if(newSong == NULL) {
        return;
    }

    // Step 3: Make new song point to current head
    newSong->next = *head;

    // Step 4: Update head to point to new song
    *head = newSong;
}

/*
Function: insertAtPosition
Purpose: Insert a new song at a specific position in the playlist
Parameters:
    - head: double pointer to the head of the list
    - title: song title
    - artist: artist name
    - duration: song duration
    - position: position where song should be inserted (1-based indexing)
*/
void insertAtPosition(struct Song** head, char title[], char artist[], int duration, int position) {
    // Step 1: Validate position
    if(position < 1) {
        printf("\n⚠ Invalid position! Position should be >= 1\n");
        return;
    }

    // Step 2: If position is 1, use insertAtBeginning function
    if(position == 1) {
        insertAtBeginning(head, title, artist, duration);
        printf("\n✓ Song added at position 1!\n");
        return;
    }

    // Step 3: Create a new song node
    struct Song* newSong = createSong(title, artist, duration);
    if(newSong == NULL) {
        return;
    }

    // Step 4: Traverse to the node at position-1
    // We need to find the node before where we want to insert
    struct Song* temp = *head;
    for(int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    // Step 5: Check if position is valid
    if(temp == NULL) {
        printf("\n⚠ Position out of range! Playlist has fewer songs.\n");
        free(newSong);  // Free memory of unused node
        return;
    }

    // Step 6: Insert the new song at the desired position
    newSong->next = temp->next;  // New song points to what temp was pointing to
    temp->next = newSong;         // temp now points to new song
    printf("\n✓ Song added at position %d!\n", position);
}

/*
Function: deleteSong
Purpose: Delete a song from the playlist by title
Parameters:
    - head: double pointer to the head of the list
    - title: title of song to be deleted
*/
void deleteSong(struct Song** head, char title[]) {
    // Step 1: Check if playlist is empty
    if(*head == NULL) {
        printf("\n✗ Playlist is empty! Nothing to delete.\n");
        return;
    }

    struct Song* temp = *head;
    struct Song* prev = NULL;

    // Step 2: Check if the first node itself contains the song to be deleted
    if(strcmp(temp->title, title) == 0) {
        *head = temp->next;       // Update head to next node
        free(temp);               // Free the memory
        printf("\n✓ Song '%s' deleted successfully!\n", title);
        return;
    }

    // Step 3: Search for the song in the rest of the list
    // Keep track of previous node while traversing
    while(temp != NULL && strcmp(temp->title, title) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // Step 4: If song was not found
    if(temp == NULL) {
        printf("\n✗ Song '%s' not found in playlist!\n", title);
        return;
    }

    // Step 5: Unlink the node and free memory
    prev->next = temp->next;  // Link previous node to next node, skipping current
    free(temp);               // Free the memory of deleted node
    printf("\n✓ Song '%s' deleted successfully!\n", title);
}

/*
Function: displayPlaylist
Purpose: Display all songs in the playlist with their details
Parameters:
    - head: pointer to the head of the list
*/
void displayPlaylist(struct Song* head) {
    // Step 1: Check if playlist is empty
    if(head == NULL) {
        printf("\n");
        printf("================================================================================\n");
        printf("   ✗ Playlist is empty!\n");
        printf("   Add some songs to see them here.\n");
        printf("================================================================================\n");
        return;
    }

    // Step 2: Display playlist header
    printf("\n");
    printf("================================================================================\n");
    printf("                         YOUR PLAYLIST\n");
    printf("================================================================================\n");

    // Step 3: Traverse the list and display each song
    struct Song* temp = head;
    int position = 1;

    while(temp != NULL) {
        // Display song information
        printf("\n[%d] Song\n", position);
        printf("    Title    : %s\n", temp->title);
        printf("    Artist   : %s\n", temp->artist);
        printf("    Duration : %d seconds (%d:%02d)\n", 
               temp->duration, 
               temp->duration / 60,      // Minutes
               temp->duration % 60);     // Remaining seconds
        printf("    ---------\n");

        // Move to next song
        temp = temp->next;
        position++;
    }

    // Step 4: Display playlist footer
    printf("================================================================================\n");
}

/*
Function: countSongs
Purpose: Count and return the total number of songs in the playlist
Parameters:
    - head: pointer to the head of the list
Returns: Total number of songs
*/
int countSongs(struct Song* head) {
    int count = 0;
    struct Song* temp = head;

    // Traverse the entire list and count each node
    while(temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

/*
Function: searchSong
Purpose: Search for a song by title and display its details
Parameters:
    - head: pointer to the head of the list
    - title: title to search for
*/
void searchSong(struct Song* head, char title[]) {
    // Step 1: Check if playlist is empty
    if(head == NULL) {
        printf("\n✗ Playlist is empty!\n");
        return;
    }

    struct Song* temp = head;
    int position = 1;
    int found = 0;

    // Step 2: Traverse and search for the song
    while(temp != NULL) {
        // Compare current song title with search title
        if(strcmp(temp->title, title) == 0) {
            // Song found! Display details
            printf("\n");
            printf("================================================================================\n");
            printf("                         ✓ SONG FOUND!\n");
            printf("================================================================================\n");
            printf("Position     : %d\n", position);
            printf("Title        : %s\n", temp->title);
            printf("Artist       : %s\n", temp->artist);
            printf("Duration     : %d seconds (%d:%02d)\n", 
                   temp->duration,
                   temp->duration / 60,
                   temp->duration % 60);
            printf("================================================================================\n");
            found = 1;
            break;
        }
        temp = temp->next;
        position++;
    }

    // Step 3: If song was not found
    if(!found) {
        printf("\n✗ Song '%s' not found in playlist!\n", title);
    }
}

/*
Function: freePlaylist
Purpose: Free all allocated memory and delete the entire playlist
Parameters:
    - head: double pointer to the head of the list
Note: This is called when exiting the program
*/
void freePlaylist(struct Song** head) {
    struct Song* current = *head;
    struct Song* next;

    // Traverse and free each node
    while(current != NULL) {
        next = current->next;      // Save pointer to next node
        free(current);             // Free current node
        current = next;            // Move to next node
    }

    *head = NULL;  // Set head to NULL (empty list)
}