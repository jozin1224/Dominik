#include "kernel.h"
int index;
void draw_log(string Log) {
    printf("[ ", 0xFFFFFF);    
    printf("OK", 0x00FF00);
    printf(" ] ", 0xFFFFFF);
    printf(Log, 0xFFFFFF);
    
}

void send_crash(CRASH_LEVEL level, string message, string fix) {
    for (int x = 0; x >= fb_width; x++) {
        for (int y = 0; y >= fb_height; y++) {
            put_pixel(x, y, 0xFF0000);
        }   
    }
    printf("Opsss crashed\n", 0xFFFFFF);
    switch (level)
    {
    case CRASH_UNSABLE:
        printf("UNSABLE SYSTEM: the system NOT CRASHED a thing ocurred to make system unsable\n", 0xFFFFFF);
        break;
    case CRASH_ERROR:
        printf("ERROR: an error ocurred the system cannot run", 0xFFFFFF);
        break;
    case CRASH_FATAL_ERROR:
        printf("FATAL ERROR: an FATAL error ocurred the system cannot run", 0xFFFFFF);
        break;
    case CRASH_DANGEROUS:
        printf("DANGEROUS: the system crashed to avoid a unless system", 0xFFFFFF);
        break;  
    }

    // Why the kernel panic is not here?
    // if a kernel panic the kernel cant show a message for user, to know as a kernel panic the screen freeze
    // probaly in the future i put the kernel panic message in "multiboot.asm"
}

void kloop() {

}
void kmain(uint32_t magic, struct multiboot_info* mbi) {
    int index = 0;
    if (magic != 0x2BADB002) return;
 
    if (mbi->flags & (1 << 12)) {
        fb_addr   = (uint8_t*)(uintptr_t)mbi->framebuffer_addr;
        fb_pitch  = mbi->framebuffer_pitch;
        fb_width  = mbi->framebuffer_width;
        fb_height = mbi->framebuffer_height;
        fb_bpp    = mbi->framebuffer_bpp;

        // test all characters
    }
            draw_log(" ] 1234567890 !@#$%*()_+qwertyuiopasdfghjklçzxcvbnm,.;:/?][{}^`=+\\\n");
        draw_log("Kernel Load\n");
        AddUser("root", "root", 2);
        AddUser("user", "user", 0);
        AddUser("admin", "admin", 1);
        LoginScreen();
    kloop();
}
