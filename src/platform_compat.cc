#include "platform_compat.h"

#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#else
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifdef _WIN32
#include <timeapi.h>
#else
#include <chrono>
#endif

#include <SDL.h>

#ifdef __PS4__
#include "platform/ps4/ps4.h"
#endif

namespace fallout {

#ifndef _WIN32
static int compat_mkdirs(const char* path, bool includeLast)
{
    char workPath[COMPAT_MAX_PATH];
    if (path == NULL || strlen(path) >= sizeof(workPath)) return -1;
    strcpy(workPath, path);
    size_t length = strlen(workPath);
    while (length > 1 && workPath[length - 1] == '/') workPath[--length] = '\0';

    char* start = workPath + (workPath[0] == '/' ? 1 : 0);
    for (char* p = start; ; p++) {
        if (*p != '/' && *p != '\0') continue;
        bool isLast = *p == '\0';
        if (isLast && !includeLast) break;
        char saved = *p;
        *p = '\0';
        if (*workPath != '\0' && strcmp(workPath, ".") != 0) {
            if (mkdir(workPath, 0755) != 0 && errno != EEXIST) {
                *p = saved;
                return -1;
            }
            struct stat st;
            if (stat(workPath, &st) != 0 || !S_ISDIR(st.st_mode)) {
                *p = saved;
                errno = ENOTDIR;
                return -1;
            }
        }
        *p = saved;
        if (isLast) break;
    }
    return 0;
}
#endif

int compat_stricmp(const char* string1, const char* string2)
{
    return SDL_strcasecmp(string1, string2);
}

int compat_strnicmp(const char* string1, const char* string2, size_t size)
{
    return SDL_strncasecmp(string1, string2, size);
}

char* compat_strupr(char* string)
{
    return SDL_strupr(string);
}

char* compat_strlwr(char* string)
{
    return SDL_strlwr(string);
}

char* compat_itoa(int value, char* buffer, int radix)
{
    return SDL_itoa(value, buffer, radix);
}

void compat_splitpath(const char* path, char* drive, char* dir, char* fname, char* ext)
{
#ifdef _WIN32
    _splitpath(path, drive, dir, fname, ext);
#else
    const char* driveStart = path;
    if (path[0] == '/' && path[1] == '/') {
        path += 2;
        while (*path != '\0' && *path != '/' && *path != '.') {
            path++;
        }
    }

    if (drive != NULL) {
        size_t driveSize = path - driveStart;
        if (driveSize > COMPAT_MAX_DRIVE - 1) {
            driveSize = COMPAT_MAX_DRIVE - 1;
        }
        strncpy(drive, path, driveSize);
        drive[driveSize] = '\0';
    }

    const char* dirStart = path;
    const char* fnameStart = path;
    const char* extStart = NULL;

    const char* end = path;
    while (*end != '\0') {
        if (*end == '/') {
            fnameStart = end + 1;
        } else if (*end == '.') {
            extStart = end;
        }
        end++;
    }

    if (extStart == NULL) {
        extStart = end;
    }

    if (dir != NULL) {
        size_t dirSize = fnameStart - dirStart;
        if (dirSize > COMPAT_MAX_DIR - 1) {
            dirSize = COMPAT_MAX_DIR - 1;
        }
        strncpy(dir, path, dirSize);
        dir[dirSize] = '\0';
    }

    if (fname != NULL) {
        size_t fileNameSize = extStart - fnameStart;
        if (fileNameSize > COMPAT_MAX_FNAME - 1) {
            fileNameSize = COMPAT_MAX_FNAME - 1;
        }
        strncpy(fname, fnameStart, fileNameSize);
        fname[fileNameSize] = '\0';
    }

    if (ext != NULL) {
        size_t extSize = end - extStart;
        if (extSize > COMPAT_MAX_EXT - 1) {
            extSize = COMPAT_MAX_EXT - 1;
        }
        strncpy(ext, extStart, extSize);
        ext[extSize] = '\0';
    }
#endif
}

void compat_makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext)
{
#ifdef _WIN32
    _makepath(path, drive, dir, fname, ext);
#else
    path[0] = '\0';

    if (drive != NULL) {
        if (*drive != '\0') {
            strcpy(path, drive);
            path = strchr(path, '\0');

            if (path[-1] == '/') {
                path--;
            } else {
                *path = '/';
            }
        }
    }

    if (dir != NULL) {
        if (*dir != '\0') {
            if (*dir != '/' && *path == '/') {
                path++;
            }

            strcpy(path, dir);
            path = strchr(path, '\0');

            if (path[-1] == '/') {
                path--;
            } else {
                *path = '/';
            }
        }
    }

    if (fname != NULL && *fname != '\0') {
        if (*fname != '/' && *path == '/') {
            path++;
        }

        strcpy(path, fname);
        path = strchr(path, '\0');
    } else {
        if (*path == '/') {
            path++;
        }
    }

    if (ext != NULL) {
        if (*ext != '\0') {
            if (*ext != '.') {
                *path++ = '.';
            }

            strcpy(path, ext);
            path = strchr(path, '\0');
        }
    }

    *path = '\0';
#endif
}

