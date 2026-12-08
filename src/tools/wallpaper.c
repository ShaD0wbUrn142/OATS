#include <stdio.h>
#include "wallpaper.h"
#include <getopt.h>
#include <windows.h>

int wallpaper_tool(int argc, char *argv[])
{
    printf("User chose wallpaper command\n");
    printf("Still in development\n");

    static struct option long_options[] = {
        {"exclude", required_argument, 0, 'e'},
        {0, 0, 0, 0}};

    int opt;

    // Skip the action and path arguments
    optind = 3;

    while ((opt = getopt_long(argc, argv, "e:", long_options, NULL)) != -1)
    {
        switch (opt)
        {
        case 'e':
            printf("Exclude: %s\n", optarg);
            break;

        default:
            return 1;
        }
    }

    printf("Action: %s\n", argv[1]);
    printf("Path: %s\n", argv[2]);

    const wchar_t *imagePath;

    // Converts "path/to/image.jpg" -> "C:\current\dir\path\to\image.jpg"
    DWORD len = GetFullPathNameW(argv[2], MAX_PATH, imagePath, NULL);
    if (len == 0 || len >= MAX_PATH)
    {
        fwprintf(stderr, L"Invalid path. Error code: %lu\n", GetLastError());
        return 1;
    }

    // Random file
    if (strcmp(argv[1], "random") == 0)
    {
        if (opt == 'e')
        {
            // exclude file
        }
    }
    // set to specific file
    else if (strcmp(argv[1], "is") == 0)
    {
        BOOL success = SystemParametersInfoW(
            SPI_SETDESKWALLPAPER,
            0,
            (PVOID)imagePath,
            SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

        if (success)
        {
            printf("Go check that new wallpaper!\n");
            return 0;
        }
        else
        {
            fprintf(stderr, "Failed to update wallpaper. Error code: %lu\n", GetLastError());
            return 1;
        }
    }
    else
    {
        fprintf(stderr, "Unknown command: %s\n", argv[1]);
        return 1;
    }

    return 0;
}

// exmaple commands
// oats wallpaper random "path/to/folder"
// oats wp random "path/to/folder"
// oats wallpaper is "path/to/image"
// oats wallpaper random "path/to/folder" --exclude "wallpaper.jpg"

// return wallpaper_tool(argc - 1, argv + 1);
// argv[0] = sub command?
// argv[1] = flags and such?