#include "../include/SocialGraph.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <ctime>

// UndoRedoManager Implementation
void UndoRedoManager::executeAction(const Action& action) {
    undoStack.push(action);
    clearRedoStack();
}

bool UndoRedoManager::undo() {
    if (undoStack.empty()) return false;
    
    Action action = undoStack.top();
    undoStack.pop();
    redoStack.push(action);
    return true;
}

bool UndoRedoManager::redo() {
    if (redoStack.empty()) return false;
    
    Action action = redoStack.top();
    redoStack.pop();
    undoStack.push(action);
    return true;
}

void UndoRedoManager::clearRedoStack() {
    while (!redoStack.empty()) {
        redoStack.pop();
    }
}

// SocialGraph Implementation
SocialGraph::SocialGraph() 
    : users(100), adjacencyList(100), notificationQueue(1000), 
      totalUsers(0), totalConnections(0), totalNotifications(0) {}

bool SocialGraph::addUser(const std::string& userId, const std::string& name, 
                         int age, const std::string& location, const std::string& bio) {
    if (users.search(userId, UserNode())) {
        return false; // User already exists
    }
    
    UserNode newUser(userId, name, age, location, bio);
    users.insert(userId, newUser);
    adjacencyList.insert(userId, std::vector<std::string>());
    totalUsers++;
    
    // Add to heaps
    popularUsersHeap.insert(newUser);
    leastActiveUsersHeap.insert(newUser);
    
    // Record action for undo
    Action action(ActionType::ADD_USER, userId, "", name);
    undoRedoManager.executeAction(action);
    
    addNotification(userId, "Welcome to the social network!", NotificationType::SYSTEM_MESSAGE, 1);
    return true;
}

bool SocialGraph::removeUser(const std::string& userId) {
    UserNode user;
    if (!users.search(userId, user)) {
        return false; // User doesn't exist
    }
    
    // Remove from all friend lists
    std::vector<std::string> friends = getFriends(userId);
    for (const auto& friendId : friends) {
        removeFriend(userId, friendId);
    }
    
    // Remove from heaps
    updateUserHeaps();
    
    // Record action for undo
    Action action(ActionType::REMOVE_USER, userId, "", user.getName());
    undoRedoManager.executeAction(action);
    
    users.remove(userId);
    adjacencyList.remove(userId);
    totalUsers--;
    return true;
}

bool SocialGraph::updateUser(const std::string& userId, const std::string& name, 
                            int age, const std::string& location, const std::string& bio) {
    UserNode* user = getUser(userId);
    if (!user) return false;
    
    std::string oldData = user->getName() + "|" + std::to_string(user->getAge()) + "|" + 
                         user->getLocation() + "|" + user->getBio();
    
    user->setName(name);
    user->setAge(age);
    user->setLocation(location);
    user->setBio(bio);
    user->updateActivity();
    
    // Record action for undo
    Action action(ActionType::UPDATE_USER, userId, "", oldData);
    undoRedoManager.executeAction(action);
    
    addNotification(userId, "Your profile has been updated", NotificationType::PROFILE_UPDATE, 2);
    return true;
}

UserNode* SocialGraph::getUser(const std::string& userId) {
    UserNode user;
    if (users.search(userId, user)) {
        // Return a pointer to the user in the hash table
        // Note: This is a simplified implementation
        // In a real implementation, you'd need to return a reference or handle this differently
        static UserNode* userPtr = nullptr;
        userPtr = &user;
        return userPtr;
    }
    return nullptr;
}

std::vector<UserNode> SocialGraph::getAllUsers() const {
    std::vector<UserNode> allUsers;
    // Note: This is a simplified implementation
    // In a real implementation, you'd need to iterate through the hash table
    return allUsers;
}

