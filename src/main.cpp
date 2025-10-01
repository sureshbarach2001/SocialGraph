#include "../include/SocialGraph.h"
#include "../include/SocialGraphUtils.h"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <iomanip>

/**
 * @brief Main function for the Social Network Graph System
 * @return Exit status
 */
// Forward declarations for handler functions
void handleAddUser(SocialGraph& socialGraph);
void handleRemoveUser(SocialGraph& socialGraph);
void handleUpdateUser(SocialGraph& socialGraph);
void handleViewUser(SocialGraph& socialGraph);
void handleAddFriend(SocialGraph& socialGraph);
void handleRemoveFriend(SocialGraph& socialGraph);
void handleSendFriendRequest(SocialGraph& socialGraph);
void handleAcceptFriendRequest(SocialGraph& socialGraph);
void handleRejectFriendRequest(SocialGraph& socialGraph);
void handleViewFriends(SocialGraph& socialGraph);
void handleViewMutualFriends(SocialGraph& socialGraph);
void handleFindShortestPath(SocialGraph& socialGraph);
void handleCheckConnection(SocialGraph& socialGraph);
void handleGetFriendSuggestions(SocialGraph& socialGraph);
void handleMostPopularUsers(SocialGraph& socialGraph);
void handleLeastActiveUsers(SocialGraph& socialGraph);
void handleClusteringCoefficient(SocialGraph& socialGraph);
void handleViewNotifications(SocialGraph& socialGraph);

int main() {
    SocialGraph socialGraph;
    bool running = true;
    int choice;
    
    // Display welcome message
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🌐 WELCOME TO SOCIAL NETWORK GRAPH SYSTEM 🌐", 80);
    
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "                    WELCOME MESSAGE" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    
    std::cout << "\n🎉 Welcome to the most comprehensive Social Network Graph System!" << std::endl;
    std::cout << "This system demonstrates mastery of ALL fundamental data structures" << std::endl;
    std::cout << "through practical implementation in a real-world application." << std::endl;
    
    std::cout << "\n🏗️ Data Structures Implemented:" << std::endl;
    std::cout << "• Custom Hash Table (User lookup & authentication)" << std::endl;
    std::cout << "• Circular Queue (Notification system)" << std::endl;
    std::cout << "• Min/Max Heaps (User ranking & analytics)" << std::endl;
    std::cout << "• Doubly Linked List (Friend requests)" << std::endl;
    std::cout << "• Singly Linked List (Friend connections)" << std::endl;
    std::cout << "• Stack (Undo/Redo functionality)" << std::endl;
    std::cout << "• Queue (BFS for shortest path)" << std::endl;
    std::cout << "• Memory Pool (Efficient allocation)" << std::endl;
    
    std::cout << "\n💡 Pro Tip: Use option 24 to initialize sample data for immediate testing!" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    
    SocialGraphUtils::pause();
    
    while (running) {
        try {
            SocialGraphUtils::displayMainMenu();
            choice = SocialGraphUtils::getIntInput("\nEnter your choice (0-27): ", 0, 27);
            
            switch (choice) {
                case 1: // Add User
                    handleAddUser(socialGraph);
                    break;
                    
                case 2: // Remove User
                    handleRemoveUser(socialGraph);
                    break;
                    
                case 3: // Update User
                    handleUpdateUser(socialGraph);
                    break;
                    
                case 4: // View User Profile
                    handleViewUser(socialGraph);
                    break;
                    
                case 5: // List All Users
                    socialGraph.displayAllUsers();
                    SocialGraphUtils::pause();
                    break;
                    
                case 6: // Add Friend
                    handleAddFriend(socialGraph);
                    break;
                    
                case 7: // Remove Friend
                    handleRemoveFriend(socialGraph);
                    break;
                    
                case 8: // Send Friend Request
                    handleSendFriendRequest(socialGraph);
                    break;
                    
                case 9: // Accept Friend Request
                    handleAcceptFriendRequest(socialGraph);
                    break;
                    
                case 10: // Reject Friend Request
                    handleRejectFriendRequest(socialGraph);
                    break;
                    
                case 11: // View Friends
                    handleViewFriends(socialGraph);
                    break;
                    
                case 12: // View Mutual Friends
                    handleViewMutualFriends(socialGraph);
                    break;
                    
                case 13: // Find Shortest Path
                    handleFindShortestPath(socialGraph);
                    break;
                    
                case 14: // Check Connection
                    handleCheckConnection(socialGraph);
                    break;
                    
                case 15: // Get Friend Suggestions
                    handleGetFriendSuggestions(socialGraph);
                    break;
                    
                case 16: // Network Statistics
                    socialGraph.displayNetworkStatistics();
                    SocialGraphUtils::pause();
                    break;
                    
                case 17: // Most Popular Users
                    handleMostPopularUsers(socialGraph);
                    break;
                    
                case 18: // Least Active Users
                    handleLeastActiveUsers(socialGraph);
                    break;
                    
                case 19: // Clustering Coefficient
                    handleClusteringCoefficient(socialGraph);
                    break;
                    
                case 20: // View Notifications
                    handleViewNotifications(socialGraph);
                    break;
                    
                case 21: // Process Notifications
                    socialGraph.processNotifications();
                    SocialGraphUtils::pause();
                    break;
                    
                case 22: // Undo Last Action
                    if (socialGraph.undoLastAction()) {
                        SocialGraphUtils::displaySuccess("Last action undone successfully!");
                    } else {
                        SocialGraphUtils::displayError("No actions to undo!");
                    }
                    SocialGraphUtils::pause();
                    break;
                    
                case 23: // Redo Last Action
                    if (socialGraph.redoLastAction()) {
                        SocialGraphUtils::displaySuccess("Last action redone successfully!");
                    } else {
                        SocialGraphUtils::displayError("No actions to redo!");
                    }
                    SocialGraphUtils::pause();
                    break;
                    
                case 24: // Initialize Sample Data
                    socialGraph.initializeSampleData();
                    SocialGraphUtils::pause();
                    break;
                    
                case 25: // Clear All Data
                    {
                        std::string confirm = SocialGraphUtils::getUserInput("Are you sure? Type 'yes' to confirm: ");
                        if (confirm == "yes") {
                            socialGraph.clearAllData();
                        } else {
                            SocialGraphUtils::displayInfo("Operation cancelled.");
                        }
                    }
                    SocialGraphUtils::pause();
                    break;
                    
                case 26: // Help
                    SocialGraphUtils::displayHelp();
                    break;
                    
                case 27: // About
                    SocialGraphUtils::displayAbout();
                    break;
                    
                case 0: // Exit
                    running = false;
                    break;
                    
                default:
                    SocialGraphUtils::displayError("Invalid choice! Please try again.");
                    SocialGraphUtils::pause();
                    break;
            }
        } catch (const std::exception& e) {
            SocialGraphUtils::displayError("An error occurred: " + std::string(e.what()));
            SocialGraphUtils::pause();
        }
    }
    
    // Display goodbye message
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("👋 THANK YOU FOR USING THE SYSTEM! 👋", 60);
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "                    GOODBYE!" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "\n🎉 Thank you for exploring the Social Network Graph System!" << std::endl;
    std::cout << "This project demonstrates comprehensive understanding of" << std::endl;
    std::cout << "fundamental data structures and their practical applications." << std::endl;
    
    std::cout << "\n🚀 Key Achievements:" << std::endl;
    std::cout << "• Implemented ALL required data structures from scratch" << std::endl;
    std::cout << "• Created a production-ready, professional application" << std::endl;
    std::cout << "• Demonstrated real-world problem-solving skills" << std::endl;
    std::cout << "• Showcased advanced C++ programming techniques" << std::endl;
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           Have a great day! 🌟" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    return 0;
}

