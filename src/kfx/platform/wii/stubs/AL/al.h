#ifndef KFX_WII_STUB_AL_H
#define KFX_WII_STUB_AL_H

typedef char ALchar;
typedef int ALenum;
typedef int ALint;
typedef int ALsizei;
typedef unsigned int ALuint;
typedef float ALfloat;
typedef void ALvoid;
typedef char ALboolean;

#define AL_FALSE 0
#define AL_TRUE 1
#define AL_NO_ERROR 0
#define AL_INVALID_NAME 1
#define AL_INVALID_ENUM 2
#define AL_INVALID_VALUE 3
#define AL_INVALID_OPERATION 4
#define AL_OUT_OF_MEMORY 5
#define AL_GAIN 0x100
#define AL_POSITION 0x101
#define AL_PITCH 0x102
#define AL_BUFFER 0x103
#define AL_LOOPING 0x104
#define AL_SOURCE_SPATIALIZE_SOFT 0x105
#define AL_SOURCE_STATE 0x106
#define AL_STOPPED 0x107
#define AL_PLAYING 0x108
#define AL_PAUSED 0x109
#define AL_FORMAT_MONO8 0x110
#define AL_FORMAT_MONO16 0x111
#define AL_FORMAT_STEREO8 0x112
#define AL_FORMAT_STEREO16 0x113
#define AL_VERSION 0x120
#define AL_VENDOR 0x121
#define AL_RENDERER 0x122
#define AL_DEBUG_OUTPUT_EXT 0x130
#define AL_DEBUG_TYPE_ERROR_EXT 0x131
#define AL_DEBUG_SEVERITY_HIGH_EXT 0x132

#ifdef __cplusplus
extern "C" {
#endif

static inline void alGenBuffers(ALsizei count, ALuint *buffers)
{
    for (ALsizei i = 0; buffers != 0 && i < count; ++i) buffers[i] = 0;
}
static inline void alDeleteBuffers(ALsizei count, const ALuint *buffers) { (void)count; (void)buffers; }
static inline void alBufferData(ALuint buffer, ALenum format, const ALvoid *data, ALsizei size, ALsizei frequency)
{ (void)buffer; (void)format; (void)data; (void)size; (void)frequency; }
static inline void alBufferi(ALuint buffer, ALenum param, ALint value)
{ (void)buffer; (void)param; (void)value; }
static inline ALenum alGetError(void) { return AL_NO_ERROR; }
static inline ALboolean alIsBuffer(ALuint buffer) { (void)buffer; return AL_FALSE; }
static inline void alGenSources(ALsizei count, ALuint *sources)
{
    for (ALsizei i = 0; sources != 0 && i < count; ++i) sources[i] = 0;
}
static inline void alDeleteSources(ALsizei count, const ALuint *sources) { (void)count; (void)sources; }
static inline void alSourcef(ALuint source, ALenum param, ALfloat value)
{ (void)source; (void)param; (void)value; }
static inline void alSource3f(ALuint source, ALenum param, ALfloat x, ALfloat y, ALfloat z)
{ (void)source; (void)param; (void)x; (void)y; (void)z; }
static inline void alSourcei(ALuint source, ALenum param, ALint value)
{ (void)source; (void)param; (void)value; }
static inline void alSourceStop(ALuint source) { (void)source; }
static inline void alSourcePlay(ALuint source) { (void)source; }
static inline void alGetSourcei(ALuint source, ALenum param, ALint *value)
{ (void)source; (void)param; if (value != 0) *value = AL_STOPPED; }
static inline void alListenerf(ALenum param, ALfloat value) { (void)param; (void)value; }
static inline const ALchar *alGetString(ALenum param) { (void)param; return ""; }
static inline ALboolean alIsExtensionPresent(const ALchar *name) { (void)name; return AL_FALSE; }
static inline void *alGetProcAddress(const ALchar *name) { (void)name; return 0; }
static inline void alEnable(ALenum capability) { (void)capability; }

#ifdef __cplusplus
}
#endif

#endif
