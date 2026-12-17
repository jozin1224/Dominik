#include "keyboard.h"

char kb_map[127] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' ', 0
};

char GetKey() {
        if ((inb(0x64) & 1) == 0) {
            return 0;
        }

        return kb_map[inb(0x60)];
}

int KeyboardConnected() {
    outb(0x60, 0xEE);
    if (0xEE != inb(0x64))
        return 0;
    return 1;
}

