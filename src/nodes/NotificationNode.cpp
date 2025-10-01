#include "../include/nodes/NotificationNode.h"
#include <ctime>
#include <sstream>
#include <iomanip>

NotificationNode::NotificationNode() 
    : notificationId(""), userId(""), message(""), type(NotificationType::SYSTEM_MESSAGE),
      timestamp(time(nullptr)), isRead(false), priority(2) {}

NotificationNode::NotificationNode(const std::string& id, const std::string& targetUserId, 
                                   const std::string& msg, NotificationType notificationType, 
                                   int priorityLevel)
    : notificationId(id), userId(targetUserId), message(msg), type(notificationType),
      timestamp(time(nullptr)), isRead(false), priority(priorityLevel) {}

std::string NotificationNode::getTimestampString() const {
    std::time_t now = time(nullptr);
    double diff = difftime(now, timestamp);
    
    if (diff < 60) {
        return "Just now";
    } else if (diff < 3600) {
        int minutes = static_cast<int>(diff / 60);
        return std::to_string(minutes) + " minutes ago";
    } else if (diff < 86400) {
        int hours = static_cast<int>(diff / 3600);
        return std::to_string(hours) + " hours ago";
    } else {
        int days = static_cast<int>(diff / 86400);
        return std::to_string(days) + " days ago";
    }
}

std::string NotificationNode::getTypeString() const {
    switch (type) {
        case NotificationType::FRIEND_REQUEST:
            return "Friend Request";
        case NotificationType::FRIEND_ACCEPTED:
            return "Friend Accepted";
        case NotificationType::FRIEND_REMOVED:
            return "Friend Removed";
        case NotificationType::PROFILE_UPDATE:
            return "Profile Update";
        case NotificationType::SYSTEM_MESSAGE:
            return "System Message";
        default:
            return "Unknown";
    }
}

std::string NotificationNode::getPriorityString() const {
    switch (priority) {
        case 1:
            return "High";
        case 2:
            return "Medium";
        case 3:
            return "Low";
        default:
            return "Unknown";
    }
}

bool NotificationNode::operator==(const NotificationNode& other) const {
    return notificationId == other.notificationId;
}

bool NotificationNode::operator>(const NotificationNode& other) const {
    return priority < other.priority; // Lower number = higher priority
}

bool NotificationNode::operator<(const NotificationNode& other) const {
    return priority > other.priority; // Higher number = lower priority
}
