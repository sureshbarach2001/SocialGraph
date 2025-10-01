#include <gtest/gtest.h>
#include "../include/data_structures/CustomHashTable.h"
#include "../include/data_structures/CircularQueue.h"
#include "../include/data_structures/MinHeap.h"
#include "../include/data_structures/MaxHeap.h"
#include "../include/data_structures/DoublyLinkedList.h"
#include "../include/data_structures/MemoryPool.h"
#include "../include/nodes/UserNode.h"
#include "../include/nodes/FriendNode.h"
#include "../include/nodes/NotificationNode.h"
#include "../include/SocialGraph.h"

// CustomHashTable Tests
class CustomHashTableTest : public ::testing::Test {
protected:
    void SetUp() override {
        hashTable = new CustomHashTable<std::string, int>(10);
    }
    
    void TearDown() override {
        delete hashTable;
    }
    
    CustomHashTable<std::string, int>* hashTable;
};

TEST_F(CustomHashTableTest, InsertAndSearch) {
    hashTable->insert("key1", 100);
    hashTable->insert("key2", 200);
    
    int value;
    EXPECT_TRUE(hashTable->search("key1", value));
    EXPECT_EQ(value, 100);
    
    EXPECT_TRUE(hashTable->search("key2", value));
    EXPECT_EQ(value, 200);
    
    EXPECT_FALSE(hashTable->search("key3", value));
}

TEST_F(CustomHashTableTest, Remove) {
    hashTable->insert("key1", 100);
    hashTable->insert("key2", 200);
    
    EXPECT_TRUE(hashTable->remove("key1"));
    EXPECT_FALSE(hashTable->remove("key3"));
    
    int value;
    EXPECT_FALSE(hashTable->search("key1", value));
    EXPECT_TRUE(hashTable->search("key2", value));
}

TEST_F(CustomHashTableTest, SizeAndEmpty) {
    EXPECT_TRUE(hashTable->isEmpty());
    EXPECT_EQ(hashTable->getSize(), 0);
    
    hashTable->insert("key1", 100);
    EXPECT_FALSE(hashTable->isEmpty());
    EXPECT_EQ(hashTable->getSize(), 1);
}

// CircularQueue Tests
class CircularQueueTest : public ::testing::Test {
protected:
    void SetUp() override {
        queue = new CircularQueue<int>(5);
    }
    
    void TearDown() override {
        delete queue;
    }
    
    CircularQueue<int>* queue;
};

TEST_F(CircularQueueTest, EnqueueAndDequeue) {
    EXPECT_TRUE(queue->enqueue(1));
    EXPECT_TRUE(queue->enqueue(2));
    EXPECT_TRUE(queue->enqueue(3));
    
    int value;
    EXPECT_TRUE(queue->dequeue(value));
    EXPECT_EQ(value, 1);
    
    EXPECT_TRUE(queue->dequeue(value));
    EXPECT_EQ(value, 2);
}

TEST_F(CircularQueueTest, Peek) {
    queue->enqueue(42);
    
    int value;
    EXPECT_TRUE(queue->peek(value));
    EXPECT_EQ(value, 42);
    
    // Peek should not remove the element
    EXPECT_TRUE(queue->peek(value));
    EXPECT_EQ(value, 42);
}

TEST_F(CircularQueueTest, FullAndEmpty) {
    EXPECT_TRUE(queue->isEmpty());
    EXPECT_FALSE(queue->isFull());
    
    // Fill the queue
    for (int i = 0; i < 5; ++i) {
        EXPECT_TRUE(queue->enqueue(i));
    }
    
    EXPECT_FALSE(queue->isEmpty());
    EXPECT_TRUE(queue->isFull());
    
    // Try to enqueue when full
    EXPECT_FALSE(queue->enqueue(99));
}

// MinHeap Tests
class MinHeapTest : public ::testing::Test {
protected:
    void SetUp() override {
        heap = new MinHeap<int>();
    }
    
    void TearDown() override {
        delete heap;
    }
    
    MinHeap<int>* heap;
};

TEST_F(MinHeapTest, InsertAndExtractMin) {
    heap->insert(30);
    heap->insert(10);
    heap->insert(20);
    heap->insert(5);
    
    EXPECT_EQ(heap->extractMin(), 5);
    EXPECT_EQ(heap->extractMin(), 10);
    EXPECT_EQ(heap->extractMin(), 20);
    EXPECT_EQ(heap->extractMin(), 30);
}

TEST_F(MinHeapTest, Peek) {
    heap->insert(42);
    heap->insert(10);
    
    EXPECT_EQ(heap->peek(), 10);
    // Peek should not remove the element
    EXPECT_EQ(heap->peek(), 10);
}

