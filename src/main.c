#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    printf("Hello, World!\n");

    // Check if the user provided enough arguments
    if (argc < 1)
    {
        printf("Usage: %s <tool>\n", argv[0]);
        return 1;
    }

    // argv[0] = program name
    // argv[1] = sub command
    char *tool = argv[1];

    if (tool == "wallpaper")
    {
        printf("User chose wallpaper command\n");
    }
    else
    {
        printf("User chose some other command\n");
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