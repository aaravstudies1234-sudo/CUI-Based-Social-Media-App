#ifndef SOCIALMEDIA_H
#define SOCIALMEDIA_H

#include "User.h"
#include "Post.h"

class SocialMedia {
private:
    unordered_map<string, User> users;
    vector<Post> posts;
    string currentUser;

public:
    void loadData();
    void saveData();

    void registerUser();
    void login();
    void logout();

    void createPost();
    void viewFeed();
    void followUser();
    void searchUser();
    void notifications();
    void trendingPosts();

    void menu();
};

#endif