TEST_F(MinHeapTest, EmptyAndSize) {
    EXPECT_TRUE(heap->isEmpty());
    EXPECT_EQ(heap->size(), 0);
    
    heap->insert(1);
    EXPECT_FALSE(heap->isEmpty());
    EXPECT_EQ(heap->size(), 1);
}

// MaxHeap Tests
class MaxHeapTest : public ::testing::Test {
protected:
    void SetUp() override {
        heap = new MaxHeap<int>();
    }
    
    void TearDown() override {
        delete heap;
    }
    
    MaxHeap<int>* heap;
};

TEST_F(MaxHeapTest, InsertAndExtractMax) {
    heap->insert(10);
    heap->insert(30);
    heap->insert(20);
    heap->insert(5);
    
    EXPECT_EQ(heap->extractMax(), 30);
    EXPECT_EQ(heap->extractMax(), 20);
    EXPECT_EQ(heap->extractMax(), 10);
    EXPECT_EQ(heap->extractMax(), 5);
}

// DoublyLinkedList Tests
class DoublyLinkedListTest : public ::testing::Test {
protected:
    void SetUp() override {
        list = new DoublyLinkedList<int>();
    }
    
    void TearDown() override {
        delete list;
    }
    
    DoublyLinkedList<int>* list;
};

TEST_F(DoublyLinkedListTest, PushFrontAndBack) {
    list->pushFront(1);
    list->pushBack(2);
    list->pushFront(0);
    
    EXPECT_EQ(list->getSize(), 3);
    EXPECT_EQ(list->front(), 0);
    EXPECT_EQ(list->back(), 2);
}

TEST_F(DoublyLinkedListTest, PopFrontAndBack) {
    list->pushFront(1);
    list->pushBack(2);
    list->pushFront(0);
    
    EXPECT_EQ(list->popFront(), 0);
    EXPECT_EQ(list->popBack(), 2);
    EXPECT_EQ(list->getSize(), 1);
}

TEST_F(DoublyLinkedListTest, Remove) {
    list->pushBack(1);
    list->pushBack(2);
    list->pushBack(3);
    
    EXPECT_TRUE(list->remove(2));
    EXPECT_FALSE(list->remove(4));
    EXPECT_EQ(list->getSize(), 2);
}

TEST_F(DoublyLinkedListTest, Contains) {
    list->pushBack(1);
    list->pushBack(2);
    
    EXPECT_TRUE(list->contains(1));
    EXPECT_TRUE(list->contains(2));
    EXPECT_FALSE(list->contains(3));
}

// UserNode Tests
class UserNodeTest : public ::testing::Test {
protected:
    void SetUp() override {
        user = new UserNode("test_user", "Test User", 25, "Test City", "Test bio");
    }
    
    void TearDown() override {
        delete user;
    }
    
    UserNode* user;
};

TEST_F(UserNodeTest, Constructor) {
    EXPECT_EQ(user->getUserId(), "test_user");
    EXPECT_EQ(user->getName(), "Test User");
    EXPECT_EQ(user->getAge(), 25);
    EXPECT_EQ(user->getLocation(), "Test City");
    EXPECT_EQ(user->getBio(), "Test bio");
    EXPECT_TRUE(user->getIsActive());
    EXPECT_EQ(user->getFriendCount(), 0);
    EXPECT_EQ(user->getActivityScore(), 0);
}

TEST_F(UserNodeTest, AddRemoveFriend) {
    user->addFriend();
    EXPECT_EQ(user->getFriendCount(), 1);
    
    user->addFriend();
    EXPECT_EQ(user->getFriendCount(), 2);
    
    user->removeFriend();
    EXPECT_EQ(user->getFriendCount(), 1);
}

TEST_F(UserNodeTest, UpdateActivity) {
    int initialScore = user->getActivityScore();
    user->updateActivity();
    EXPECT_GT(user->getActivityScore(), initialScore);
}

// FriendNode Tests
class FriendNodeTest : public ::testing::Test {
protected:
    void SetUp() override {
        friendNode = new FriendNode("user1", "user2");
    }
    
    void TearDown() override {
        delete friendNode;
    }
    
    FriendNode* friendNode;
};

TEST_F(FriendNodeTest, Constructor) {
    EXPECT_EQ(friendNode->getUserId1(), "user1");
    EXPECT_EQ(friendNode->getUserId2(), "user2");
    EXPECT_TRUE(friendNode->getIsActive());
}

TEST_F(FriendNodeTest, InvolvesUser) {
    EXPECT_TRUE(friendNode->involvesUser("user1"));
    EXPECT_TRUE(friendNode->involvesUser("user2"));
    EXPECT_FALSE(friendNode->involvesUser("user3"));
}

