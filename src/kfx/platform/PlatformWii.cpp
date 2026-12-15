#include "pre_inc.h"
#include "kfx/platform/PlatformLinux.h"
#include "kfx/platform/FileFind.h"
#include "platform.h" // kfxmain
#include "bflib_fileio.h"
#include "config.h" // keeper_runtime_directory (GetUserPrefDir() SDL-less fallback)
#include <SDL3/SDL.h>
#include <cstdlib>
#include <cctype>
#include <cstring>
#include <algorithm>
#include <memory>
#include <sys/types.h>
#include <sys/stat.h>
#include <fnmatch.h>
#include "post_inc.h"

#include <gccore.h>
#include <fat.h>
#include <errno.h>
#include <reent.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <ogc/ios.h>
#include <cstdlib>

#include <ogc/disc_io.h>

#include <tuxedo/ppc/exception.h>

#include <ogc/system.h>

/**************** */

#include <unwind.h>

struct BacktraceData
{
    int depth;
};

static _Unwind_Reason_Code trace_callback(
    struct _Unwind_Context *context,
    void *arg)
{
    BacktraceData *data = (BacktraceData *)arg;

    uintptr_t ip = _Unwind_GetIP(context);

    if (ip)
    {
        SYS_Report("#%-2d PC=%08x\n",
            data->depth,
            (unsigned int)ip);

        data->depth++;
    }

    if (data->depth >= 32)
        return _URC_END_OF_STACK;

    return _URC_NO_REASON;
}

void dump_backtrace()
{
    BacktraceData data = {};
    SYS_Report("Backtrace:\n");

    _Unwind_Backtrace(trace_callback, &data);
}

static void my_panic_handler(unsigned exid, PPCContext* ctx)
{

    SYS_Report("=== KeeperFX exception ===\n");
    SYS_Report("Exception: %u\n", exid);

    SYS_Report("PC : %08x\n", ctx->pc);
    SYS_Report("LR : %08x\n", ctx->lr);
    SYS_Report("CTR: %08x\n", ctx->ctr);
    SYS_Report("MSR: %08x\n", ctx->msr);
    SYS_Report("CR : %08x\n", ctx->cr);
    SYS_Report("XER: %08x\n", ctx->xer);

    for (int i = 0; i < 32; i += 4)
    {
        SYS_Report(
            "r%-2d=%08x r%-2d=%08x r%-2d=%08x r%-2d=%08x\n",
            i,   ctx->gpr[i],
            i+1, ctx->gpr[i+1],
            i+2, ctx->gpr[i+2],
            i+3, ctx->gpr[i+3]);
    }

    u32* sp = (u32*)ctx->gpr[1];

    for (int i = 0; i < 8; i++)
    {
        SYS_Report("%08x: %08x\n",
            (u32)&sp[i], sp[i]);
    }

    while (1)
    {
        // wait forever
    }


}

void install_exception_handler(void)
{
    PPCExcptCurPanicFn = my_panic_handler;
}

/***********/

static void wii_bootstrap_banner(void)
{
    VIDEO_Init();
    GXRModeObj* mode = VIDEO_GetPreferredMode(NULL);
    void* framebuffer = MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));

    size_t fb_size = (size_t)mode->fbWidth * (size_t)mode->xfbHeight * VI_DISPLAY_PIX_SZ;
    memset(framebuffer, 0x00, fb_size);

    VIDEO_Configure(mode);
    VIDEO_SetNextFramebuffer(framebuffer);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (mode->viTVMode & VI_NON_INTERLACE) {
        VIDEO_WaitVSync();
    }

}

static void wii_init_filesystem(void)
{
    __IOS_LoadStartupIOS();

    extern DISC_INTERFACE __io_wiisd;

    SYS_Report("startup=%d\n", __io_wiisd.startup());
    SYS_Report("isInserted=%d\n", __io_wiisd.isInserted());

    SYS_Report("WII_FS: wii_init_filesystem entered (build %s)\n", __DATE__ " " __TIME__);

    SYS_Report("WII_FS: calling fatInitDefault...\n");
    const int fat_ok = fatInitDefault();
    SYS_Report("WII_FS: fatInitDefault=%d\n", fat_ok);
    if (!fat_ok) {
        SYS_Report("WII_FS: FAT mount failed - need SD/USB in Dolphin\n");
    }

    // Try to chdir to a location with KeeperFX files
    static const char *cwd_candidates[] = {
        "sd:/apps/keeperfx",
        "sd:/keeperfx",
        "sd:/",
        "usb:/apps/keeperfx",
        "usb:/keeperfx",
        "usb:/",
    };

    for (unsigned long i = 0; i < sizeof(cwd_candidates) / sizeof(cwd_candidates[0]); i++) {
        const char *candidate = cwd_candidates[i];
        int rc = chdir(candidate);
        SYS_Report("WII_FS: chdir('%s') = %d (errno=%d)\n", candidate, rc, errno);
        if (rc == 0) {
            return;
        }
    }

    // Dump what we can see from current dir regardless
    SYS_Report("WII_FS: all chdir candidates failed, listing '.':\n");
}

