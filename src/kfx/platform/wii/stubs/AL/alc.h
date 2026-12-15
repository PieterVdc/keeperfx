#ifndef KFX_WII_STUB_ALC_H
#define KFX_WII_STUB_ALC_H

#include "al.h"

typedef char ALCchar;
typedef int ALCenum;
typedef int ALCint;
typedef int ALCsizei;
typedef char ALCboolean;
typedef void ALCvoid;
typedef struct ALCdevice ALCdevice;
typedef struct ALCcontext ALCcontext;

#define ALC_FALSE 0
#define ALC_TRUE 1
#define ALC_DEVICE_SPECIFIER 0x200
#define ALC_ALL_DEVICES_SPECIFIER 0x201
#define ALC_FREQUENCY 0x202
#define ALC_FORMAT_CHANNELS_SOFT 0x203
#define ALC_STEREO_SOFT 0x204
#define ALC_FORMAT_TYPE_SOFT 0x205
#define ALC_FLOAT_SOFT 0x206
#define ALC_ANY_SOFT 0x210
#define ALC_STEREO_BASIC_SOFT 0x211
#define ALC_STEREO_UHJ_SOFT 0x212
#define ALC_STEREO_HRTF_SOFT 0x213
#define ALC_SURROUND_5_1_SOFT 0x214
#define ALC_SURROUND_6_1_SOFT 0x215
#define ALC_SURROUND_7_1_SOFT 0x216
#define ALC_HRTF_DISABLED_SOFT 0x220
#define ALC_HRTF_ENABLED_SOFT 0x221
#define ALC_HRTF_DENIED_SOFT 0x222
#define ALC_HRTF_REQUIRED_SOFT 0x223
#define ALC_HRTF_HEADPHONES_DETECTED_SOFT 0x224
#define ALC_HRTF_UNSUPPORTED_FORMAT_SOFT 0x225
#define ALC_OUTPUT_MODE_SOFT 0x230
#define ALC_HRTF_STATUS_SOFT 0x231

#ifdef __cplusplus
extern "C" {
#endif

static inline ALCboolean alcIsExtensionPresent(ALCdevice *device, const ALCchar *name)
{ (void)device; (void)name; return ALC_FALSE; }
static inline void *alcGetProcAddress(ALCdevice *device, const ALCchar *name)
{ (void)device; (void)name; return 0; }
static inline const ALCchar *alcGetString(ALCdevice *device, ALCenum param)
{ (void)device; (void)param; return ""; }
static inline void alcGetIntegerv(ALCdevice *device, ALCenum param, ALCsizei count, ALCint *values)
{
    (void)device;
    (void)param;
    for (ALCsizei i = 0; values != 0 && i < count; ++i) values[i] = 0;
}
static inline ALCcontext *alcCreateContext(ALCdevice *device, const ALCint *attributes)
{ (void)device; (void)attributes; return 0; }
static inline ALCboolean alcMakeContextCurrent(ALCcontext *context) { (void)context; return ALC_FALSE; }
static inline void alcDestroyContext(ALCcontext *context) { (void)context; }
static inline ALCboolean alcCloseDevice(ALCdevice *device) { (void)device; return ALC_FALSE; }

#ifdef __cplusplus
}
#endif

#endif