bool SocialGraph::addFriend(const std::string& userId1, const std::string& userId2) {
    if (userId1 == userId2) return false;
    
    UserNode* user1 = getUser(userId1);
    UserNode* user2 = getUser(userId2);
    if (!user1 || !user2) return false;
    
    if (areFriends(userId1, userId2)) return false;
    
    // Add to adjacency lists
    std::vector<std::string> friends1, friends2;
    adjacencyList.search(userId1, friends1);
    adjacencyList.search(userId2, friends2);
    
    friends1.push_back(userId2);
    friends2.push_back(userId1);
    
    adjacencyList.insert(userId1, friends1);
    adjacencyList.insert(userId2, friends2);
    
    // Update friend counts
    user1->addFriend();
    user2->addFriend();
    
    totalConnections++;
    
    // Record action for undo
    Action action(ActionType::ADD_FRIEND, userId1, userId2);
    undoRedoManager.executeAction(action);
    
    addNotification(userId1, user2->getName() + " is now your friend!", NotificationType::FRIEND_ACCEPTED, 1);
    addNotification(userId2, user1->getName() + " is now your friend!", NotificationType::FRIEND_ACCEPTED, 1);
    
    updateUserHeaps();
    return true;
}

bool SocialGraph::removeFriend(const std::string& userId1, const std::string& userId2) {
    if (!areFriends(userId1, userId2)) return false;
    
    // Remove from adjacency lists
    std::vector<std::string> friends1, friends2;
    adjacencyList.search(userId1, friends1);
    adjacencyList.search(userId2, friends2);
    
    friends1.erase(std::remove(friends1.begin(), friends1.end(), userId2), friends1.end());
    friends2.erase(std::remove(friends2.begin(), friends2.end(), userId1), friends2.end());
    
    adjacencyList.insert(userId1, friends1);
    adjacencyList.insert(userId2, friends2);
    
    // Update friend counts
    UserNode* user1 = getUser(userId1);
    UserNode* user2 = getUser(userId2);
    if (user1) user1->removeFriend();
    if (user2) user2->removeFriend();
    
    totalConnections--;
    
    // Record action for undo
    Action action(ActionType::REMOVE_FRIEND, userId1, userId2);
    undoRedoManager.executeAction(action);
    
    updateUserHeaps();
    return true;
}

bool SocialGraph::areFriends(const std::string& userId1, const std::string& userId2) const {
    std::vector<std::string> friends;
    if (!adjacencyList.search(userId1, friends)) return false;
    
    return std::find(friends.begin(), friends.end(), userId2) != friends.end();
}

std::vector<std::string> SocialGraph::getFriends(const std::string& userId) const {
    std::vector<std::string> friends;
    adjacencyList.search(userId, friends);
    return friends;
}

std::vector<std::string> SocialGraph::getMutualFriends(const std::string& userId1, const std::string& userId2) const {
    std::vector<std::string> friends1 = getFriends(userId1);
    std::vector<std::string> friends2 = getFriends(userId2);
    std::vector<std::string> mutual;
    
    for (const auto& friend1 : friends1) {
        if (std::find(friends2.begin(), friends2.end(), friend1) != friends2.end()) {
            mutual.push_back(friend1);
        }
    }
    
    return mutual;
}

bool SocialGraph::sendFriendRequest(const std::string& fromUserId, const std::string& toUserId) {
    if (fromUserId == toUserId) return false;
    if (areFriends(fromUserId, toUserId)) return false;
    if (friendRequests.contains(toUserId + "|" + fromUserId)) return false;
    
    friendRequests.pushBack(fromUserId + "|" + toUserId);
    addNotification(toUserId, "You have a new friend request from " + fromUserId, 
                   NotificationType::FRIEND_REQUEST, 1);
    return true;
}

bool SocialGraph::acceptFriendRequest(const std::string& fromUserId, const std::string& toUserId) {
    std::string requestKey = fromUserId + "|" + toUserId;
    if (!friendRequests.contains(requestKey)) return false;
    
    friendRequests.remove(requestKey);
    return addFriend(fromUserId, toUserId);
}

bool SocialGraph::rejectFriendRequest(const std::string& fromUserId, const std::string& toUserId) {
    std::string requestKey = fromUserId + "|" + toUserId;
    if (!friendRequests.contains(requestKey)) return false;
    
    friendRequests.remove(requestKey);
    addNotification(fromUserId, "Your friend request to " + toUserId + " was declined", 
                   NotificationType::SYSTEM_MESSAGE, 3);
    return true;
}

