#ifndef USERNODE_H
#define USERNODE_H

#include <string>
#include <vector>
#include <ctime>

/**
 * @brief User node representing a user in the social network
 */
class UserNode {
private:
    std::string userId;
    std::string name;
    int age;
    std::string location;
    std::string bio;
    std::string profilePictureUrl;
    bool isActive;
    time_t lastActivity;
    int friendCount;
    int activityScore;
    
public:
    /**
     * @brief Default constructor
     */
    UserNode();
    
    /**
     * @brief Parameterized constructor
     * @param id User ID
     * @param userName User name
     * @param userAge User age
     * @param userLocation User location
     * @param userBio User bio
     */
    UserNode(const std::string& id, const std::string& userName, 
             int userAge, const std::string& userLocation, const std::string& userBio);
    
    /**
     * @brief Destructor
     */
    ~UserNode() = default;
    
    // Getters
    const std::string& getUserId() const { return userId; }
    const std::string& getName() const { return name; }
    int getAge() const { return age; }
    const std::string& getLocation() const { return location; }
    const std::string& getBio() const { return bio; }
    const std::string& getProfilePictureUrl() const { return profilePictureUrl; }
    bool getIsActive() const { return isActive; }
    time_t getLastActivity() const { return lastActivity; }
    int getFriendCount() const { return friendCount; }
    int getActivityScore() const { return activityScore; }
    
    // Setters
    void setName(const std::string& newName) { name = newName; }
    void setAge(int newAge) { age = newAge; }
    void setLocation(const std::string& newLocation) { location = newLocation; }
    void setBio(const std::string& newBio) { bio = newBio; }
    void setProfilePictureUrl(const std::string& newUrl) { profilePictureUrl = newUrl; }
    void setIsActive(bool active) { isActive = active; }
    void setLastActivity(time_t activity) { lastActivity = activity; }
    void setFriendCount(int count) { friendCount = count; }
    void setActivityScore(int score) { activityScore = score; }
    
    /**
     * @brief Update last activity time to current time
     */
    void updateActivity();
    
    /**
     * @brief Increment friend count
     */
    void addFriend();
    
    /**
     * @brief Decrement friend count
     */
    void removeFriend();
    
    /**
     * @brief Update activity score
     * @param increment Amount to add to activity score
     */
    void updateActivityScore(int increment);
    
    /**
     * @brief Get formatted last activity string
     * @return Formatted time string
     */
    std::string getLastActivityString() const;
    
    /**
     * @brief Check if user is equal to another user (by ID)
     * @param other Other user to compare
     * @return True if same user ID
     */
    bool operator==(const UserNode& other) const;
    
    /**
     * @brief Check if user is less than another user (for sorting)
     * @param other Other user to compare
     * @return True if this user should come before other
     */
    bool operator<(const UserNode& other) const;
    
    /**
     * @brief Check if user is greater than another user (for sorting)
     * @param other Other user to compare
     * @return True if this user should come after other
     */
    bool operator>(const UserNode& other) const;
};

#endif // USERNODE_H
