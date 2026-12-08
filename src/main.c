#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    printf("Hello, World!\n");

    // Check if the user provided enough arguments
    if (argc < 2)
    {
        printf("Usage: %s <tool> <other....>\n", argv[0]);
        return 1;
    }

    // argv[0] = program name
    // argv[1] = sub command

    if (strcmp(argv[1], "wallpaper") == 0)
    {
        printf("User chose wallpaper command\n");
        printf("Still in development\n");
    }
    else if (strcmp(argv[1], "help") == 0)
    {
        printf("User chose help command\n");
        printf("Still in development\n");
    }
    else if (strcmp(argv[1], "systeminfo") == 0) // need to implement alieases
    {
        printf("User chose systeminfo command\n");
        printf("Still in development\n");
    }
    else
    {
        fprintf(stderr, "Unknown command: %s\n", argv[1]);
        return 1;
    }

    return 0;
}

// root command: oats
// sub commands:
// wallpaper random
// help
// system info

/*
    git commit -m "Initial commit" --amend
    │      │       │          │                │
    │      │       │          │                └── Long Flag (boolean switch)
    │      │       │          └── Option Value / Argument
    │      │       └── Short Option (single dash + 1 letter)
    │      └── Subcommand (the specific action)
    └── Root Command (the name of your tool)
*/