int compat_read(int fileHandle, void* buf, unsigned int size)
{
    return read(fileHandle, buf, size);
}

int compat_write(int fileHandle, const void* buf, unsigned int size)
{
    return write(fileHandle, buf, size);
}

long compat_lseek(int fileHandle, long offset, int origin)
{
    return lseek(fileHandle, offset, origin);
}

long compat_tell(int fd)
{
    return lseek(fd, 0, SEEK_CUR);
}

long compat_filelength(int fd)
{
    long originalOffset = lseek(fd, 0, SEEK_CUR);
    lseek(fd, 0, SEEK_SET);
    long filesize = lseek(fd, 0, SEEK_END);
    lseek(fd, originalOffset, SEEK_SET);
    return filesize;
}

int compat_mkdir(const char* path)
{
    char nativePath[COMPAT_MAX_PATH];
    strcpy(nativePath, path);
    compat_windows_path_to_native(nativePath);
    compat_resolve_path(nativePath);

#ifdef _WIN32
    return mkdir(nativePath);
#else
    return compat_mkdirs(nativePath, true);
#endif
}

unsigned int compat_timeGetTime()
{
#ifdef _WIN32
    return timeGetTime();
#else
    static auto start = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    return static_cast<unsigned int>(std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count());
#endif
}

FILE* compat_fopen(const char* path, const char* mode)
{
    char nativePath[COMPAT_MAX_PATH];
#ifdef __PS4__
    // The PS4 working directory can report chdir() success while relative
    // fopen/opendir calls fail after the jailbreak credential transition.
    // Anchor game files to the selected data directory instead.
    if (path[0] != '/') {
        snprintf(nativePath, sizeof(nativePath), "%s/%s", PS4_DATA_PATH, path);
    } else {
        snprintf(nativePath, sizeof(nativePath), "%s", path);
    }
#else
    strcpy(nativePath, path);
#endif
    compat_windows_path_to_native(nativePath);
    compat_resolve_path(nativePath);
#ifndef _WIN32
    if (mode != NULL && (strchr(mode, 'w') != NULL || strchr(mode, 'a') != NULL)) {
        char parent[COMPAT_MAX_PATH];
        strcpy(parent, nativePath);
        char* sep = strrchr(parent, '/');
        if (sep != NULL) {
            if (sep == parent) sep[1] = '\0';
            else *sep = '\0';
            if (compat_mkdirs(parent, true) != 0) {
#ifdef __PS4__
                ps4Log("[ps4] cannot create save parent %s errno=%d\n", parent, errno);
#endif
                return NULL;
            }
        }
    }
#endif
    FILE* stream = fopen(nativePath, mode);
#ifdef __PS4__
    if (stream == NULL && mode != NULL && (strchr(mode, 'w') != NULL || strchr(mode, 'a') != NULL)) {
        ps4Log("[ps4] fopen for write failed: %s mode=%s errno=%d\n", nativePath, mode, errno);
    }
#endif
    return stream;
}