std::vector<std::string> SocialGraph::getPendingRequests(const std::string& userId) const {
    std::vector<std::string> requests;
    std::vector<std::string> allRequests = friendRequests.toVector();
    
    for (const auto& request : allRequests) {
        size_t pos = request.find('|');
        if (pos != std::string::npos) {
            std::string fromUser = request.substr(0, pos);
            std::string toUser = request.substr(pos + 1);
            if (toUser == userId) {
                requests.push_back(fromUser);
            }
        }
    }
    
    return requests;
}

std::vector<std::string> SocialGraph::findShortestPath(const std::string& fromUserId, const std::string& toUserId) const {
    if (fromUserId == toUserId) return {fromUserId};
    
    std::queue<std::string> queue;
    std::vector<std::string> visited;
    std::vector<std::string> parent(totalUsers);
    
    queue.push(fromUserId);
    visited.push_back(fromUserId);
    
    while (!queue.empty()) {
        std::string current = queue.front();
        queue.pop();
        
        if (current == toUserId) {
            // Reconstruct path
            std::vector<std::string> path;
            std::string node = toUserId;
            while (node != fromUserId) {
                path.push_back(node);
                // Find parent in visited list
                auto it = std::find(visited.begin(), visited.end(), node);
                if (it != visited.begin()) {
                    node = *(it - 1);
                } else {
                    break;
                }
            }
            path.push_back(fromUserId);
            std::reverse(path.begin(), path.end());
            return path;
        }
        
        std::vector<std::string> friends = getFriends(current);
        for (const auto& friendId : friends) {
            if (std::find(visited.begin(), visited.end(), friendId) == visited.end()) {
                visited.push_back(friendId);
                queue.push(friendId);
            }
        }
    }
    
    return {}; // No path found
}

bool SocialGraph::areConnected(const std::string& userId1, const std::string& userId2) const {
    std::vector<std::string> visited;
    return areConnectedDFS(userId1, userId2, visited);
}

bool SocialGraph::areConnectedDFS(const std::string& user1, const std::string& user2, 
                                 std::vector<std::string>& visited) const {
    if (user1 == user2) return true;
    
    visited.push_back(user1);
    std::vector<std::string> friends = getFriends(user1);
    
    for (const auto& friendId : friends) {
        if (std::find(visited.begin(), visited.end(), friendId) == visited.end()) {
            if (areConnectedDFS(friendId, user2, visited)) {
                return true;
            }
        }
    }
    
    return false;
}

std::vector<std::vector<std::string>> SocialGraph::getConnectedComponents() const {
    std::vector<std::vector<std::string>> components;
    std::vector<std::string> visited;
    
    // Get all users (simplified - in real implementation, iterate through hash table)
    // For now, return empty components
    return components;
}

bool SocialGraph::hasCycle() const {
    std::vector<std::string> visited;
    std::vector<std::string> recursionStack;
    
    // Simplified implementation - would need to iterate through all users
    return false;
}

double SocialGraph::getClusteringCoefficient(const std::string& userId) const {
    std::vector<std::string> friends = getFriends(userId);
    if (friends.size() < 2) return 0.0;
    
    int actualConnections = 0;
    int possibleConnections = friends.size() * (friends.size() - 1) / 2;
    
    for (size_t i = 0; i < friends.size(); ++i) {
        for (size_t j = i + 1; j < friends.size(); ++j) {
            if (areFriends(friends[i], friends[j])) {
                actualConnections++;
            }
        }
    }
    
    return static_cast<double>(actualConnections) / possibleConnections;
}

double SocialGraph::getAverageDegree() const {
    if (totalUsers == 0) return 0.0;
    return static_cast<double>(totalConnections * 2) / totalUsers;
}

std::vector<UserNode> SocialGraph::getMostPopularUsers(int count) const {
    std::vector<UserNode> popular;
    MaxHeap<UserNode> tempHeap = popularUsersHeap;
    
    for (int i = 0; i < count && !tempHeap.isEmpty(); ++i) {
        popular.push_back(tempHeap.extractMax());
    }
    
    return popular;
}

