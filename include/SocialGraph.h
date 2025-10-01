#ifndef SOCIALGRAPH_H
#define SOCIALGRAPH_H

#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <memory>
#include "data_structures/CustomHashTable.h"
#include "data_structures/CircularQueue.h"
#include "data_structures/MinHeap.h"
#include "data_structures/MaxHeap.h"
#include "data_structures/DoublyLinkedList.h"
#include "data_structures/MemoryPool.h"
#include "nodes/UserNode.h"
#include "nodes/FriendNode.h"
#include "nodes/NotificationNode.h"

/**
 * @brief Action types for undo/redo functionality
 */
enum class ActionType {
    ADD_USER,
    REMOVE_USER,
    ADD_FRIEND,
    REMOVE_FRIEND,
    UPDATE_USER
};

/**
 * @brief Action structure for undo/redo
 */
struct Action {
    ActionType type;
    std::string userId1;
    std::string userId2;
    std::string data; // Additional data for the action
    time_t timestamp;
    
    Action(ActionType t, const std::string& id1, const std::string& id2 = "", const std::string& d = "")
        : type(t), userId1(id1), userId2(id2), data(d), timestamp(time(nullptr)) {}
};

/**
 * @brief Undo/Redo Manager for user actions
 */
class UndoRedoManager {
private:
    std::stack<Action> undoStack;
    std::stack<Action> redoStack;
    
public:
    void executeAction(const Action& action);
    bool undo();
    bool redo();
    void clearRedoStack();
    bool canUndo() const { return !undoStack.empty(); }
    bool canRedo() const { return !redoStack.empty(); }
    size_t getUndoCount() const { return undoStack.size(); }
    size_t getRedoCount() const { return redoStack.size(); }
};

/**
 * @brief Main Social Graph class implementing all data structures
 */
class SocialGraph {
private:
    // Core data structures
    CustomHashTable<std::string, UserNode> users;
    CustomHashTable<std::string, std::vector<std::string>> adjacencyList; // Friend connections
    DoublyLinkedList<std::string> friendRequests; // Pending friend requests
    CircularQueue<NotificationNode> notificationQueue;
    MaxHeap<UserNode> popularUsersHeap;
    MinHeap<UserNode> leastActiveUsersHeap;
    UndoRedoManager undoRedoManager;
    
    // Statistics
    size_t totalUsers;
    size_t totalConnections;
    size_t totalNotifications;
    
    // Helper methods
    void updateUserHeaps();
    void addNotification(const std::string& userId, const std::string& message, 
                        NotificationType type, int priority = 2);
    bool areConnectedDFS(const std::string& user1, const std::string& user2, 
                        std::vector<std::string>& visited) const;
    void findConnectedComponentsDFS(const std::string& userId, 
                                   std::vector<std::string>& component, 
                                   std::vector<std::string>& visited) const;
    bool hasCycleDFS(const std::string& userId, const std::string& parent, 
                    std::vector<std::string>& visited, 
                    std::vector<std::string>& recursionStack) const;
    
public:
    /**
     * @brief Default constructor
     */
    SocialGraph();
    
    /**
     * @brief Destructor
     */
    ~SocialGraph() = default;
    
    // User Management
    bool addUser(const std::string& userId, const std::string& name, 
                 int age, const std::string& location, const std::string& bio);
    bool removeUser(const std::string& userId);
    bool updateUser(const std::string& userId, const std::string& name, 
                    int age, const std::string& location, const std::string& bio);
    UserNode* getUser(const std::string& userId);
    std::vector<UserNode> getAllUsers() const;
    
    // Friend Management
    bool addFriend(const std::string& userId1, const std::string& userId2);
    bool removeFriend(const std::string& userId1, const std::string& userId2);
    bool areFriends(const std::string& userId1, const std::string& userId2) const;
    std::vector<std::string> getFriends(const std::string& userId) const;
    std::vector<std::string> getMutualFriends(const std::string& userId1, const std::string& userId2) const;
    
    // Friend Requests
    bool sendFriendRequest(const std::string& fromUserId, const std::string& toUserId);
    bool acceptFriendRequest(const std::string& fromUserId, const std::string& toUserId);
    bool rejectFriendRequest(const std::string& fromUserId, const std::string& toUserId);
    std::vector<std::string> getPendingRequests(const std::string& userId) const;
    
    // Graph Algorithms
    std::vector<std::string> findShortestPath(const std::string& fromUserId, const std::string& toUserId) const;
    bool areConnected(const std::string& userId1, const std::string& userId2) const;
    std::vector<std::vector<std::string>> getConnectedComponents() const;
    bool hasCycle() const;
    double getClusteringCoefficient(const std::string& userId) const;
    double getAverageDegree() const;
    
    // Analytics
    std::vector<UserNode> getMostPopularUsers(int count = 10) const;
    std::vector<UserNode> getLeastActiveUsers(int count = 10) const;
    std::vector<std::string> getFriendSuggestions(const std::string& userId, int count = 5) const;
    void printNetworkStatistics() const;
    
    // Notifications
    void processNotifications();
    std::vector<NotificationNode> getNotifications(const std::string& userId) const;
    void markNotificationAsRead(const std::string& notificationId);
    
    // Undo/Redo
    bool undoLastAction();
    bool redoLastAction();
    void clearHistory();
    
    // Utility
    void initializeSampleData();
    void clearAllData();
    size_t getUserCount() const { return totalUsers; }
    size_t getConnectionCount() const { return totalConnections; }
    size_t getNotificationCount() const { return totalNotifications; }
    
    // Display methods
    void displayUser(const std::string& userId) const;
    void displayAllUsers() const;
    void displayFriends(const std::string& userId) const;
    void displayNetworkStatistics() const;
    void displayNotifications(const std::string& userId) const;
};

#endif // SOCIALGRAPH_H
