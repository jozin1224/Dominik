#pragma once

// Tipos inteiros com sinal (signed)
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long long          int64_t;

// Tipos inteiros sem sinal (unsigned)
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;

typedef const char*        string;
typedef uint32_t           DWORD;
typedef uint64_t           QWORD;
typedef unsigned int uintptr_t;

#ifdef __cplusplus
    #define NULL 0
#else
    #define NULL ((void*)0)
#endif
