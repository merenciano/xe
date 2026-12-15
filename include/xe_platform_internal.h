#ifndef XE_PLATFORM_INTERNAL_H
#define XE_PLATFORM_INTERNAL_H

/* OS specific pieces of xe_platform. Implemented once per platform in
   src/xe_platform_win32.c and src/xe_platform_posix.c so that no other
   translation unit has to deal with <windows.h> or <unistd.h>.
   xe_file_mtime() is also implemented there, behind its public prototype. */

/* Moves the working directory next to the running executable, so that
   relative asset paths resolve the same way regardless of where the app
   was launched from. */
void xe__platform_set_cwd_to_executable_dir(void);

#endif /* XE_PLATFORM_INTERNAL_H */