TEST_F(FriendNodeTest, GetFriendOf) {
    EXPECT_EQ(friendNode->getFriendOf("user1"), "user2");
    EXPECT_EQ(friendNode->getFriendOf("user2"), "user1");
    EXPECT_EQ(friendNode->getFriendOf("user3"), "");
}

// NotificationNode Tests
class NotificationNodeTest : public ::testing::Test {
protected:
    void SetUp() override {
        notification = new NotificationNode("notif1", "user1", "Test message", 
                                          NotificationType::FRIEND_REQUEST, 1);
    }
    
    void TearDown() override {
        delete notification;
    }
    
    NotificationNode* notification;
};

TEST_F(NotificationNodeTest, Constructor) {
    EXPECT_EQ(notification->getNotificationId(), "notif1");
    EXPECT_EQ(notification->getUserId(), "user1");
    EXPECT_EQ(notification->getMessage(), "Test message");
    EXPECT_EQ(notification->getType(), NotificationType::FRIEND_REQUEST);
    EXPECT_EQ(notification->getPriority(), 1);
    EXPECT_FALSE(notification->getIsRead());
}

TEST_F(NotificationNodeTest, MarkAsRead) {
    EXPECT_FALSE(notification->getIsRead());
    notification->markAsRead();
    EXPECT_TRUE(notification->getIsRead());
}

// SocialGraph Integration Tests
class SocialGraphTest : public ::testing::Test {
protected:
    void SetUp() override {
        socialGraph = new SocialGraph();
    }
    
    void TearDown() override {
        delete socialGraph;
    }
    
    SocialGraph* socialGraph;
};

TEST_F(SocialGraphTest, AddUser) {
    EXPECT_TRUE(socialGraph->addUser("user1", "User One", 25, "City1", "Bio1"));
    EXPECT_FALSE(socialGraph->addUser("user1", "User One", 25, "City1", "Bio1")); // Duplicate
}

TEST_F(SocialGraphTest, AddFriend) {
    socialGraph->addUser("user1", "User One", 25, "City1", "Bio1");
    socialGraph->addUser("user2", "User Two", 30, "City2", "Bio2");
    
    EXPECT_TRUE(socialGraph->addFriend("user1", "user2"));
    EXPECT_TRUE(socialGraph->areFriends("user1", "user2"));
    EXPECT_TRUE(socialGraph->areFriends("user2", "user1")); // Bidirectional
}

TEST_F(SocialGraphTest, RemoveFriend) {
    socialGraph->addUser("user1", "User One", 25, "City1", "Bio1");
    socialGraph->addUser("user2", "User Two", 30, "City2", "Bio2");
    socialGraph->addFriend("user1", "user2");
    
    EXPECT_TRUE(socialGraph->removeFriend("user1", "user2"));
    EXPECT_FALSE(socialGraph->areFriends("user1", "user2"));
}

TEST_F(SocialGraphTest, SendFriendRequest) {
    socialGraph->addUser("user1", "User One", 25, "City1", "Bio1");
    socialGraph->addUser("user2", "User Two", 30, "City2", "Bio2");
    
    EXPECT_TRUE(socialGraph->sendFriendRequest("user1", "user2"));
    
    std::vector<std::string> requests = socialGraph->getPendingRequests("user2");
    EXPECT_EQ(requests.size(), 1);
    EXPECT_EQ(requests[0], "user1");
}

TEST_F(SocialGraphTest, AcceptFriendRequest) {
    socialGraph->addUser("user1", "User One", 25, "City1", "Bio1");
    socialGraph->addUser("user2", "User Two", 30, "City2", "Bio2");
    socialGraph->sendFriendRequest("user1", "user2");
    
    EXPECT_TRUE(socialGraph->acceptFriendRequest("user1", "user2"));
    EXPECT_TRUE(socialGraph->areFriends("user1", "user2"));
}

// Performance Tests
TEST_F(SocialGraphTest, LargeScaleOperations) {
    // Add many users
    for (int i = 0; i < 100; ++i) {
        std::string userId = "user" + std::to_string(i);
        socialGraph->addUser(userId, "User " + std::to_string(i), 20 + (i % 50), 
                           "City" + std::to_string(i % 10), "Bio " + std::to_string(i));
    }
    
    // Add some friendships
    for (int i = 0; i < 50; ++i) {
        std::string user1 = "user" + std::to_string(i);
        std::string user2 = "user" + std::to_string(i + 50);
        socialGraph->addFriend(user1, user2);
    }
    
    EXPECT_EQ(socialGraph->getUserCount(), 100);
    EXPECT_EQ(socialGraph->getConnectionCount(), 50);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
