#include "Post.h"

Post::Post() {}

Post::Post(string o, string t) {
    owner = o;
    text = t;
    likes = 0;
}