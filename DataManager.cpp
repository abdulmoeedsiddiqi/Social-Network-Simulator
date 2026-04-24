#include "DataManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>

using namespace std;


PostTreeNode* PostTree::insert(PostTreeNode* node, int postId, const Post& post) {
    if (!node) return new PostTreeNode(postId, post);

    if (postId < node->postId) {
        node->left = insert(node->left, postId, post);
    } else {
        node->right = insert(node->right, postId, post);
    }
    return node;
}

void PostTree::insert(int postId, const Post& post) {
    if (find(postId)) {
        cout << "Error: Duplicate post ID detected (" << postId << ")." << endl;
        return; 
    }
    root = insert(root, postId, post);
}
PostTreeNode* PostTree::find(PostTreeNode* node, int postId) {
    if (!node || node->postId == postId) return node;

    if (postId < node->postId) {
        return find(node->left, postId);
    }
    return find(node->right, postId);
}

Post* PostTree::find(int postId) {
    PostTreeNode* node = find(root, postId);
    return node ? &node->post : nullptr;
}
PostTreeNode* PostTree::remove(PostTreeNode* node, int postId) {
    if (!node) return nullptr;

    if (postId < node->postId) {
        node->left = remove(node->left, postId);
    } else if (postId > node->postId) {
        node->right = remove(node->right, postId);
    } else {
        if (!node->left) {
            PostTreeNode* temp = node->right;
            delete node;
            return temp;
        }
        if (!node->right) {
            PostTreeNode* temp = node->left;
            delete node;
            return temp;
        }
        PostTreeNode* temp = findMin(node->right);
        node->postId = temp->postId;
        node->post = temp->post;
        node->right = remove(node->right, temp->postId);
    }
    return node;
}

bool PostTree::remove(int postId) {
    if (!find(postId)) return false;
    root = remove(root, postId);
    return true;
}

