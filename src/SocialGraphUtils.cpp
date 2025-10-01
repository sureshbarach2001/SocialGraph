#include "../include/SocialGraphUtils.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <random>
#include <ctime>
#include <climits>

void SocialGraphUtils::displayMainMenu() {
    clearScreen();
    displayHeader("🌐 SOCIAL NETWORK GRAPH SYSTEM 🌐", 70);
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "                    MAIN MENU" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::cout << "\n👤 USER MANAGEMENT:" << std::endl;
    std::cout << "  1. Add User" << std::endl;
    std::cout << "  2. Remove User" << std::endl;
    std::cout << "  3. Update User" << std::endl;
    std::cout << "  4. View User Profile" << std::endl;
    std::cout << "  5. List All Users" << std::endl;
    
    std::cout << "\n🤝 FRIEND MANAGEMENT:" << std::endl;
    std::cout << "  6. Add Friend" << std::endl;
    std::cout << "  7. Remove Friend" << std::endl;
    std::cout << "  8. Send Friend Request" << std::endl;
    std::cout << "  9. Accept Friend Request" << std::endl;
    std::cout << " 10. Reject Friend Request" << std::endl;
    std::cout << " 11. View Friends" << std::endl;
    std::cout << " 12. View Mutual Friends" << std::endl;
    
    std::cout << "\n🔍 GRAPH ALGORITHMS:" << std::endl;
    std::cout << " 13. Find Shortest Path" << std::endl;
    std::cout << " 14. Check Connection" << std::endl;
    std::cout << " 15. Get Friend Suggestions" << std::endl;
    
    std::cout << "\n📊 ANALYTICS:" << std::endl;
    std::cout << " 16. Network Statistics" << std::endl;
    std::cout << " 17. Most Popular Users" << std::endl;
    std::cout << " 18. Least Active Users" << std::endl;
    std::cout << " 19. Clustering Coefficient" << std::endl;
    
    std::cout << "\n📧 NOTIFICATIONS:" << std::endl;
    std::cout << " 20. View Notifications" << std::endl;
    std::cout << " 21. Process Notifications" << std::endl;
    
    std::cout << "\n⚡ ACTIONS:" << std::endl;
    std::cout << " 22. Undo Last Action" << std::endl;
    std::cout << " 23. Redo Last Action" << std::endl;
    std::cout << " 24. Initialize Sample Data" << std::endl;
    std::cout << " 25. Clear All Data" << std::endl;
    
    std::cout << "\n❓ HELP & INFO:" << std::endl;
    std::cout << " 26. Help" << std::endl;
    std::cout << " 27. About" << std::endl;
    std::cout << "  0. Exit" << std::endl;
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
}

void SocialGraphUtils::displayUserMenu() {
    clearScreen();
    displayHeader("👤 USER MANAGEMENT", 50);
    
    std::cout << "\n1. Add New User" << std::endl;
    std::cout << "2. Remove User" << std::endl;
    std::cout << "3. Update User Profile" << std::endl;
    std::cout << "4. View User Profile" << std::endl;
    std::cout << "5. List All Users" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
}

void SocialGraphUtils::displayFriendMenu() {
    clearScreen();
    displayHeader("🤝 FRIEND MANAGEMENT", 50);
    
    std::cout << "\n1. Add Friend" << std::endl;
    std::cout << "2. Remove Friend" << std::endl;
    std::cout << "3. Send Friend Request" << std::endl;
    std::cout << "4. Accept Friend Request" << std::endl;
    std::cout << "5. Reject Friend Request" << std::endl;
    std::cout << "6. View Friends" << std::endl;
    std::cout << "7. View Mutual Friends" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
}

void SocialGraphUtils::displayAnalyticsMenu() {
    clearScreen();
    displayHeader("📊 ANALYTICS", 50);
    
    std::cout << "\n1. Network Statistics" << std::endl;
    std::cout << "2. Most Popular Users" << std::endl;
    std::cout << "3. Least Active Users" << std::endl;
    std::cout << "4. Clustering Coefficient" << std::endl;
    std::cout << "5. Average Degree" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
}

void SocialGraphUtils::displayNotificationsMenu() {
    clearScreen();
    displayHeader("📧 NOTIFICATIONS", 50);
    
    std::cout << "\n1. View Notifications" << std::endl;
    std::cout << "2. Process Notifications" << std::endl;
    std::cout << "3. Mark as Read" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
}

std::string SocialGraphUtils::getUserInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    
    // Remove leading and trailing whitespace
    input.erase(0, input.find_first_not_of(" \t\r\n"));
    input.erase(input.find_last_not_of(" \t\r\n") + 1);
    
    return input;
}

int SocialGraphUtils::getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= min && value <= max) {
                std::cin.ignore(); // Clear the newline character
                return value;
            } else {
                displayError("Please enter a number between " + std::to_string(min) + 
                           " and " + std::to_string(max));
            }
        } else {
            displayError("Please enter a valid number");
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void SocialGraphUtils::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void SocialGraphUtils::pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
}

void SocialGraphUtils::displayHeader(const std::string& title, int width) {
    std::cout << "\n" << std::string(width, '=') << std::endl;
    std::cout << std::setw((width + title.length()) / 2) << title << std::endl;
    std::cout << std::string(width, '=') << std::endl;
}

void SocialGraphUtils::displaySeparator(int width) {
    std::cout << std::string(width, '-') << std::endl;
}

