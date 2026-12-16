#include <string.h>
#include <stdio.h>

// Read single line of input from user
void getCommand(char *buffer, int maxLength) {
    printf("\n> ");
    if (fgets(buffer, maxLength, stdin) != NULL) {
        // Remove the trailing newline '\n' that fgets keeps
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// display all commands
void displayCommands() {
    printf("exit: Save and stop the application\n");
    printf("alloy list: Display all saved alloys\n");
    printf("facility list: Display all facilities\n");
    printf("print alloy [alloy name]: Display all properties of a specific alloy\n");
    printf("inventory [facility name]: Display all of the alloys in an alloy warehouse\n");
    printf("help: Display all available commands");
    return;
}