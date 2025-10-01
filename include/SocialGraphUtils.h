#ifndef SOCIALGRAPHUTILS_H
#define SOCIALGRAPHUTILS_H

#include <string>
#include <vector>
#include "SocialGraph.h"

/**
 * @brief Utility functions for the Social Graph system
 */
class SocialGraphUtils {
public:
    /**
     * @brief Display the main menu
     */
    static void displayMainMenu();
    
    /**
     * @brief Display user management menu
     */
    static void displayUserMenu();
    
    /**
     * @brief Display friend management menu
     */
    static void displayFriendMenu();
    
    /**
     * @brief Display analytics menu
     */
    static void displayAnalyticsMenu();
    
    /**
     * @brief Display notifications menu
     */
    static void displayNotificationsMenu();
    
    /**
     * @brief Get user input with validation
     * @param prompt The prompt to display
     * @return User input string
     */
    static std::string getUserInput(const std::string& prompt);
    
    /**
     * @brief Get integer input with validation
     * @param prompt The prompt to display
     * @param min Minimum allowed value
     * @param max Maximum allowed value
     * @return Validated integer input
     */
    static int getIntInput(const std::string& prompt, int min = INT_MIN, int max = INT_MAX);
    
    /**
     * @brief Clear the console screen
     */
    static void clearScreen();
    
    /**
     * @brief Pause execution until user presses Enter
     */
    static void pause();
    
    /**
     * @brief Display a formatted header
     * @param title The title to display
     * @param width Width of the header
     */
    static void displayHeader(const std::string& title, int width = 60);
    
    /**
     * @brief Display a formatted separator
     * @param width Width of the separator
     */
    static void displaySeparator(int width = 60);
    
    /**
     * @brief Display success message
     * @param message The message to display
     */
    static void displaySuccess(const std::string& message);
    
    /**
     * @brief Display error message
     * @param message The message to display
     */
    static void displayError(const std::string& message);
    
    /**
     * @brief Display info message
     * @param message The message to display
     */
    static void displayInfo(const std::string& message);
    
    /**
     * @brief Validate user ID format
     * @param userId The user ID to validate
     * @return True if valid, false otherwise
     */
    static bool isValidUserId(const std::string& userId);
    
    /**
     * @brief Validate name format
     * @param name The name to validate
     * @return True if valid, false otherwise
     */
    static bool isValidName(const std::string& name);
    
    /**
     * @brief Validate age
     * @param age The age to validate
     * @return True if valid, false otherwise
     */
    static bool isValidAge(int age);
    
    /**
     * @brief Format string for display
     * @param str The string to format
     * @param width The width to format to
     * @return Formatted string
     */
    static std::string formatString(const std::string& str, int width = 20);
    
    /**
     * @brief Generate a unique user ID
     * @param baseName Base name for the ID
     * @return Generated user ID
     */
    static std::string generateUserId(const std::string& baseName);
    
    /**
     * @brief Display help information
     */
    static void displayHelp();
    
    /**
     * @brief Display about information
     */
    static void displayAbout();
};

#endif // SOCIALGRAPHUTILS_H
