#include "../include/nodes/FriendNode.h"
#include <ctime>
#include <sstream>
#include <iomanip>

FriendNode::FriendNode() 
    : userId1(""), userId2(""), friendshipDate(time(nullptr)), isActive(true) {}

FriendNode::FriendNode(const std::string& user1, const std::string& user2)
    : userId1(user1), userId2(user2), friendshipDate(time(nullptr)), isActive(true) {}

bool FriendNode::involvesUser(const std::string& userId) const {
    return userId1 == userId || userId2 == userId;
}

std::string FriendNode::getFriendOf(const std::string& userId) const {
    if (userId1 == userId) {
        return userId2;
    } else if (userId2 == userId) {
        return userId1;
    }
    return "";
}

bool FriendNode::areFriends(const std::string& user1, const std::string& user2) const {
    return (userId1 == user1 && userId2 == user2) || (userId1 == user2 && userId2 == user1);
}

std::string FriendNode::getFriendshipDateString() const {
    std::tm* timeinfo = std::localtime(&friendshipDate);
    std::ostringstream oss;
    oss << std::put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

bool FriendNode::operator==(const FriendNode& other) const {
    return areFriends(userId1, userId2) && areFriends(other.userId1, other.userId2);
}
