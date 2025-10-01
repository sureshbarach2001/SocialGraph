#ifndef FRIENDNODE_H
#define FRIENDNODE_H

#include <string>

/**
 * @brief Friend node representing a friendship connection
 */
class FriendNode {
private:
    std::string userId1;
    std::string userId2;
    time_t friendshipDate;
    bool isActive;
    
public:
    /**
     * @brief Default constructor
     */
    FriendNode();
    
    /**
     * @brief Parameterized constructor
     * @param user1 First user ID
     * @param user2 Second user ID
     */
    FriendNode(const std::string& user1, const std::string& user2);
    
    /**
     * @brief Destructor
     */
    ~FriendNode() = default;
    
    // Getters
    const std::string& getUserId1() const { return userId1; }
    const std::string& getUserId2() const { return userId2; }
    time_t getFriendshipDate() const { return friendshipDate; }
    bool getIsActive() const { return isActive; }
    
    // Setters
    void setUserId1(const std::string& id) { userId1 = id; }
    void setUserId2(const std::string& id) { userId2 = id; }
    void setFriendshipDate(time_t date) { friendshipDate = date; }
    void setIsActive(bool active) { isActive = active; }
    
    /**
     * @brief Check if this friendship involves a specific user
     * @param userId The user ID to check
     * @return True if this friendship involves the user
     */
    bool involvesUser(const std::string& userId) const;
    
    /**
     * @brief Get the other user in this friendship
     * @param userId The user ID to get the friend of
     * @return The friend's user ID, or empty string if not found
     */
    std::string getFriendOf(const std::string& userId) const;
    
    /**
     * @brief Check if two users are friends
     * @param user1 First user ID
     * @param user2 Second user ID
     * @return True if they are friends
     */
    bool areFriends(const std::string& user1, const std::string& user2) const;
    
    /**
     * @brief Get formatted friendship date string
     * @return Formatted date string
     */
    std::string getFriendshipDateString() const;
    
    /**
     * @brief Check if this friendship is equal to another (same users)
     * @param other Other friendship to compare
     * @return True if same friendship
     */
    bool operator==(const FriendNode& other) const;
};

#endif // FRIENDNODE_H