void SocialGraphUtils::displaySuccess(const std::string& message) {
    std::cout << "✅ " << message << std::endl;
}

void SocialGraphUtils::displayError(const std::string& message) {
    std::cout << "❌ " << message << std::endl;
}

void SocialGraphUtils::displayInfo(const std::string& message) {
    std::cout << "ℹ️  " << message << std::endl;
}

bool SocialGraphUtils::isValidUserId(const std::string& userId) {
    if (userId.empty() || userId.length() < 3) return false;
    
    // Check if contains only alphanumeric characters and underscores
    for (char c : userId) {
        if (!std::isalnum(c) && c != '_') {
            return false;
        }
    }
    
    return true;
}

bool SocialGraphUtils::isValidName(const std::string& name) {
    if (name.empty() || name.length() < 2) return false;
    
    // Check if contains only letters, spaces, and common punctuation
    for (char c : name) {
        if (!std::isalpha(c) && c != ' ' && c != '-' && c != '\'') {
            return false;
        }
    }
    
    return true;
}

bool SocialGraphUtils::isValidAge(int age) {
    return age >= 13 && age <= 120;
}

std::string SocialGraphUtils::formatString(const std::string& str, int width) {
    if (str.length() <= width) {
        return str + std::string(width - str.length(), ' ');
    } else {
        return str.substr(0, width - 3) + "...";
    }
}

std::string SocialGraphUtils::generateUserId(const std::string& baseName) {
    std::string userId = baseName;
    std::transform(userId.begin(), userId.end(), userId.begin(), ::tolower);
    
    // Replace spaces with underscores
    std::replace(userId.begin(), userId.end(), ' ', '_');
    
    // Add random number to ensure uniqueness
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);
    
    userId += "_" + std::to_string(dis(gen));
    
    return userId;
}

void SocialGraphUtils::displayHelp() {
    clearScreen();
    displayHeader("❓ HELP & DOCUMENTATION", 70);
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "                    HELP GUIDE" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::cout << "\n📖 OVERVIEW:" << std::endl;
    std::cout << "This Social Network Graph System demonstrates the implementation" << std::endl;
    std::cout << "of fundamental data structures in C++ through a practical application." << std::endl;
    
    std::cout << "\n🏗️ DATA STRUCTURES USED:" << std::endl;
    std::cout << "• Custom Hash Table - User lookup and authentication" << std::endl;
    std::cout << "• Circular Queue - Notification system" << std::endl;
    std::cout << "• Min/Max Heaps - User ranking and analytics" << std::endl;
    std::cout << "• Doubly Linked List - Friend requests management" << std::endl;
    std::cout << "• Singly Linked List - Friend connections (adjacency list)" << std::endl;
    std::cout << "• Stack - Undo/Redo functionality" << std::endl;
    std::cout << "• Queue - BFS for shortest path finding" << std::endl;
    
    std::cout << "\n🔧 FEATURES:" << std::endl;
    std::cout << "• User Management (CRUD operations)" << std::endl;
    std::cout << "• Friend Management (add, remove, requests)" << std::endl;
    std::cout << "• Graph Algorithms (shortest path, connectivity)" << std::endl;
    std::cout << "• Analytics (popular users, activity tracking)" << std::endl;
    std::cout << "• Notifications (real-time updates)" << std::endl;
    std::cout << "• Undo/Redo (action history)" << std::endl;
    
    std::cout << "\n💡 TIPS:" << std::endl;
    std::cout << "• Use option 24 to initialize sample data for testing" << std::endl;
    std::cout << "• User IDs should be alphanumeric with underscores" << std::endl;
    std::cout << "• Names should contain only letters and spaces" << std::endl;
    std::cout << "• Ages must be between 13 and 120" << std::endl;
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    pause();
}

void SocialGraphUtils::displayAbout() {
    clearScreen();
    displayHeader("ℹ️  ABOUT THIS PROJECT", 70);
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "                 PROJECT INFORMATION" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    std::cout << "\n🎯 PURPOSE:" << std::endl;
    std::cout << "This project demonstrates mastery of fundamental data structures" << std::endl;
    std::cout << "in C++ through a comprehensive social network implementation." << std::endl;
    
    std::cout << "\n🏛️ ARCHITECTURE:" << std::endl;
    std::cout << "• Professional file structure with proper separation of concerns" << std::endl;
    std::cout << "• Header files with include guards and documentation" << std::endl;
    std::cout << "• Memory-safe implementation with proper cleanup" << std::endl;
    std::cout << "• Zero external dependencies" << std::endl;
    std::cout << "• Production-ready code quality" << std::endl;
    
    std::cout << "\n👨‍💻 TECHNICAL DETAILS:" << std::endl;
    std::cout << "• Language: C++17" << std::endl;
    std::cout << "• Build System: CMake" << std::endl;
    std::cout << "• Data Structures: Custom implementations" << std::endl;
    std::cout << "• Algorithms: Graph traversal, sorting, searching" << std::endl;
    std::cout << "• Memory Management: RAII principles" << std::endl;
    
    std::cout << "\n📚 LEARNING OBJECTIVES:" << std::endl;
    std::cout << "• Understanding of fundamental data structures" << std::endl;
    std::cout << "• Practical application of algorithms" << std::endl;
    std::cout << "• Professional software development practices" << std::endl;
    std::cout << "• Memory management and resource handling" << std::endl;
    std::cout << "• Code organization and documentation" << std::endl;
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "           Thank you for using this system! 🚀" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    
    pause();
}
