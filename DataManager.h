#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include "User.h"
#include "Post.h"

struct PostTreeNode {
    int postId;
    Post post;
    PostTreeNode* left;
    PostTreeNode* right;

    PostTreeNode(int id, const Post& p) : postId(id), post(p), left(nullptr), right(nullptr) {
    if (post.getPostId() != id) {
        throw runtime_error("Post ID mismatch with Tree Node ID!");
    }
}
};
class PostTree {
private:
    PostTreeNode* root;
   
    PostTreeNode* insert(PostTreeNode* node, int postId, const Post& post);
    PostTreeNode* find(PostTreeNode* node, int postId);
    PostTreeNode* remove(PostTreeNode* node, int postId);
    PostTreeNode* findMin(PostTreeNode* node);
    void inOrderTraversal(PostTreeNode* node, std::vector<Post>& posts) const;
    void clearTree(PostTreeNode* node);

public:
    PostTree() : root(nullptr) {}
    ~PostTree() { clearTree(root); }

    void insert(int postId, const Post& post);

    Post* find(int postId);
    bool remove(int postId);
    std::vector<Post> getPostsInOrder() const;
    //  void clearTree(PostTreeNode* node);
};

class DataManager {
private:
    unordered_map<string, User> userData;
    PostTree posts;
    int postIdCounter = 0;
    void dfs(const string& username, const unordered_map<string, vector<string>>& graph,
     unordered_set<string>& visited, vector<string>& mutualConnections);
    void mergeSort(vector<pair<string, int>>& suggestions, int left, int right);
    void merge(vector<pair<string, int>>& suggestions, int left, int mid, int right);
public:
    bool loadUserData();
    unordered_map<string, User>& getUserData();

        vector<int> getTrendingPosts(int topN);


    bool saveUserData();
    bool savePostData();
    bool loadPostData();

    bool saveFriendsList();
    bool loadFriendsList();

    bool registerUser(const string& username, const string& email, const string& password);
    bool loginUser(const string& username, const string& password);
    int createPost(const string& username, const string& content);
    bool likePost(int postId);
    bool editPost(int postId, const string& newContent);
    bool deletePost(int postId);
    void displayPosts();

    bool sendFriendRequest(const string& fromUser, const string& toUser);
    bool cancelFriendRequest(const string& fromUser, const string& toUser);
    bool acceptFriendRequest(const string& fromUser, const string& toUser);
    bool rejectFriendRequest(const string& fromUser, const string& toUser);
    // void displayFriends(const string& username) const;
    void displayFriends(const string& username);
    vector<string> getNonFriends(const string& username);
    vector<string> getFriendRequests(const string& username);
    void notifyNewFriendRequest(const string& fromUser, const string& toUser);
void notifyAcceptedFriendRequest(const string& fromUser, const string& toUser);
void notifyPostLiked(int postId, const string& liker);
vector<pair<string, int>> getFriendSuggestions(const string& username);
vector<string> searchProfiles(const string& query);
vector<string> getUserPosts(const string& username);
    PostTree& getPosts();
    unordered_map<string, User>& getUsers();
};

#endif