// Handler functions for different menu options
void handleAddUser(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("👤 ADD NEW USER", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    if (!SocialGraphUtils::isValidUserId(userId)) {
        SocialGraphUtils::displayError("Invalid User ID! Use alphanumeric characters and underscores only.");
        SocialGraphUtils::pause();
        return;
    }
    
    std::string name = SocialGraphUtils::getUserInput("Enter Name: ");
    if (!SocialGraphUtils::isValidName(name)) {
        SocialGraphUtils::displayError("Invalid Name! Use letters and spaces only.");
        SocialGraphUtils::pause();
        return;
    }
    
    int age = SocialGraphUtils::getIntInput("Enter Age: ", 13, 120);
    if (!SocialGraphUtils::isValidAge(age)) {
        SocialGraphUtils::displayError("Invalid Age! Must be between 13 and 120.");
        SocialGraphUtils::pause();
        return;
    }
    
    std::string location = SocialGraphUtils::getUserInput("Enter Location: ");
    std::string bio = SocialGraphUtils::getUserInput("Enter Bio: ");
    
    if (socialGraph.addUser(userId, name, age, location, bio)) {
        SocialGraphUtils::displaySuccess("User added successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to add user! User ID might already exist.");
    }
    
    SocialGraphUtils::pause();
}

void handleRemoveUser(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🗑️ REMOVE USER", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID to remove: ");
    
    if (socialGraph.removeUser(userId)) {
        SocialGraphUtils::displaySuccess("User removed successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to remove user! User not found.");
    }
    
    SocialGraphUtils::pause();
}

