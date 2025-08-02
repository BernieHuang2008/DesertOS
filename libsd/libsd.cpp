#include "libsd.h"
#include "src/debug.h"

#include <FS.h>
#include <SD.h>
#include <SPI.h>

void listDir(fs::FS &fs, const char *dirname, int levels, void (*callback)(const char *, FS_ITEM_TYPE, size_t))
{
    Debug("Listing directory: %s\n", dirname);

    File root = fs.open(dirname);
    if (!root)
    {
        Debug("Failed to open directory\n");
        return;
    }
    if (!root.isDirectory())
    {
        Debug("Not a directory\n");
        return;
    }

    File file = root.openNextFile();
    while (file)
    {
        if (file.isDirectory())
        {
            Debug("  DIR : ");
            Debug(file.name());
            if (callback)
            {
                callback(file.name(), FS_ITEM_TYPE::DIR, 0);
            }
            if (levels)
            {
                listDir(fs, file.path(), levels - 1, callback);
            }
        }
        else
        {
            Debug("  FILE: ");
            Debug(file.name());
            Debug("  SIZE: ");
            Debug(file.size());
            if (callback)
            {
                callback(file.name(), FS_ITEM_TYPE::FILE, file.size());
            }
        }
        file = root.openNextFile();
    }
}

bool createDir(fs::FS &fs, const char *path)
{
    Debug("Creating Dir: %s\n", path);
    if (fs.mkdir(path))
    {
        Debug("Dir created\n");
        return true;
    }
    else
    {
        Debug("mkdir failed\n");
    }
    return false;
}

bool removeDir(fs::FS &fs, const char *path)
{
    Debug("Removing Dir: %s\n", path);
    if (fs.rmdir(path))
    {
        Debug("Dir removed\n");
        return true;
    }
    else
    {
        Debug("rmdir failed\n");
    }
    return false;
}

const char *readFile(fs::FS &fs, const char *path, int start, int end)
{
    Debug("Reading file: %s\n", path);

    File file = fs.open(path);
    if (!file)
    {
        Debug("Failed to open file for reading\n");
        return nullptr;
    }

    // Seek to start position
    if (start > 0)
    {
        file.seek(start);
    }

    String content;
    Debug("Read from file: ");

    int bytesRead = 0;
    int bytesToRead = (end > start) ? (end - start) : file.size() - start;

    while (file.available() && bytesRead < bytesToRead)
    {
        content += (char)file.read();
        bytesRead++;
    }

    file.close();
    return content.c_str();
}

int readFile(fs::FS &fs, const char *path, int start, int end, uint8_t *buffer)
{
    Debug("Reading file into buffer: %s\n", path);

    File file = fs.open(path);
    if (!file)
    {
        Debug("Failed to open file for reading\n");
        return -1;
    }

    // Seek to start position
    if (start > 0)
    {
        file.seek(start);
    }

    int bytesRead = 0;
    int bytesToRead = (end > start) ? (end - start) : file.size() - start;

    while (file.available() && bytesRead < bytesToRead)
    {
        buffer[bytesRead++] = file.read();
    }

    file.close();
    return bytesRead;
}

bool writeFile(fs::FS &fs, const char *path, const char *message)
{
    Debug("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if (!file)
    {
        Debug("Failed to open file for writing\n");
        return false;
    }
    if (file.print(message))
    {
        Debug("File written\n");
        file.close();
        return true;
    }
    else
    {
        Debug("Write failed\n");
    }
    file.close();
    return false;
}

bool appendFile(fs::FS &fs, const char *path, const char *message)
{
    Debug("Appending to file: %s\n", path);

    File file = fs.open(path, FILE_APPEND);
    if (!file)
    {
        Debug("Failed to open file for appending\n");
        return false;
    }
    if (file.print(message))
    {
        Debug("Message appended\n");
        file.close();
        return true;
    }
    else
    {
        Debug("Append failed\n");
    }
    file.close();
    return false;
}

bool renameFile(fs::FS &fs, const char *path1, const char *path2)
{
    Debug("Renaming file %s to %s\n", path1, path2);
    if (fs.rename(path1, path2))
    {
        Debug("File renamed\n");
        return true;
    }
    else
    {
        Debug("Rename failed\n");
        return false;
    }
}

bool deleteFile(fs::FS &fs, const char *path)
{
    Debug("Deleting file: %s\n", path);
    if (fs.remove(path))
    {
        Debug("File deleted\n");
        return true;
    }
    else
    {
        Debug("Delete failed\n");
    }
    return false;
}
