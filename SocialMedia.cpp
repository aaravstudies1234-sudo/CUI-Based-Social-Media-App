#include "SocialMedia.h"
#include <fstream>

void SocialMedia::registerUser() {
    string u,p;
    cout<<"Username: ";
    cin>>u;
    cout<<"Password: ";
    cin>>p;

    if(users.count(u)) {
        cout<<"User already exists\n";
        return;
    }

    users[u] = User(u,p);
    cout<<"Registered Successfully\n";
}

void SocialMedia::login() {
    string u,p;
    cout<<"Username: ";
    cin>>u;
    cout<<"Password: ";
    cin>>p;

    if(users.count(u) && users[u].password == p) {
        currentUser = u;
        cout<<"Login Successful\n";
    } else {
        cout<<"Invalid Credentials\n";
    }
}

void SocialMedia::logout() {
    currentUser = "";
}

void SocialMedia::createPost() {
    if(currentUser=="") return;

    cin.ignore();
    string txt;
    cout<<"Write Post: ";
    getline(cin, txt);

    posts.push_back(Post(currentUser, txt));
}

void SocialMedia::viewFeed() {
    for(auto &p : posts) {
        for(string f : users[currentUser].following) {
            if(p.owner == f) {
                cout<<"\n@"<<p.owner<<": "<<p.text;
                cout<<"  Likes: "<<p.likes<<"\n";
            }
        }
    }
}

void SocialMedia::followUser() {
    string target;
    cout<<"Follow username: ";
    cin>>target;

    if(users.count(target)) {
        users[currentUser].following.push_back(target);
        users[target].notifications.push(currentUser + " followed you");
    }
}

void SocialMedia::searchUser() {
    string name;
    cout<<"Search username: ";
    cin>>name;

    if(users.count(name))
        cout<<"User Found\n";
    else
        cout<<"Not Found\n";
}

void SocialMedia::notifications() {
    auto &q = users[currentUser].notifications;

    while(!q.empty()) {
        cout<<q.front()<<endl;
        q.pop();
    }
}

void SocialMedia::trendingPosts() {
    priority_queue<pair<int,string>> pq;

    for(auto &p : posts)
        pq.push({p.likes, p.owner + ": " + p.text});

    while(!pq.empty()) {
        cout<<pq.top().second<<" Likes:"<<pq.top().first<<endl;
        pq.pop();
    }
}

void SocialMedia::saveData() {
    ofstream file("users.txt");

    for(auto x : users)
        file<<x.second.username<<" "<<x.second.password<<endl;
}

void SocialMedia::loadData() {
    ifstream file("users.txt");

    string u,p;
    while(file>>u>>p)
        users[u] = User(u,p);
}

void SocialMedia::menu() {
    int ch;

    while(true) {
        cout<<"\n1 Register";
        cout<<"\n2 Login";
        cout<<"\n3 Post";
        cout<<"\n4 Feed";
        cout<<"\n5 Follow";
        cout<<"\n6 Search";
        cout<<"\n7 Notifications";
        cout<<"\n8 Trending";
        cout<<"\n9 Save & Exit\n";

        cin>>ch;

        switch(ch) {
            case 1: registerUser(); break;
            case 2: login(); break;
            case 3: createPost(); break;
            case 4: viewFeed(); break;
            case 5: followUser(); break;
            case 6: searchUser(); break;
            case 7: notifications(); break;
            case 8: trendingPosts(); break;
            case 9: saveData(); return;
        }
    }
}