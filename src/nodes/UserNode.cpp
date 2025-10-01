#include "../include/nodes/UserNode.h"
#include <ctime>
#include <sstream>
#include <iomanip>

UserNode::UserNode() 
    : userId(""), name(""), age(0), location(""), bio(""), 
      profilePictureUrl(""), isActive(true), lastActivity(time(nullptr)), 
      friendCount(0), activityScore(0) {}

UserNode::UserNode(const std::string& id, const std::string& userName, 
                   int userAge, const std::string& userLocation, const std::string& userBio)
    : userId(id), name(userName), age(userAge), location(userLocation), bio(userBio),
      profilePictureUrl(""), isActive(true), lastActivity(time(nullptr)),
      friendCount(0), activityScore(0) {}

void UserNode::updateActivity() {
    lastActivity = time(nullptr);
    activityScore += 1;
}

void UserNode::addFriend() {
    friendCount++;
    updateActivity();
}

void UserNode::removeFriend() {
    if (friendCount > 0) {
        friendCount--;
        updateActivity();
    }
}

void UserNode::updateActivityScore(int increment) {
    activityScore += increment;
    if (activityScore < 0) {
        activityScore = 0;
    }
    updateActivity();
}

std::string UserNode::getLastActivityString() const {
    std::time_t now = time(nullptr);
    double diff = difftime(now, lastActivity);
    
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

bool UserNode::operator==(const UserNode& other) const {
    return userId == other.userId;
}

bool UserNode::operator<(const UserNode& other) const {
    return friendCount < other.friendCount;
}

bool UserNode::operator>(const UserNode& other) const {
    return friendCount > other.friendCount;
}
