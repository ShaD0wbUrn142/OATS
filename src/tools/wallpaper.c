#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <getopt.h>
#include <windows.h>
#include <time.h>

#include "wallpaper.h"

#define PROGRAM_NAME "oats wallpaper"
void usage(void);

// Pass in folder path+excluded file
// Return randomly selected image
int getImgFile(const char *folder_path, const char *excluded_file, char *result, size_t result_size)
{
    // INIT memory allocation
    char **path_arr = NULL;
    size_t count = 0;

    if (!excluded_file)
    {
        excluded_file = "Nothing to exclude";
    }

    // Check if directory exists and isn't empty
    DIR *dir = opendir(folder_path);
    if (dir == NULL)
    {
        fprintf(stderr, "Directory is null. Error: %lu\n", GetLastError());
        return 1;
    }

    const char *allowed_extensions[] = {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".webp", ".tiff"};
    int num_ext = sizeof(allowed_extensions) / sizeof(allowed_extensions[0]);

    // Loop through entries
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
    {
        // Get the file type
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s\\%s", folder_path, entry->d_name);
        const char *dot = strrchr(entry->d_name, '.');
        if (dot == NULL)
        {
            continue;
        }

        // Check if current file is of an image type, print its name
        for (int i = 0; i < num_ext; i++)
        {
            if ((strcasecmp(dot, allowed_extensions[i]) == 0) && (strcmp(full_path, excluded_file) != 0))
            {
                // Add full_path to memory allocation array
                char **tmp = realloc(path_arr, (count + 1) * sizeof(char *));

                if (tmp == NULL)
                {
                    // Handle out-of-memory error; arr is still valid here
                    printf("Allocation failed\n");
                    free(path_arr);
                    return 0;
                }
                else
                {
                    path_arr = tmp;                                  // update path array with new mem alloc
                    path_arr[count] = malloc(strlen(full_path) + 1); // Allocate memory for the actual path string

                    if (path_arr[count] == NULL)
                    {
                        printf("Allocation failed\n");

                        // free memory
                        for (size_t j = 0; j < count; j++)
                            free(path_arr[j]);

                        free(path_arr);
                        return 0;
                    }
                    // copy the path into index of count
                    strcpy(path_arr[count], full_path);
                    count++;
                    break;
                }
            }
        }
    }

    if (count == 0)
    {
        printf("No images found.\n");
        return 1;
    }
    printf("Images Found:. %lli\n", count);

    // From array choose random index
    size_t length = count;
    size_t random_index = rand() % length;

    // return path
    char *rand_path = path_arr[random_index];
    printf("Random Image Path: %s\n", rand_path);
    printf("Excluded files: %s\n", excluded_file);
    snprintf(result, result_size, "%s", rand_path);

    // Close dir and Free memory
    if (closedir(dir) == -1)
    {
        fprintf(stderr, "Close DIR failed. Error: %lu\n", GetLastError());
        return 1;
    }

    for (size_t i = 0; i < count; i++)
    {
        free(path_arr[i]);
    }

    free(path_arr);

    return 0;
}

// Converts paths correctly for windows
int convertPath(wchar_t *image_path, const char *input_path)
{
    // Convert UTF-8 path to UTF-16
    wchar_t widePath[MAX_PATH];

    int converted = MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        input_path,
        -1,
        widePath,
        MAX_PATH);

    if (converted == 0)
    {
        fprintf(stderr, "Failed to convert path. Error: %lu\n", GetLastError());
        return 1;
    }
    DWORD len = GetFullPathNameW(widePath, MAX_PATH, image_path, NULL);
    if (len == 0 || len >= MAX_PATH)
    {
        fwprintf(stderr, L"Invalid path. Error code: %lu\n", GetLastError());
        return 1;
    }

    return 0;
}

// Main method for wallpaper
int wallpaper_tool(int argc, char *argv[])
{
    srand((unsigned int)time(NULL)); // need to check if this can stay here or HAS to go in main.c?

    static struct option long_options[] = {
        {"exclude", required_argument, 0, 'e'},
        {0, 0, 0, 0}};
    const char *excluded_image = NULL;

    int opt;
    // Skip the action and path arguments
    optind = 3;

    while ((opt = getopt_long(argc, argv, "e:", long_options, NULL)) != -1)
    {
        switch (opt)
        {
        case 'e':
            excluded_image = optarg;
            break;

        default:
            return 1;
        }
    }

    wchar_t image_path[MAX_PATH];

    // Random file
    if (strcmp(argv[1], "random") == 0)
    {
        char rand_image_path[MAX_PATH];
        int rand_image = getImgFile(argv[2], excluded_image, rand_image_path, sizeof(rand_image_path));

        if (rand_image != 0)
        {
            printf("Failed to find random image.\n");
            return 1;
        }

        int conversion_result = convertPath(image_path, rand_image_path);
        if (conversion_result != 0)
        {
            return conversion_result;
        }

        BOOL success = SystemParametersInfoW(
            SPI_SETDESKWALLPAPER,
            0,
            (PVOID)image_path,
            SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

        if (success)
        {
            printf("Chose a random wallpaper!\n");
            return 0;
        }
        else
        {
            fprintf(stderr, "Failed to update wallpaper. Error code: %lu\n", GetLastError());
            return 1;
        }
    }
    // set to specific file
    else if (strcmp(argv[1], "set") == 0)
    {
        int conversion_result = convertPath(image_path, argv[2]);
        if (conversion_result != 0)
        {
            return conversion_result;
        }

        BOOL success = SystemParametersInfoW(
            SPI_SETDESKWALLPAPER,
            0,
            (PVOID)image_path,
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
    else if (strcmp(argv[1], "help") == 0 || strcmp(argv[1], "-h") == 0)
    {
        printf("How to use:\n");
        usage();
    }
    else
    {
        fprintf(stderr, "Unknown command: %s\n", argv[1]);
        return 1;
    }

    return 0;
}

// Prints usage instructions and exits the program.
void usage()
{
    printf("Usage: %s [wallpaper] [option] [path] [flags] [other]\n", PROGRAM_NAME);
    fputs("Perform actions on target files.\n\n", stdout);

    fputs("Options:\n", stdout);
    fputs("  random,               set a random wallpaper\n", stdout);
    fputs("  set,                  set a wallpaper\n", stdout);
    fputs("  is,                   display path of current wallpaper\n", stdout);
    fputs("  -h, --help            display this help and exit\n", stdout);
    fputs("  -v, --version         output version information and exit\n", stdout);

    fputs("Path:\n", stdout);
    fputs("  Folder,               \"C:\\path\\to\\folder\"\n", stdout);
    fputs("  File,                 \"C:\\path\\to\\skip.jpg\"\n", stdout);

    fputs("Flags:\n", stdout);
    fputs("  -e, --exclude=FILE    skip FILE during processing\n", stdout);

    fputs("\nExamples:\n"
          "  oats random \"C:\\path\\to\\folder\" -e \"C:\\path\\to\\skip.jpg\"\n",
          stdout);
    exit(0);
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