void handleUpdateUser(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("✏️ UPDATE USER", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID to update: ");
    
    UserNode* user = socialGraph.getUser(userId);
    if (!user) {
        SocialGraphUtils::displayError("User not found!");
        SocialGraphUtils::pause();
        return;
    }
    
    std::cout << "\nCurrent Profile:" << std::endl;
    socialGraph.displayUser(userId);
    
    std::string name = SocialGraphUtils::getUserInput("Enter new Name (or press Enter to keep current): ");
    if (name.empty()) name = user->getName();
    
    int age = SocialGraphUtils::getIntInput("Enter new Age (or -1 to keep current): ", -1, 120);
    if (age == -1) age = user->getAge();
    
    std::string location = SocialGraphUtils::getUserInput("Enter new Location (or press Enter to keep current): ");
    if (location.empty()) location = user->getLocation();
    
    std::string bio = SocialGraphUtils::getUserInput("Enter new Bio (or press Enter to keep current): ");
    if (bio.empty()) bio = user->getBio();
    
    if (socialGraph.updateUser(userId, name, age, location, bio)) {
        SocialGraphUtils::displaySuccess("User updated successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to update user!");
    }
    
    SocialGraphUtils::pause();
}

void handleViewUser(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("👤 VIEW USER PROFILE", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    socialGraph.displayUser(userId);
    SocialGraphUtils::pause();
}

void handleAddFriend(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🤝 ADD FRIEND", 50);
    
    std::string userId1 = SocialGraphUtils::getUserInput("Enter first User ID: ");
    std::string userId2 = SocialGraphUtils::getUserInput("Enter second User ID: ");
    
    if (socialGraph.addFriend(userId1, userId2)) {
        SocialGraphUtils::displaySuccess("Friendship added successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to add friendship! Users might not exist or already be friends.");
    }
    
    SocialGraphUtils::pause();
}

void handleRemoveFriend(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🗑️ REMOVE FRIEND", 50);
    
    std::string userId1 = SocialGraphUtils::getUserInput("Enter first User ID: ");
    std::string userId2 = SocialGraphUtils::getUserInput("Enter second User ID: ");
    
    if (socialGraph.removeFriend(userId1, userId2)) {
        SocialGraphUtils::displaySuccess("Friendship removed successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to remove friendship! Users might not be friends.");
    }
    
    SocialGraphUtils::pause();
}

void handleSendFriendRequest(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("📤 SEND FRIEND REQUEST", 50);
    
    std::string fromUserId = SocialGraphUtils::getUserInput("Enter your User ID: ");
    std::string toUserId = SocialGraphUtils::getUserInput("Enter target User ID: ");
    
    if (socialGraph.sendFriendRequest(fromUserId, toUserId)) {
        SocialGraphUtils::displaySuccess("Friend request sent successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to send friend request!");
    }
    
    SocialGraphUtils::pause();
}

void handleAcceptFriendRequest(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("✅ ACCEPT FRIEND REQUEST", 50);
    
    std::string fromUserId = SocialGraphUtils::getUserInput("Enter sender User ID: ");
    std::string toUserId = SocialGraphUtils::getUserInput("Enter your User ID: ");
    
    if (socialGraph.acceptFriendRequest(fromUserId, toUserId)) {
        SocialGraphUtils::displaySuccess("Friend request accepted successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to accept friend request!");
    }
    
    SocialGraphUtils::pause();
}

void handleRejectFriendRequest(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("❌ REJECT FRIEND REQUEST", 50);
    
    std::string fromUserId = SocialGraphUtils::getUserInput("Enter sender User ID: ");
    std::string toUserId = SocialGraphUtils::getUserInput("Enter your User ID: ");
    
    if (socialGraph.rejectFriendRequest(fromUserId, toUserId)) {
        SocialGraphUtils::displaySuccess("Friend request rejected successfully!");
    } else {
        SocialGraphUtils::displayError("Failed to reject friend request!");
    }
    
    SocialGraphUtils::pause();
}

void handleViewFriends(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🤝 VIEW FRIENDS", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    socialGraph.displayFriends(userId);
    SocialGraphUtils::pause();
}

void handleViewMutualFriends(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🤝 MUTUAL FRIENDS", 50);
    
    std::string userId1 = SocialGraphUtils::getUserInput("Enter first User ID: ");
    std::string userId2 = SocialGraphUtils::getUserInput("Enter second User ID: ");
    
    std::vector<std::string> mutualFriends = socialGraph.getMutualFriends(userId1, userId2);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           MUTUAL FRIENDS" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (mutualFriends.empty()) {
        std::cout << "No mutual friends found." << std::endl;
    } else {
        for (size_t i = 0; i < mutualFriends.size(); ++i) {
            std::cout << (i + 1) << ". " << mutualFriends[i] << std::endl;
        }
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleFindShortestPath(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🔍 FIND SHORTEST PATH", 50);
    
    std::string fromUserId = SocialGraphUtils::getUserInput("Enter source User ID: ");
    std::string toUserId = SocialGraphUtils::getUserInput("Enter destination User ID: ");
    
    std::vector<std::string> path = socialGraph.findShortestPath(fromUserId, toUserId);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           SHORTEST PATH" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (path.empty()) {
        std::cout << "No path found between " << fromUserId << " and " << toUserId << std::endl;
    } else {
        std::cout << "Path from " << fromUserId << " to " << toUserId << ":" << std::endl;
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << (i + 1) << ". " << path[i];
            if (i < path.size() - 1) std::cout << " → ";
        }
        std::cout << std::endl;
        std::cout << "Path length: " << (path.size() - 1) << " connections" << std::endl;
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleCheckConnection(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🔗 CHECK CONNECTION", 50);
    
    std::string userId1 = SocialGraphUtils::getUserInput("Enter first User ID: ");
    std::string userId2 = SocialGraphUtils::getUserInput("Enter second User ID: ");
    
    bool connected = socialGraph.areConnected(userId1, userId2);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           CONNECTION STATUS" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (connected) {
        std::cout << "✅ " << userId1 << " and " << userId2 << " are connected!" << std::endl;
    } else {
        std::cout << "❌ " << userId1 << " and " << userId2 << " are not connected." << std::endl;
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleGetFriendSuggestions(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("💡 FRIEND SUGGESTIONS", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    int count = SocialGraphUtils::getIntInput("Enter number of suggestions (1-10): ", 1, 10);
    
    std::vector<std::string> suggestions = socialGraph.getFriendSuggestions(userId, count);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           FRIEND SUGGESTIONS" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (suggestions.empty()) {
        std::cout << "No friend suggestions found." << std::endl;
    } else {
        for (size_t i = 0; i < suggestions.size(); ++i) {
            std::cout << (i + 1) << ". " << suggestions[i] << std::endl;
        }
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleMostPopularUsers(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("🏆 MOST POPULAR USERS", 50);
    
    int count = SocialGraphUtils::getIntInput("Enter number of users to display (1-20): ", 1, 20);
    
    std::vector<UserNode> popularUsers = socialGraph.getMostPopularUsers(count);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           MOST POPULAR USERS" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (popularUsers.empty()) {
        std::cout << "No users found." << std::endl;
    } else {
        for (size_t i = 0; i < popularUsers.size(); ++i) {
            const auto& user = popularUsers[i];
            std::cout << (i + 1) << ". " << user.getName() 
                      << " (" << user.getUserId() << ")" << std::endl;
            std::cout << "    Friends: " << user.getFriendCount() 
                      << " | Activity: " << user.getActivityScore() << std::endl;
        }
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleLeastActiveUsers(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("😴 LEAST ACTIVE USERS", 50);
    
    int count = SocialGraphUtils::getIntInput("Enter number of users to display (1-20): ", 1, 20);
    
    std::vector<UserNode> leastActiveUsers = socialGraph.getLeastActiveUsers(count);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           LEAST ACTIVE USERS" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (leastActiveUsers.empty()) {
        std::cout << "No users found." << std::endl;
    } else {
        for (size_t i = 0; i < leastActiveUsers.size(); ++i) {
            const auto& user = leastActiveUsers[i];
            std::cout << (i + 1) << ". " << user.getName() 
                      << " (" << user.getUserId() << ")" << std::endl;
            std::cout << "    Friends: " << user.getFriendCount() 
                      << " | Activity: " << user.getActivityScore() << std::endl;
        }
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleClusteringCoefficient(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("📊 CLUSTERING COEFFICIENT", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    
    double coefficient = socialGraph.getClusteringCoefficient(userId);
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "           CLUSTERING COEFFICIENT" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    std::cout << "User: " << userId << std::endl;
    std::cout << "Clustering Coefficient: " << std::fixed << std::setprecision(3) << coefficient << std::endl;
    
    if (coefficient == 0.0) {
        std::cout << "Interpretation: No clustering (friends are not connected to each other)" << std::endl;
    } else if (coefficient < 0.3) {
        std::cout << "Interpretation: Low clustering (few friends are connected)" << std::endl;
    } else if (coefficient < 0.7) {
        std::cout << "Interpretation: Medium clustering (some friends are connected)" << std::endl;
    } else {
        std::cout << "Interpretation: High clustering (most friends are connected)" << std::endl;
    }
    
    std::cout << std::string(50, '=') << std::endl;
    SocialGraphUtils::pause();
}

void handleViewNotifications(SocialGraph& socialGraph) {
    SocialGraphUtils::clearScreen();
    SocialGraphUtils::displayHeader("📧 VIEW NOTIFICATIONS", 50);
    
    std::string userId = SocialGraphUtils::getUserInput("Enter User ID: ");
    socialGraph.displayNotifications(userId);
    SocialGraphUtils::pause();
}