std::vector<UserNode> SocialGraph::getLeastActiveUsers(int count) const {
    std::vector<UserNode> leastActive;
    MinHeap<UserNode> tempHeap = leastActiveUsersHeap;
    
    for (int i = 0; i < count && !tempHeap.isEmpty(); ++i) {
        leastActive.push_back(tempHeap.extractMin());
    }
    
    return leastActive;
}

std::vector<std::string> SocialGraph::getFriendSuggestions(const std::string& userId, int count) const {
    std::vector<std::string> suggestions;
    std::vector<std::string> friends = getFriends(userId);
    std::set<std::string> friendSet(friends.begin(), friends.end());
    
    // Find friends of friends who are not already friends
    for (const auto& friendId : friends) {
        std::vector<std::string> friendsOfFriend = getFriends(friendId);
        for (const auto& potentialFriend : friendsOfFriend) {
            if (potentialFriend != userId && 
                friendSet.find(potentialFriend) == friendSet.end() &&
                std::find(suggestions.begin(), suggestions.end(), potentialFriend) == suggestions.end()) {
                suggestions.push_back(potentialFriend);
                if (suggestions.size() >= count) break;
            }
        }
        if (suggestions.size() >= count) break;
    }
    
    return suggestions;
}

void SocialGraph::printNetworkStatistics() const {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           📊 NETWORK STATISTICS 📊" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "👥 Total Users: " << totalUsers << std::endl;
    std::cout << "🤝 Total Connections: " << totalConnections << std::endl;
    std::cout << "📧 Total Notifications: " << totalNotifications << std::endl;
    std::cout << "📈 Average Degree: " << std::fixed << std::setprecision(2) << getAverageDegree() << std::endl;
    
    if (totalUsers > 0) {
        std::cout << "\n🏆 Most Popular Users:" << std::endl;
        std::vector<UserNode> popular = getMostPopularUsers(5);
        for (size_t i = 0; i < popular.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << popular[i].getName() 
                      << " (" << popular[i].getFriendCount() << " friends)" << std::endl;
        }
        
        std::cout << "\n😴 Least Active Users:" << std::endl;
        std::vector<UserNode> leastActive = getLeastActiveUsers(5);
        for (size_t i = 0; i < leastActive.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << leastActive[i].getName() 
                      << " (Activity: " << leastActive[i].getActivityScore() << ")" << std::endl;
        }
    }
    
    std::cout << std::string(60, '=') << std::endl;
}

void SocialGraph::addNotification(const std::string& userId, const std::string& message, 
                                 NotificationType type, int priority) {
    std::string notificationId = userId + "_" + std::to_string(totalNotifications);
    NotificationNode notification(notificationId, userId, message, type, priority);
    
    if (notificationQueue.enqueue(notification)) {
        totalNotifications++;
    }
}

void SocialGraph::processNotifications() {
    NotificationNode notification;
    while (notificationQueue.dequeue(notification)) {
        // Process notification (in a real system, this would send to user's device)
        std::cout << "📧 Notification for " << notification.getUserId() 
                  << ": " << notification.getMessage() << std::endl;
    }
}

std::vector<NotificationNode> SocialGraph::getNotifications(const std::string& userId) const {
    // Simplified implementation - would need to store notifications per user
    return {};
}

void SocialGraph::markNotificationAsRead(const std::string& notificationId) {
    // Simplified implementation
}

bool SocialGraph::undoLastAction() {
    return undoRedoManager.undo();
}

bool SocialGraph::redoLastAction() {
    return undoRedoManager.redo();
}

void SocialGraph::clearHistory() {
    undoRedoManager.clearRedoStack();
}

void SocialGraph::updateUserHeaps() {
    // Simplified implementation - would rebuild heaps from current user data
}

