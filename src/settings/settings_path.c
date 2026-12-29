#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    #include <shlobj.h>
    #include <direct.h>
#else
    #include <sys/stat.h>
    #include <sys/types.h>
    #include <errno.h>
    #include <pwd.h>
    #include <unistd.h>
#endif

/* Helper to create a directory (and its immediate parent if needed) */
static int ensure_dir_exists(const char *path) {
    char *tmp = strdup(path);
    if (!tmp) return -1;

    size_t len = strlen(tmp);
    if (len > 0 && (tmp[len - 1] == '/' || tmp[len - 1] == '\\')) {
        tmp[len - 1] = '\0';
    }

    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/' || *p == '\\') {
            char sep = *p;
            *p = '\0';
#ifdef _WIN32
            _mkdir(tmp);
#else
            mkdir(tmp, 0755);
#endif
            *p = sep;
        }
    }

#ifdef _WIN32
    int res = (_mkdir(tmp) == 0 || errno == EEXIST) ? 0 : -1;
#else
    int res = (mkdir(tmp, 0755) == 0 || errno == EEXIST) ? 0 : -1;
#endif
    free(tmp);
    return res;
}

/**
 * Returns a newly allocated UTF-8 path to the user's save directory for `app_name`
 * (with trailing slash), creating the directory if it does not exist.
 * Caller must free() the returned pointer. Returns NULL on failure.
 */
char *get_user_save_dir(const char *app_name) {
    if (!app_name || !*app_name) return NULL;
    char *result = NULL;

#if defined(_WIN32)
    PWSTR wpath = NULL;
    /* Use FOLDERID_SavedGames if you specifically want C:\Users\<User>\Saved Games */
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_RoamingAppData, KF_FLAG_CREATE, NULL, &wpath))) {
        int utf8_len = WideCharToMultiByte(CP_UTF8, 0, wpath, -1, NULL, 0, NULL, NULL);
        if (utf8_len > 0) {
            char *base = malloc(utf8_len);
            if (base) {
                WideCharToMultiByte(CP_UTF8, 0, wpath, -1, base, utf8_len, NULL, NULL);
                size_t total = strlen(base) + strlen(app_name) + 3;
                result = malloc(total);
                if (result) {
                    snprintf(result, total, "%s\\%s\\", base, app_name);
                }
                free(base);
            }
        }
        CoTaskMemFree(wpath);
    }

#elif defined(__APPLE__)
    const char *home = getenv("HOME");
    if (!home || !*home) {
        struct passwd *pw = getpwuid(getuid());
        if (pw) home = pw->pw_dir;
    }
    if (home && *home) {
        const char *sub = "/Library/Application Support/";
        size_t total = strlen(home) + strlen(sub) + strlen(app_name) + 2;
        result = malloc(total);
        if (result) {
            snprintf(result, total, "%s%s%s/", home, sub, app_name);
        }
    }

#else /* Linux / BSD / POSIX */
    const char *xdg_data = getenv("XDG_DATA_HOME");
    if (xdg_data && *xdg_data) {
        size_t total = strlen(xdg_data) + strlen(app_name) + 3;
        result = malloc(total);
        if (result) {
            snprintf(result, total, "%s/%s/", xdg_data, app_name);
        }
    } else {
        const char *home = getenv("HOME");
        if (!home || !*home) {
            struct passwd *pw = getpwuid(getuid());
            if (pw) home = pw->pw_dir;
        }
        if (home && *home) {
            const char *sub = "/.local/share/";
            size_t total = strlen(home) + strlen(sub) + strlen(app_name) + 2;
            result = malloc(total);
            if (result) {
                snprintf(result, total, "%s%s%s/", home, sub, app_name);
            }
        }
    }
#endif

    if (result && ensure_dir_exists(result) != 0) {
        free(result);
        return NULL;
    }

    return result;
}
