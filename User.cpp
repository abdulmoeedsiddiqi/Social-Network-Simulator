#include "User.h"
#include <iostream>
using namespace std;

User::User(const string& username, const string& email, const string& password)
    : username(username), email(email), password(password), notificationsObj(10) {}

string User::getUsername() const {
    return username;
}

void User::addNotification(const string& notification) {
    cout << "Adding notification: " << notification << endl;
    notificationsObj.enqueue(notification);
    cout << "Notification added successfully." << endl;
}


void User::showNotifications() {
    notificationsObj.display();
}

string User::getEmail() const {
    return email;
}

string User::getPassword() const {
    return password;
}

void User::setEmail(const string& newEmail) {
    email = newEmail;
}

void User::setPassword(const string& newPassword) {
    password = newPassword;
}

void User::addFriend(const string& friendUsername) {
    friends.push_back(friendUsername);
}

void User::removeFriend(const string& friendUsername) {
    friends.erase(remove(friends.begin(), friends.end(), friendUsername), friends.end());
}

void User::sendFriendRequest(const string& user) {
    pendingRequests.push(user); // Add friend request to queue
}

void User::cancelFriendRequest(const string& user) {
    // Queue does not support direct removal, so recreate the queue
    queue<string> updatedQueue;
    while (!pendingRequests.empty()) {
        string request = pendingRequests.front();
        pendingRequests.pop();
        if (request != user) {
            updatedQueue.push(request);
        }
    }
    pendingRequests = updatedQueue;
}

void User::acceptFriendRequest(const string& user) {
    if (!pendingRequests.empty() && pendingRequests.front() == user) {
        friends.push_back(user);       // Add friend to doubly linked list
        pendingRequests.pop();         // Remove request from queue
    }
}

void User::rejectFriendRequest(const string& user) {
    cancelFriendRequest(user);         // Reuse cancel logic
}

list<string>& User::getFriends() {
    return friends;                    // Return list of friends
}

queue<string>& User::getPendingRequests() {
    return pendingRequests;            // Return queue of pending requests
}

vector<string> User::getFriendRequests() const {
    vector<string> requests;
    queue<string> tempQueue = pendingRequests;
    while (!tempQueue.empty()) {
        requests.push_back(tempQueue.front());
        tempQueue.pop();
    }
    return requests;                   // Convert queue to vector
}

bool User::isFriend(const string& username) const {
    return find(friends.begin(), friends.end(), username) != friends.end();
}

bool User::hasPendingRequest(const string& username) const {
    queue<string> tempQueue = pendingRequests;
    while (!tempQueue.empty()) {
        if (tempQueue.front() == username) {
            return true;
        }
        tempQueue.pop();
    }
    return false;
}