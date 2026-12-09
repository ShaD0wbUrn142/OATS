#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <windows.h>

#include "wallpaper.h"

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

    // Get absolute path
    wchar_t fullPath[MAX_PATH];

    // don't need to convert any path if path isn't needed
    if (strcmp(argv[1], "default") == 1)
    {
        // Convert UTF-8 path to UTF-16
        wchar_t widePath[MAX_PATH];

        int converted = MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            argv[2],
            -1,
            widePath,
            MAX_PATH);

        if (converted == 0)
        {
            fprintf(stderr, "Failed to convert path. Error: %lu\n", GetLastError());
            return 1;
        }

        DWORD len = GetFullPathNameW(widePath, MAX_PATH, fullPath, NULL);
        if (len == 0 || len >= MAX_PATH)
        {
            fwprintf(stderr, L"Invalid path. Error code: %lu\n", GetLastError());
            return 1;
        }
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
    else if (strcmp(argv[1], "set") == 0)
    {
        BOOL success = SystemParametersInfoW(
            SPI_SETDESKWALLPAPER,
            0,
            (PVOID)fullPath,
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
    // default to windows wallpaper
    else if (strcmp(argv[1], "default") == 0)
    {
        wchar_t default_wallpaper[] = L"C:\\Windows\\Web\\Wallpaper\\Windows\\img0.jpg";

        BOOL success = SystemParametersInfoW(
            SPI_SETDESKWALLPAPER,
            0,
            default_wallpaper, // default
            SPIF_UPDATEINIFILE | SPIF_SENDWININICHANGE);

        if (success)
        {
            printf("Wallpaper has been set to default.\n");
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
// oats wallpaper set "path/to/image"
// oats wallpaper is -> outputs current wallpaper file path
// oats wallpaper random "path/to/folder" --exclude "wallpaper.jpg"

// return wallpaper_tool(argc - 1, argv + 1);
// argv[0] = sub command?
// argv[1] = flags and such?