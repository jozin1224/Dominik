#pragma once


#include "int.h"
#include "multiboot.h"
#include "video/font.h"
#include "video/text.h"
#include "Driver/alldrivers.h"
#include "userspace.h"
#include "console.h"
extern int index;
typedef enum {
    CRASH_UNSABLE,
    CRASH_ERROR,
    CRASH_FATAL_ERROR,
    CRASH_DANGEROUS,
    CRASH_KERNEL_PANIC,
} CRASH_LEVEL;
void draw_log(string Log);

void send_crash(CRASH_LEVEL level, string message, string fix);


