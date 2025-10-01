#ifndef NOTIFICATIONNODE_H
#define NOTIFICATIONNODE_H

#include <string>
#include <ctime>

/**
 * @brief Notification types
 */
enum class NotificationType {
    FRIEND_REQUEST,
    FRIEND_ACCEPTED,
    FRIEND_REMOVED,
    PROFILE_UPDATE,
    SYSTEM_MESSAGE
};

/**
 * @brief Notification node representing a notification in the system
 */
class NotificationNode {
private:
    std::string notificationId;
    std::string userId;
    std::string message;
    NotificationType type;
    time_t timestamp;
    bool isRead;
    int priority; // 1 = high, 2 = medium, 3 = low
    
public:
    /**
     * @brief Default constructor
     */
    NotificationNode();
    
    /**
     * @brief Parameterized constructor
     * @param id Notification ID
     * @param targetUserId Target user ID
     * @param msg Notification message
     * @param notificationType Type of notification
     * @param priorityLevel Priority level (1-3)
     */
    NotificationNode(const std::string& id, const std::string& targetUserId, 
                     const std::string& msg, NotificationType notificationType, 
                     int priorityLevel = 2);
    
    /**
     * @brief Destructor
     */
    ~NotificationNode() = default;
    
    // Getters
    const std::string& getNotificationId() const { return notificationId; }
    const std::string& getUserId() const { return userId; }
    const std::string& getMessage() const { return message; }
    NotificationType getType() const { return type; }
    time_t getTimestamp() const { return timestamp; }
    bool getIsRead() const { return isRead; }
    int getPriority() const { return priority; }
    
    // Setters
    void setNotificationId(const std::string& id) { notificationId = id; }
    void setUserId(const std::string& id) { userId = id; }
    void setMessage(const std::string& msg) { message = msg; }
    void setType(NotificationType notificationType) { type = notificationType; }
    void setTimestamp(time_t time) { timestamp = time; }
    void setIsRead(bool read) { isRead = read; }
    void setPriority(int priorityLevel) { priority = priorityLevel; }
    
    /**
     * @brief Mark notification as read
     */
    void markAsRead() { isRead = true; }
    
    /**
     * @brief Get formatted timestamp string
     * @return Formatted time string
     */
    std::string getTimestampString() const;
    
    /**
     * @brief Get type as string
     * @return Type string
     */
    std::string getTypeString() const;
    
    /**
     * @brief Get priority as string
     * @return Priority string
     */
    std::string getPriorityString() const;
    
    /**
     * @brief Check if notification is equal to another (by ID)
     * @param other Other notification to compare
     * @return True if same notification ID
     */
    bool operator==(const NotificationNode& other) const;
    
    /**
     * @brief Check if this notification has higher priority than another
     * @param other Other notification to compare
     * @return True if this has higher priority
     */
    bool operator>(const NotificationNode& other) const;
    
    /**
     * @brief Check if this notification has lower priority than another
     * @param other Other notification to compare
     * @return True if this has lower priority
     */
    bool operator<(const NotificationNode& other) const;
};

#endif // NOTIFICATIONNODE_H
