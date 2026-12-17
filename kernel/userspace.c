#include "userspace.h"

#ifndef MAXUSERS
#define MAXUSERS 50
#endif

User AtualUser;
User UserIndex[MAXUSERS];

void LoginScreen() {
    while(1) {
        char pbuffer[100];
        char ubuffer[100];
        printf("\nUsername: ", 0xFFFFFF);
        cin(ubuffer, 100);

        printf("\nPassword: ", 0xFFFFFF);
        cin(pbuffer, 100);
        for (int i = 0; i < MAXUSERS; ++i) {
            if ((strcmp(ubuffer, UserIndex[i].username) == 0) && (strcmp(pbuffer, UserIndex[i].password) == 0)) {
                return;
            }

        }
        printf("Falied", 0xFFAAAA);
    }
}

void AddUser(string u, string p, int level) {

    User i;
    i.level = level;
    i.password = p;
    i.username = u;
    UserIndex[index] = i;
    index++;
}