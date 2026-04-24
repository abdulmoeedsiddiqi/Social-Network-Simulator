#ifndef USER_H
#define USER_H
#include <string>
#include <list>
#include <queue>
#include <algorithm>
#include "CustomQueue.h"

using namespace std;

class User {
private:
    string username;
    string email;
    string password;
    list<string> friends;              
    queue<string> pendingRequests;  
    CustomQueue notificationsObj;


public:

const list<string>& getFriends() const {
        return friends;
    }
    User() = default;
    User(const string& username, const string& email, const string& password);

    string getUsername() const;
    string getEmail() const;
    string getPassword() const;
    void addNotification(const string& notification);
    void showNotifications();

    void setEmail(const string& newEmail);
    void setPassword(const string& newPassword);

    void addFriend(const string& friendUsername);
    void removeFriend(const string& friendUsername);
    
    void sendFriendRequest(const string& user);
    void cancelFriendRequest(const string& user);
    void acceptFriendRequest(const string& user);
    void rejectFriendRequest(const string& user);

    list<string>& getFriends();
    queue<string>& getPendingRequests();

    vector<string> getFriendRequests() const;
    bool isFriend(const string& username) const; 
    bool hasPendingRequest(const string& username) const;
};

#endif