PostTreeNode* PostTree::findMin(PostTreeNode* node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

void PostTree::inOrderTraversal(PostTreeNode* node, std::vector<Post>& posts) const {
    if (!node) return;
    inOrderTraversal(node->left, posts);
    posts.push_back(node->post);
    inOrderTraversal(node->right, posts);
}

vector<Post> PostTree::getPostsInOrder() const {
    std::vector<Post> posts;
    inOrderTraversal(root, posts);
    return posts;
}
void PostTree::clearTree(PostTreeNode* node) {
    if (!node) return;
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

vector<string> DataManager::searchProfiles(const string& query) {
    vector<string> searchResults;
    for (const auto& pair : userData) {
        const string& username = pair.first;
        const User& user = pair.second;
        if (username.find(query) != string::npos || user.getUsername().find(query) != string::npos) {
            searchResults.push_back(username);
        }
    }
    return searchResults;
}


vector<int> DataManager::getTrendingPosts(int topN) {
    vector<pair<int, int>> postLikes;

    vector<Post> allPosts = posts.getPostsInOrder(); 
    for (const Post& post : allPosts) {
        postLikes.push_back({post.getPostId(), post.getLikes()});
    }

    sort(postLikes.begin(), postLikes.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second > b.second;
    });

    vector<int> trendingPosts;
    for (int i = 0; i < topN && i < postLikes.size(); ++i) {
        trendingPosts.push_back(postLikes[i].first); 
    }

    return trendingPosts;
}

vector<string> DataManager::getUserPosts(const string& username) {
    vector<string> userPosts;

    vector<Post> allPosts = posts.getPostsInOrder(); 
    for (const Post& post : allPosts) {
        if (post.getUsername() == username) {  
            userPosts.push_back(post.getContent());  
        }
    }

    return userPosts;
}



bool DataManager::saveFriendsList() {
    ofstream outFile("C:/Users/CT/Desktop/dsa-project/friends_list.txt");
    if (!outFile.is_open()) {
        std::cerr << "Error: Unable to open friends list file for saving!" << std::endl;
        return false;
    }

    for (const auto& pair : userData) {
        const string& username = pair.first;
        const User& user = pair.second;

        outFile << username << ":";
        const list<string>& friends = user.getFriends();
        for (const string& friendName : friends) {
            outFile << friendName << ",";
        }
        outFile << "\n";
    }

    outFile.close();
    return true;
}

bool DataManager::loadFriendsList() {
    ifstream inFile("C:/Users/CT/Desktop/dsa-project/friends_list.txt");
    if (!inFile.is_open()) {
        std::cerr << "Error: Unable to open friends list file for loading!" << std::endl;
        return false;
    }

    string line;
    while (std::getline(inFile, line)) {
        size_t colonPos = line.find(":");
        if (colonPos == string::npos) continue;

        string username = line.substr(0, colonPos);
        string friendsStr = line.substr(colonPos + 1);

        if (userData.find(username) == userData.end()) continue;

        User& user = userData[username];

        size_t pos = 0;
        while ((pos = friendsStr.find(",")) != string::npos) {
            string friendName = friendsStr.substr(0, pos);
            user.addFriend(friendName);
            friendsStr.erase(0, pos + 1);
        }
    }

    inFile.close();
    return true;
}
bool DataManager::sendFriendRequest(const string& fromUser, const string& toUser) {
    if (userData.find(toUser) != userData.end() && fromUser != toUser) {
        userData[toUser].sendFriendRequest(fromUser);
        notifyNewFriendRequest(fromUser, toUser);
        return true;
    }
    return false;
}

bool DataManager::cancelFriendRequest(const string& fromUser, const string& toUser) {
    if (userData.find(toUser) != userData.end()) {
        userData[toUser].cancelFriendRequest(fromUser);
        return true;
    }
    return false;
}

bool DataManager::acceptFriendRequest(const string& fromUser, const string& toUser) {
    if (userData.find(toUser) != userData.end()) {
        userData[toUser].acceptFriendRequest(fromUser);
        userData[fromUser].addFriend(toUser);
        notifyAcceptedFriendRequest(fromUser, toUser); 
        return true;
    }
    return false;
}

void DataManager::displayFriends(const string& username){
    if (userData.find(username) != userData.end()) {
        const auto& friends = userData.at(username).getFriends();
        cout << "Friends of " << username << ":\n";
        for (const auto& friendName : friends) {
            cout << friendName << "\n";
        }
    } else {
        cout << "User not found.\n";
    }
}

bool DataManager::rejectFriendRequest(const string& fromUser, const string& toUser) {
    if (userData.find(toUser) != userData.end()) {
        userData[toUser].rejectFriendRequest(fromUser);
        return true;
    }
    return false;
}
vector<string> DataManager::getFriendRequests(const string& username) {
    return userData[username].getFriendRequests();
}
vector<string> DataManager::getNonFriends(const string& username) {
    vector<string> nonFriends;
    for (const auto& pair : userData) {  
        const auto& user = pair.second; 
        if (user.getUsername() != username && 
            !user.isFriend(username) && 
            !user.hasPendingRequest(username)) {
            nonFriends.push_back(user.getUsername());
        }
    }
    return nonFriends;
}

bool DataManager::loadUserData() {
    ifstream file("C:\\Users\\CT\\Desktop\\dsa-project\\users.txt");
    if (!file.is_open()) {
        cout << "Failed to open users.txt or file does not exist.\n";
        return false; 
    }

    string username, email, password;
    while (file >> username >> email >> password) {
        userData[username] = User(username, email, password);
    }

    file.close();
    // cout << "Loaded " << userData.size() << " users from file.\n";
    return true;
}

bool DataManager::saveUserData() {
    ofstream file("C:\\Users\\CT\\Desktop\\dsa-project\\users.txt", ios::trunc);
    if (!file.is_open()) {
        cout << "Failed to open users.txt for writing.\n";
        return false; 
    }
    for (auto it = userData.begin(); it != userData.end(); ++it) {
        file << it->second.getUsername() << " "
             << it->second.getEmail() << " "
             << it->second.getPassword() << "\n";
    }
    file.close();
    return true;
}

bool DataManager::registerUser(const string& username, const string& email, const string& password) {
    if (userData.find(username) != userData.end()) {
        cout << "Username already exists.\n";
        return false; 
    }

    userData[username] = User(username, email, password);
    cout << "Registration successful!\n";
    return true;
}

bool DataManager::loginUser(const string& username, const string& password) {
    auto it = userData.find(username);
    if (it != userData.end() && it->second.getPassword() == password) {
        cout << "Login successful! Welcome, " << username << ".\n";
        return true;
    }

    cout << "Invalid username or password.\n";
    return false;
}

int DataManager::createPost(const string& username, const string& content) {
    Post newPost(username, content, postIdCounter); 
    posts.insert(postIdCounter, newPost);
    return postIdCounter++;
}

bool DataManager::likePost(int postId) {
    Post* post = posts.find(postId);
    if (post) {
        post->addLike();
        return true;
    }
    return false;
}

bool DataManager::editPost(int postId, const string& newContent) {
    Post* post = posts.find(postId);
    if (post) {
        post->editContent(newContent);
        return true;
    }
    cout << "Error: Post ID " << postId << " not found." << endl;
    return false;
}
bool DataManager::deletePost(int postId) {
    if (posts.find(postId)) {
        return posts.remove(postId);
    }
    return false;
}

void DataManager::displayPosts(){

    vector<Post> postsInOrder = posts.getPostsInOrder(); 

    for (const Post& post : postsInOrder) { 
        cout << "User: " << post.getUsername() << "\n"; 
        cout << "Content: " << post.getContent() << "\n"; 
        cout << "Likes: " << post.getLikes() << "\n\n"; 
    }
}



PostTree& DataManager::getPosts() {
    return posts;
}

unordered_map<string, User>& DataManager::getUsers() {
    return userData;
}

bool DataManager::loadPostData() {
    ifstream file("C:/Users/CT/Desktop/dsa-project/posts.txt");
    if (!file.is_open()) {
        cout << "Failed to open posts.txt or file does not exist.\n";
        return false;
    }

    int postId;
    string username;
    int likes;
    string content;

    while (file >> postId >> username >> likes) {
        file.ignore();
        getline(file, content);
        if (!content.empty() && content[0] == '\"' && content.back() == '\"') {
            content = content.substr(1, content.size() - 2);
        }

        if (!posts.find(postId)) { 
            Post post(username, content, postId);
            for (int i = 0; i < likes; ++i) {
                post.addLike();
            }
            posts.insert(postId, post);
        } else {
            cout << "Skipping duplicate post with ID: " << postId << endl;
        }
    }

    file.close();
    return true;
}

bool DataManager::savePostData() {
    ofstream file("C:/Users/CT/Desktop/dsa-project/posts.txt", ios::out);
    if (!file.is_open()) {
        cout << "Failed to open posts.txt for writing.\n";
        return false;
    }

    vector<Post> postsInOrder = posts.getPostsInOrder();
    unordered_set<int> seenPostIds;

    for (const Post& post : postsInOrder) {
        if (seenPostIds.find(post.getPostId()) == seenPostIds.end()) {
            file << post.getPostId() << " "
                 << post.getUsername() << " "
                 << post.getLikes() << " \""
                 << post.getContent() << "\"\n";
            seenPostIds.insert(post.getPostId());
        } else {
            cout << "Skipping duplicate post with ID: " << post.getPostId() << endl;
        }
    }

    file.close();
    return true;
}



void DataManager::notifyNewFriendRequest(const string& fromUser, const string& toUser) {
    auto it = userData.find(toUser);
    if (it != userData.end()) {
        it->second.addNotification("You have a new friend request from " + fromUser);
    } else {
        cout << "User not found: " << toUser << endl;
    }
}



void DataManager::notifyAcceptedFriendRequest(const string& fromUser, const string& toUser) {
    if (userData.find(toUser) != userData.end()) {
       const string notification = fromUser + " has accepted your friend request.";
        userData[toUser].addNotification(notification);
    }
}

void DataManager::notifyPostLiked(int postId, const string& liker) {
    Post* post = posts.find(postId);
    
    if (post != nullptr) { 
        string username = post->getUsername(); 
        if (userData.find(username) != userData.end()) {
            stringstream ss;
            ss << liker << " liked your post: \"" << post->getContent() << "\".";
            userData[username].addNotification(ss.str());
        }
    }
}

unordered_map<string, User>& DataManager::getUserData() {
    return userData;
}


vector<pair<string, int>> DataManager::getFriendSuggestions(const string& username) {
    vector<pair<string, int>> suggestions;

    if (userData.find(username) == userData.end()) return suggestions;

    unordered_map<string, vector<string>> graph;
    for (const auto& pair : userData) {
graph[pair.first] = vector<string>(pair.second.getFriends().begin(), pair.second.getFriends().end());
    }

    const list<string>& userFriends = userData[username].getFriends();
    unordered_set<string> visited;
    unordered_set<string> userFriendSet(userFriends.begin(), userFriends.end());

    for (const string& friendName : userFriends) {
        vector<string> mutualConnections;
        dfs(friendName, graph, visited, mutualConnections);

        for (const string& potentialFriend : mutualConnections) {
            if (potentialFriend == username || userFriendSet.count(potentialFriend)) continue;

            int mutualCount = 0;
            for (const string& f : graph[potentialFriend]) {
                if (userFriendSet.count(f)) {
                    mutualCount++;
                }
            }

            if (mutualCount > 0) {
                suggestions.emplace_back(potentialFriend, mutualCount);
            }
        }
    }

    mergeSort(suggestions, 0, suggestions.size() - 1);

    return suggestions;
}

void DataManager::dfs(const string& username, const unordered_map<string, vector<string>>& graph, unordered_set<string>& visited, vector<string>& mutualConnections) {
    stack<string> toVisit;
    toVisit.push(username);

    while (!toVisit.empty()) {
        string current = toVisit.top();
        toVisit.pop();

        if (visited.count(current)) continue;

        visited.insert(current);
        mutualConnections.push_back(current);

        if (graph.find(current) != graph.end()) {
            for (const string& neighbor : graph.at(current)) {
                if (!visited.count(neighbor)) {
                    toVisit.push(neighbor);
                }
            }
        }
    }
}


void DataManager::mergeSort(vector<pair<string, int>>& suggestions, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(suggestions, left, mid);
    mergeSort(suggestions, mid + 1, right);
    merge(suggestions, left, mid, right);
}

void DataManager::merge(vector<pair<string, int>>& suggestions, int left, int mid, int right) {
    vector<pair<string, int>> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (suggestions[i].second >= suggestions[j].second) {
            temp[k++] = suggestions[i++];
        } else {
            temp[k++] = suggestions[j++];
        }
    }

    while (i <= mid) temp[k++] = suggestions[i++];
    while (j <= right) temp[k++] = suggestions[j++];

    for (int p = 0; p < temp.size(); ++p) {
        suggestions[left + p] = temp[p];
    }
}
