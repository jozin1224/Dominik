#pragma once

#include "kernel.h"

#ifndef MAXUSERS
#define MAXUSERS 50
#endif

typedef struct {
    string username;
    string password;
    int level;
} User;
extern User AtualUser;
void LoginScreen();
void AddUser(string u, string p, int level);