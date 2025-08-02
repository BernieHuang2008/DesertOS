#ifndef LIBSD_H
#define LIBSD_H

#include <FS.h>
#include <stdint.h>

enum FS_ITEM_TYPE
{
    FILE = 0,
    DIR = 1
};

// Directory operations
void listDir(fs::FS &fs, const char *dirname, int levels, void (*callback)(const char*, FS_ITEM_TYPE, size_t));
bool createDir(fs::FS &fs, const char *path);
bool removeDir(fs::FS &fs, const char *path);

// File operations
const char* readFile(fs::FS &fs, const char *path, int start = 0, int end = -1);
int readFile(fs::FS &fs, const char* path, int start, int end, uint8_t* buffer);
bool writeFile(fs::FS &fs, const char *path, const char *message);
bool appendFile(fs::FS &fs, const char *path, const char *message);
bool renameFile(fs::FS &fs, const char *path1, const char *path2);
bool deleteFile(fs::FS &fs, const char *path);

#endif // LIBSD_H