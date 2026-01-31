#ifndef TYPES_H
#define TYPES_H

// 1. 여기서 직접 정의해버리면 stdint.h 필요 없습니다.
// (32비트 x86 아키텍처 기준)

typedef unsigned char      uint8_t;
typedef          char      int8_t;
typedef unsigned short     uint16_t;
typedef          short     int16_t;
typedef unsigned int       uint32_t;
typedef          int       int32_t;

typedef uint8_t            uchar;
typedef uint16_t           ushort;
typedef uint32_t           uint;

#endif