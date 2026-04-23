#ifndef POST_H
#define POST_H

#include <bits/stdc++.h>
using namespace std;

class Post {
public:
    string owner;
    string text;
    int likes;

    Post();
    Post(string o, string t);
};

#endif