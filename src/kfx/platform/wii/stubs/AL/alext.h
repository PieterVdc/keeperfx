#ifndef KFX_WII_STUB_ALEXT_H
#define KFX_WII_STUB_ALEXT_H

#include "alc.h"

#define AL_FORMAT_MONO_MSADPCM_SOFT 0x300
#define AL_FORMAT_STEREO_MSADPCM_SOFT 0x301
#define AL_UNPACK_BLOCK_ALIGNMENT_SOFT 0x302

#define ALC_APIENTRY
#define AL_APIENTRY

typedef ALCdevice *(*LPALCLOOPBACKOPENDEVICESOFT)(const ALCchar *name);
typedef void (*LPALCRENDERSAMPLESSOFT)(ALCdevice *device, ALCvoid *buffer, ALCsizei samples);
typedef ALCboolean (*PFNALCSETTHREADCONTEXTPROC)(ALCcontext *context);

#endif
