# 🌐 ConnectSphere – Graph-Based Social Networking Platform

A feature-rich, high-performance console-based social media application implemented in **C++** using fundamental **Data Structures and Algorithms (DSA)**. This simulator replicates core functionalities of modern platforms—such as user authentication, post feeds, social graphing, friend recommendation systems, notifications, and profile searches—backed by custom-designed data representations.

---

## 🚀 Key Features

- **🔐 User Management & Auth**: Fully secure user registration and login system with runtime password validation and automated session management.
- **📝 Post Feed & Interaction**: Create, edit, and delete posts, as well as like other users' posts. Posts are indexed dynamically.
- **📈 Trending Feed**: Highlights top trending posts across the entire platform based on engagement (likes).
- **👥 Dynamic Social Graph**: Establish relationships by searching profiles, sending friend requests, accepting/rejecting requests, and managing your friend list.
- **💡 Mutual Friend Suggestions**: Smart matching algorithm suggests new friends based on mutual connections, sorted in descending order of compatibility.
- **🔔 Real-time Notifications**: Custom event-driven notification queue alert users about new interactions (likes, incoming requests, or acceptances).
- **💾 Disk Persistence**: Local serialization saves the state of users, posts, and friend relations across program restarts.

---

## 🛠️ Data Structures & Algorithms (DSA) Architecture

This simulator leverages custom and standard containers to optimize memory footprints and search performance:

| Feature / Component | Underlying DSA | Performance/Complexity | Rationale |
| :--- | :--- | :--- | :--- |
| **User Directory** | Hash Map (`std::unordered_map`) | $O(1)$ Average Lookup | Fast retrieval of user profiles by username. |
| **Post Database** | Binary Search Tree (BST) | $O(\log N)$ Avg Search/Insert | Efficiently maintains posts in order by unique IDs. Supports in-order traversal for chronological feeds. |
| **Friend list** | Doubly Linked List (`std::list`) | $O(1)$ Insertion/Deletion | Rapid modification of relationships without memory reallocation overhead. |
| **Friend Request Queue** | FIFO Queue (`std::queue`) | $O(1)$ Enqueue/Dequeue | Restricts access to processing requests in the chronological order they were received. |
| **Notification Engine** | Circular Queue (Dynamic Array) | $O(1)$ amortized push/pop | Custom `CustomQueue` implementation with auto-resizing ring-buffers to buffer user alerts. |
| **Mutual Connections** | Graph DFS (Stack-based) | $O(V + E)$ Traversal | Performs Depth-First Search on the social graph to locate non-adjacent secondary connections. |
| **Suggestion Sorting** | Merge Sort | $O(N \log N)$ Worst-case | Ranks suggestion candidates based on mutual friend count in descending order. |

---

## 📂 Project Directory Structure

```bash
📂 Social Network Simulator
├── 📄 main.cpp           # Terminal UI entry point, menu-driven loop & CLI router
├── 📄 DataManager.h      # Central business logic interface & PostTree definition
├── 📄 DataManager.cpp    # Serialization, social graphs, DFS recommendation & merge-sort logic
├── 📄 User.h             # Profile model mapping user details, friend lists & request queues
├── 📄 User.cpp           # Implements relationship acceptances and user actions
├── 📄 Post.h             # Light-weight post entity containing likes and contents
├── 📄 CustomQueue.h      # Custom circular queue definition for user alerts
├── 📄 CustomQueue.cpp    # Ring-buffer array management with auto-resizing
├── 📄 users.txt          # Serialized user accounts database
├── 📄 posts.txt          # Serialized post feeds database
└── 📄 friends_list.txt   # Serialized graph representation of friend relationships
```

---

## 🛠️ Compilation & Running

To build and run the application local to your machine, ensure you have a standard C++ compiler installed (e.g., `g++` with support for C++17).

### 1. Compile the Source Code
Open your command terminal and compile using:
```bash
g++ -std=c++17 main.cpp CustomQueue.cpp DataManager.cpp User.cpp -o SocialNetwork
```

### 2. Launch the Application
Run the compiled executable:
```bash
# Windows
.\SocialNetwork.exe

# macOS/Linux
./SocialNetwork
```

---

## 💾 Data Persistence Format

The project relies on clean file serialization structure:
- **`users.txt`**: Space-separated user records storing `[username] [email] [password]`.
- **`posts.txt`**: Standard formatting representing `[postId] [authorUsername] [likesCount] "[postContent]"`.
- **`friends_list.txt`**: Colon-separated format mapping user networks, e.g., `alice:bob,charlie,`.
