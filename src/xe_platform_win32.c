#include <xe_platform_internal.h>
#include <xe_platform.h>

#include <llulu/lu_log.h>

#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

void
xe__platform_set_cwd_to_executable_dir(void)
{
    char path[4096];
    DWORD len = GetModuleFileNameA(NULL, path, (DWORD)sizeof(path));
    if (len == 0 || len >= (DWORD)sizeof(path)) {
        return;
    }

    char *slash = strrchr(path, '\\');
    if (!slash) {
        slash = strrchr(path, '/');
    }
    if (!slash) {
        return;
    }

    *slash = '\0';
    SetCurrentDirectoryA(path);
}

int64_t
xe_file_mtime(const char *path)
{
    struct _stat st;
    if (_stat(path, &st) != 0) {
        lu_log_err("%s could not be stat'ed: %s", path, strerror(errno));
        return LU_ERR_FILE;
    }

    return (int64_t)st.st_mtime;
}
