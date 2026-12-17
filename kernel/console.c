#include "console.h"
int strcmp(const char *s1, const char *s2) {
    
    while (*s1 != '\0' && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}
void cin(char *buffer, DWORD max_len) {
    char key = '\0'; 
    DWORD i = 0;    

    while (1) { 
        key = GetKey();

        if (key == '\0') {;
            continue;
        }

        
        if (key == '\n' || key == '\r') {
            printf("\n", 0xFFFFFF);
            break; 
        }

        
        if (key == '\b' || key == 127) { 
            if (i > 0) {
                --i;              
                buffer[i] = '\0';
                printf("\b", 0xFFFFFF);
            }
        } 
        
        else if (i < (max_len - 1)) {
            buffer[i] = key; 
            ++i;
            char str[2] = {key, '\0'};
            printf(str, 0xFFFFFF);
        }
    }

    buffer[i] = '\0'; 
}