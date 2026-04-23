#ifndef USER_H
#define USER_H

#include <bits/stdc++.h>
using namespace std;

class User {
public:
    string username;
    string password;
    vector<string> following;
    queue<string> notifications;

    User();
    User(string u, string p);
};

#endif