int compat_remove(const char* path)
{
    char nativePath[COMPAT_MAX_PATH];
    strcpy(nativePath, path);
    compat_windows_path_to_native(nativePath);
    compat_resolve_path(nativePath);
    return remove(nativePath);
}

int compat_rename(const char* oldFileName, const char* newFileName)
{
    char nativeOldFileName[COMPAT_MAX_PATH];
    strcpy(nativeOldFileName, oldFileName);
    compat_windows_path_to_native(nativeOldFileName);
    compat_resolve_path(nativeOldFileName);

    char nativeNewFileName[COMPAT_MAX_PATH];
    strcpy(nativeNewFileName, newFileName);
    compat_windows_path_to_native(nativeNewFileName);
    compat_resolve_path(nativeNewFileName);

    return rename(nativeOldFileName, nativeNewFileName);
}

void compat_windows_path_to_native(char* path)
{
#ifndef _WIN32
    char* pch = path;
    while (*pch != '\0') {
        if (*pch == '\\') {
            *pch = '/';
        }
        pch++;
    }
#endif
}

void compat_resolve_path(char* path)
{
#ifndef _WIN32
#ifdef __PS4__
    // After the PS4 credential switch, relative directory operations can still
    // resolve against the old working directory. Anchor every relative game
    // path here so mkdir/remove/rename use the same root as compat_fopen.
    if (path[0] != '/') {
        char mappedPath[COMPAT_MAX_PATH];
        int count = snprintf(mappedPath, sizeof(mappedPath), "%s/%s", PS4_DATA_PATH, path);
        if (count > 0 && (size_t)count < sizeof(mappedPath)) {
            strcpy(path, mappedPath);
        }
    }

    // Fallout's legacy fallback patch path is rooted at /FALLOUT on Windows.
    // On PS4, treat that virtual game root as relative to the selected data
    // folder instead of the console filesystem root.
    if (path[0] == '/' && strncmp(path, "/data/", 6) != 0
        && strncmp(path, "/user/", 6) != 0
        && strncmp(path, "/mnt/", 5) != 0
        && strncmp(path, "/app0/", 6) != 0) {
        char mappedPath[COMPAT_MAX_PATH];
        int count = snprintf(mappedPath, sizeof(mappedPath), "%s%s", PS4_DATA_PATH, path);
        if (count > 0 && (size_t)count < sizeof(mappedPath)) {
            strcpy(path, mappedPath);
        }
    }
#endif
    char* pch = path;

    DIR* dir;
    if (pch[0] == '/') {
        dir = opendir("/");
        pch++;
    } else {
        dir = opendir(".");
    }

    while (dir != NULL) {
        char* sep = strchr(pch, '/');
        size_t length;
        if (sep != NULL) {
            length = sep - pch;
        } else {
            length = strlen(pch);
        }

        bool found = false;

        struct dirent* entry = readdir(dir);
        while (entry != NULL) {
            if (strlen(entry->d_name) == length && compat_strnicmp(pch, entry->d_name, length) == 0) {
                strncpy(pch, entry->d_name, length);
                found = true;
                break;
            }
            entry = readdir(dir);
        }

        closedir(dir);
        dir = NULL;

        if (!found) {
            break;
        }

        if (sep == NULL) {
            break;
        }

        *sep = '\0';
        dir = opendir(path);
        *sep = '/';

        pch = sep + 1;
    }
#endif
}

char* compat_strdup(const char* string)
{
    return SDL_strdup(string);
}

// It's a replacement for compat_filelength(fileno(stream)) on platforms without
// fileno defined.
long getFileSize(FILE* stream)
{
    long originalOffset = ftell(stream);
    fseek(stream, 0, SEEK_END);
    long filesize = ftell(stream);
    fseek(stream, originalOffset, SEEK_SET);
    return filesize;
}

} // namespace fallout