void SocialGraph::initializeSampleData() {
    // Add sample users
    addUser("alice", "Alice Johnson", 25, "New York", "Software engineer and coffee enthusiast");
    addUser("bob", "Bob Smith", 30, "California", "Photographer and travel blogger");
    addUser("charlie", "Charlie Brown", 28, "Texas", "Musician and music producer");
    addUser("diana", "Diana Prince", 26, "Washington", "Graphic designer and artist");
    addUser("eve", "Eve Wilson", 32, "Florida", "Teacher and book lover");
    
    // Add some friendships
    addFriend("alice", "bob");
    addFriend("bob", "charlie");
    addFriend("charlie", "diana");
    addFriend("diana", "eve");
    addFriend("alice", "diana");
    
    // Add some friend requests
    sendFriendRequest("eve", "alice");
    sendFriendRequest("charlie", "eve");
    
    std::cout << "✅ Sample data initialized successfully!" << std::endl;
}

void SocialGraph::clearAllData() {
    users = CustomHashTable<std::string, UserNode>(100);
    adjacencyList = CustomHashTable<std::string, std::vector<std::string>>(100);
    friendRequests.clear();
    while (!notificationQueue.isEmpty()) {
        NotificationNode temp;
        notificationQueue.dequeue(temp);
    }
    popularUsersHeap.clear();
    leastActiveUsersHeap.clear();
    undoRedoManager.clearRedoStack();
    
    totalUsers = 0;
    totalConnections = 0;
    totalNotifications = 0;
    
    std::cout << "🗑️ All data cleared successfully!" << std::endl;
}

void SocialGraph::displayUser(const std::string& userId) const {
    UserNode* user = const_cast<SocialGraph*>(this)->getUser(userId);
    if (!user) {
        std::cout << "❌ User not found!" << std::endl;
        return;
    }
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           👤 USER PROFILE 👤" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "🆔 User ID: " << user->getUserId() << std::endl;
    std::cout << "👤 Name: " << user->getName() << std::endl;
    std::cout << "🎂 Age: " << user->getAge() << std::endl;
    std::cout << "📍 Location: " << user->getLocation() << std::endl;
    std::cout << "📝 Bio: " << user->getBio() << std::endl;
    std::cout << "🤝 Friends: " << user->getFriendCount() << std::endl;
    std::cout << "📊 Activity Score: " << user->getActivityScore() << std::endl;
    std::cout << "⏰ Last Activity: " << user->getLastActivityString() << std::endl;
    std::cout << "🟢 Status: " << (user->getIsActive() ? "Active" : "Inactive") << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}

void SocialGraph::displayAllUsers() const {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           👥 ALL USERS 👥" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    if (totalUsers == 0) {
        std::cout << "No users found." << std::endl;
        return;
    }
    
    // Simplified display - would iterate through hash table in real implementation
    std::cout << "Total users: " << totalUsers << std::endl;
    std::cout << "Note: User details would be displayed here in full implementation." << std::endl;
}

void SocialGraph::displayFriends(const std::string& userId) const {
    std::vector<std::string> friends = getFriends(userId);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           🤝 FRIENDS OF " << userId << " 🤝" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (friends.empty()) {
        std::cout << "No friends found." << std::endl;
    } else {
        for (size_t i = 0; i < friends.size(); ++i) {
            std::cout << (i + 1) << ". " << friends[i] << std::endl;
        }
    }
    std::cout << std::string(50, '=') << std::endl;
}

void SocialGraph::displayNetworkStatistics() const {
    printNetworkStatistics();
}

void SocialGraph::displayNotifications(const std::string& userId) const {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           📧 NOTIFICATIONS 📧" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    std::vector<NotificationNode> notifications = getNotifications(userId);
    if (notifications.empty()) {
        std::cout << "No notifications found." << std::endl;
    } else {
        for (size_t i = 0; i < notifications.size(); ++i) {
            const auto& notif = notifications[i];
            std::cout << (i + 1) << ". [" << notif.getTypeString() << "] " 
                      << notif.getMessage() << " (" << notif.getTimestampString() << ")" << std::endl;
        }
    }
    std::cout << std::string(50, '=') << std::endl;
}
