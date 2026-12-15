#include <xe_platform_internal.h>
#include <xe_platform.h>

#include <llulu/lu_log.h>

#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void
xe__platform_set_cwd_to_executable_dir(void)
{
    char path[4096];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (len <= 0) {
        return;
    }

    path[len] = '\0';
    char *slash = strrchr(path, '/');
    if (!slash) {
        return;
    }

    *slash = '\0';
    chdir(path);
}

int64_t
xe_file_mtime(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0) {
        lu_log_err("%s could not be stat'ed: %s", path, strerror(errno));
        return LU_ERR_FILE;
    }

    return (int64_t)st.st_mtime;
}