static bool filespec_is_pattern(const char* filespec)
{
    return strchr(filespec, '*') != nullptr;
}

static std::string directory_from_filespec(const char* filespec)
{
    const auto sep = strrchr(filespec, '/');
    if (sep && sep != filespec) {
        return std::string(filespec, sep - filespec);
    }
    return ".";
}

const char* PlatformLinux::GetOSVersion() const { return "Wii"; }
const void* PlatformLinux::GetImageBase() const { return nullptr; }
const char* PlatformLinux::GetWineVersion() const { return nullptr; } // running native
const char* PlatformLinux::GetWineHost() const { return nullptr; }    // running native

const char* PlatformLinux::GetUserPrefDir()
{
    static char pref_path[512] = {};
    if (pref_path[0] != '\0')
        return pref_path;
    char* sdl_path = SDL_GetPrefPath("keeperfx", "keeperfx");
    if (sdl_path)
    {
        snprintf(pref_path, sizeof(pref_path), "%s", sdl_path);
        size_t len = strlen(pref_path);
        if (len > 0 && pref_path[len - 1] == '/')
            pref_path[len - 1] = '\0';
        SDL_free(sdl_path);
    }
    else
    {
        // Fall back to the game's own runtime directory (where keeperfx.cfg
        // already lives) rather than an SDL-less user-pref concept this
        // branch doesn't otherwise have.
        snprintf(pref_path, sizeof(pref_path), "%s", keeper_runtime_directory);
    }
    return pref_path;
}

TbFileFind* PlatformLinux::FileFindFirst(const char* filespec, TbFileEntry* entry)
{
    try {
        auto ff = std::make_unique<TbFileFind>();
        bool is_pattern = filespec_is_pattern(filespec);
        std::string path = is_pattern ? directory_from_filespec(filespec) : filespec;
        DIR* handle = opendir(path.c_str());
        if (handle) {
            while (auto de = readdir(handle)) {
                if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) {
                    continue;
                }
                const std::string file_path = path + "/" + de->d_name;
                if (is_pattern && fnmatch(filespec, file_path.c_str(), FNM_FILE_NAME | FNM_CASEFOLD) != 0) {
                    continue;
                }
                struct stat sb;
                if (stat(file_path.c_str(), &sb) < 0 || !S_ISREG(sb.st_mode)) {
                    continue;
                }
                std::string key = de->d_name;
                for (size_t i = 0; i < key.size(); i++) {
                    key[i] = (char)tolower((unsigned char)key[i]);
                }
                ff->names.emplace_back(key, de->d_name);
            }
            closedir(handle);
        }
        if (!ff->names.empty()) {
            std::sort(ff->names.begin(), ff->names.end());
            entry->Filename = ff->names[0].second.c_str();
            return ff.release();
        }
    } catch (...) {}
    return nullptr;
}

bool PlatformLinux::VideoInit()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;
    atexit(SDL_Quit);
    return true;
}

void   PlatformLinux::SetRedbookVolume(SoundVolume) {}
TbBool PlatformLinux::PlayRedbookTrack(int) { return false; }
void   PlatformLinux::PauseRedbookTrack() {}
void   PlatformLinux::ResumeRedbookTrack() {}
void   PlatformLinux::StopRedbookTrack() {}

int  PlatformLinux::InitSteam() { return -1; }
void PlatformLinux::ShutdownSteam() {}

/******************************************************************************/
// Process entry point.

extern "C" int main(int argc, char *argv[])
{
    SYS_Report("WII_WRAP: wii_kfx_entry begin\n");
    (void)argc;
    (void)argv;
    static char app_path_bin[] = "bin/keeperfx_wii.dol";
    char* safe_argv[] = { app_path_bin, NULL };
    int safe_argc = 1;

    install_exception_handler();
    wii_init_filesystem();
    wii_bootstrap_banner();

    int result = kfxmain(safe_argc, safe_argv);
    SYS_Report("WII_WRAP: end\n");
    return result;
}