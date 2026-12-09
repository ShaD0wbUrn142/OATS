#ifndef WALLPAPER_H
#define WALLPAPER_H

int wallpaper_tool(int argc, char *argv[]);
int getImgFile(const char *folder_path, const char *excluded_file, char *result, size_t result_size);

#endif