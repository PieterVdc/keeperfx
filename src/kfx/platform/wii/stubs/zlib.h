#ifndef KFX_WII_STUB_ZLIB_H
#define KFX_WII_STUB_ZLIB_H

#include <stddef.h>

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned long uLongf;

#define Z_OK 0
#define Z_STREAM_ERROR (-2)
#define Z_DEFAULT_COMPRESSION (-1)
#define Z_BEST_SPEED 1
#define Z_NULL 0

static inline uLong compressBound(uLong source_len)
{
    return source_len <= (~(uLong)0 - 16) ? source_len + 16 : source_len;
}

static inline int compress2(Bytef *dest, uLongf *dest_len, const Bytef *source, uLong source_len, int level)
{
    (void)dest;
    (void)source;
    (void)source_len;
    (void)level;
    if (dest_len != 0) *dest_len = 0;
    return Z_STREAM_ERROR;
}

static inline int compress(Bytef *dest, uLongf *dest_len, const Bytef *source, uLong source_len)
{
    return compress2(dest, dest_len, source, source_len, Z_DEFAULT_COMPRESSION);
}

static inline int uncompress(Bytef *dest, uLongf *dest_len, const Bytef *source, uLong source_len)
{
    (void)dest;
    (void)source;
    (void)source_len;
    if (dest_len != 0) *dest_len = 0;
    return Z_STREAM_ERROR;
}

static inline uLong crc32(uLong crc, const Bytef *data, uInt len)
{
    crc ^= 0xffffffffUL;
    for (uInt i = 0; data != 0 && i < len; ++i) {
        crc ^= data[i];
        for (unsigned bit = 0; bit < 8; ++bit) {
            const uLong mask = (uLong)-(long)(crc & 1UL);
            crc = (crc >> 1) ^ (0xedb88320UL & mask);
        }
    }
    return crc ^ 0xffffffffUL;
}

#endif
