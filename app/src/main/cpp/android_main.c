//
// Android entry point wrapper for Chocolate Doom (arm64-v8a).
// Redirects IWAD search, config files, and savegames to SDL_AndroidGetExternalStoragePath()
// without modifying core Chocolate Doom gameplay logic.
//

#include "config.h"

#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/log.h>
#define ANDROID_LOG_TAG "ChocolateDoom"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, ANDROID_LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, ANDROID_LOG_TAG, __VA_ARGS__)
#else
#define LOGI(...) ((void)0)
#define LOGE(...) ((void)0)
#endif

#include "SDL.h"

#include "doomtype.h"
#include "i_system.h"
#include "m_argv.h"
#include "m_misc.h"

void D_DoomMain(void);

static const char *const SUPPORTED_IWADS[] = {
    "doom1.wad",
    "freedoom1.wad",
    "doom.wad",
    "doom2.wad",
    "plutonia.wad",
    "tnt.wad",
    "freedoom2.wad",
    "freedm.wad",
    "chex.wad",
    "hacx.wad",
    NULL
};

static const char *GetAndroidStorageDir(void)
{
    const char *dir = SDL_AndroidGetExternalStoragePath();
    if (dir == NULL || dir[0] == '\0')
    {
        dir = SDL_AndroidGetInternalStoragePath();
    }
    return dir;
}

static void EnsureDirExists(const char *path)
{
    if (path == NULL || path[0] == '\0')
    {
        return;
    }
    if (mkdir(path, 0775) != 0 && errno != EEXIST)
    {
        LOGE("mkdir(%s) failed: %s", path, strerror(errno));
    }
}

static int HasAnySupportedIWAD(const char *dir_path)
{
    DIR *dir;
    struct dirent *entry;

    if (dir_path == NULL || dir_path[0] == '\0')
    {
        return 0;
    }

    dir = opendir(dir_path);
    if (dir == NULL)
    {
        LOGE("opendir(%s) failed: %s", dir_path, strerror(errno));
        return 0;
    }

    while ((entry = readdir(dir)) != NULL)
    {
        for (int i = 0; SUPPORTED_IWADS[i] != NULL; ++i)
        {
            if (strcasecmp(entry->d_name, SUPPORTED_IWADS[i]) == 0)
            {
                LOGI("Found IWAD: %s/%s", dir_path, entry->d_name);
                closedir(dir);
                return 1;
            }
        }
    }

    closedir(dir);
    return 0;
}

// Wrap SDL_GetPrefPath via -Wl,--wrap=SDL_GetPrefPath so Chocolate Doom
// stores configs, savegames, and autoload dirs in the user-accessible
// Android external app files directory (/Android/data/<package>/files/).
char *__wrap_SDL_GetPrefPath(const char *org, const char *app)
{
    const char *base = GetAndroidStorageDir();
    size_t len;
    char *result;

    (void)org;
    (void)app;

    if (base == NULL || base[0] == '\0')
    {
        return NULL;
    }

    len = strlen(base);
    result = (char *)SDL_malloc(len + 2); // room for trailing '/' and '\0'
    if (result == NULL)
    {
        return NULL;
    }

    memcpy(result, base, len);
    if (len > 0 && result[len - 1] != '/')
    {
        result[len++] = '/';
    }
    result[len] = '\0';

    EnsureDirExists(result);
    return result;
}

static char *BuildJoinPath(const char *dir, const char *name)
{
    size_t dlen = strlen(dir);
    size_t nlen = strlen(name);
    int need_slash = (dlen > 0 && dir[dlen - 1] != '/');
    char *out = (char *)malloc(dlen + (need_slash ? 1 : 0) + nlen + 1);
    assert(out != NULL);

    memcpy(out, dir, dlen);
    if (need_slash)
    {
        out[dlen++] = '/';
    }
    memcpy(out + dlen, name, nlen + 1);
    return out;
}

int main(int argc, char **argv)
{
    const char *storage_dir = GetAndroidStorageDir();
    int extra_args = 0;
    char *savedir = NULL;
    char *cfg_path = NULL;
    char *extracfg_path = NULL;

    if (storage_dir != NULL && storage_dir[0] != '\0')
    {
        EnsureDirExists(storage_dir);
        if (chdir(storage_dir) != 0)
        {
            LOGE("chdir(%s) failed: %s", storage_dir, strerror(errno));
        }
        setenv("DOOMWADDIR", storage_dir, 1);
        LOGI("Using Android storage dir: %s", storage_dir);

        if (!HasAnySupportedIWAD(storage_dir))
        {
            char msg[1024];
            snprintf(
                msg,
                sizeof(msg),
                "File IWAD tidak ditemukan!\n\n"
                "Salin salah satu file berikut ke folder:\n"
                "%s\n\n"
                "File yang didukung:\n"
                "- doom1.wad (Shareware)\n"
                "- freedoom1.wad (Freedoom Phase 1)\n"
                "- doom.wad (Doom / Ultimate Doom)\n"
                "- doom2.wad (Doom II)\n\n"
                "Setelah file disalin, buka kembali aplikasi ini.",
                storage_dir
            );
            LOGE("Missing IWAD in %s", storage_dir);
            SDL_ShowSimpleMessageBox(
                SDL_MESSAGEBOX_ERROR,
                "Chocolate Doom - WAD Not Found",
                msg,
                NULL
            );
            return 1;
        }

        savedir = BuildJoinPath(storage_dir, "savegames");
        EnsureDirExists(savedir);
        cfg_path = BuildJoinPath(storage_dir, "default.cfg");
        extracfg_path = BuildJoinPath(storage_dir, "chocolate-doom.cfg");
        extra_args = 6;
    }
    else
    {
        LOGE("SDL_AndroidGetExternalStoragePath() returned NULL");
        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            "Chocolate Doom - Storage Error",
            "Tidak dapat mengakses direktori penyimpanan aplikasi di Android.",
            NULL
        );
        return 1;
    }

    // Save command line arguments plus Android config/save paths
    myargc = argc + extra_args;
    myargv = (char **)malloc((size_t)myargc * sizeof(char *));
    assert(myargv != NULL);

    for (int i = 0; i < argc; i++)
    {
        myargv[i] = M_StringDuplicate(argv[i]);
    }

    if (extra_args == 6)
    {
        int idx = argc;
        myargv[idx++] = M_StringDuplicate("-config");
        myargv[idx++] = cfg_path;
        myargv[idx++] = M_StringDuplicate("-extraconfig");
        myargv[idx++] = extracfg_path;
        myargv[idx++] = M_StringDuplicate("-savedir");
        myargv[idx++] = savedir;
    }

    M_FindResponseFile();
    M_SetExeDir();

    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");

    // Start Chocolate Doom
    D_DoomMain();

    return 0;
}
