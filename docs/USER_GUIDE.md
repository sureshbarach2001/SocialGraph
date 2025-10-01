# 👤 User Guide - Social Network Graph System

## Welcome! 🌟

Welcome to the Social Network Graph System - a comprehensive demonstration of data structures and algorithms through a practical social networking application. This guide will help you navigate and utilize all the features of the system.

## 📋 Table of Contents

1. [Getting Started](#getting-started)
2. [Main Menu Navigation](#main-menu-navigation)
3. [User Management](#user-management)
4. [Friend Management](#friend-management)
5. [Graph Algorithms](#graph-algorithms)
6. [Analytics & Insights](#analytics--insights)
7. [Notifications](#notifications)
8. [Advanced Features](#advanced-features)
9. [Troubleshooting](#troubleshooting)
10. [Tips & Best Practices](#tips--best-practices)

---

## Getting Started

### 🚀 First Launch

1. **Build the System**:
   ```bash
   # Linux/Mac
   ./build.sh
   
   # Windows
   build.bat
   ```

2. **Run the Program**:
   ```bash
   ./social_graph
   ```

3. **Initialize Sample Data** (Recommended):
   - Choose option **24** from the main menu
   - This loads sample users and connections for immediate testing

### 🎯 Quick Start Workflow

1. **Initialize Data** → Option 24
2. **View Users** → Option 5
3. **Add Friends** → Option 6
4. **Find Paths** → Option 13
5. **View Analytics** → Option 16

---

## Main Menu Navigation

### 🏠 Main Menu Layout

The main menu is organized into logical sections:

```
🌐 SOCIAL NETWORK GRAPH SYSTEM 🌐
====================================
                    MAIN MENU
====================================

👤 USER MANAGEMENT:
  1. Add User
  2. Remove User
  3. Update User
  4. View User Profile
  5. List All Users

🤝 FRIEND MANAGEMENT:
  6. Add Friend
  7. Remove Friend
  8. Send Friend Request
  9. Accept Friend Request
 10. Reject Friend Request
 11. View Friends
 12. View Mutual Friends

🔍 GRAPH ALGORITHMS:
 13. Find Shortest Path
 14. Check Connection
 15. Get Friend Suggestions

📊 ANALYTICS:
 16. Network Statistics
 17. Most Popular Users
 18. Least Active Users
 19. Clustering Coefficient

📧 NOTIFICATIONS:
 20. View Notifications
 21. Process Notifications

⚡ ACTIONS:
 22. Undo Last Action
 23. Redo Last Action
 24. Initialize Sample Data
 25. Clear All Data

❓ HELP & INFO:
 26. Help
 27. About
  0. Exit
```

### 🎮 Navigation Tips

- **Enter numbers** to select menu options
- **Press Enter** to confirm selections
- **Use 0** to go back or exit
- **All inputs are validated** automatically

---

## User Management

### 👤 Adding Users (Option 1)

**Purpose**: Create new user profiles in the system.

**Steps**:
1. Select option **1** from main menu
2. Enter required information:
   - **User ID**: Alphanumeric with underscores (e.g., `alice_johnson`)
   - **Name**: Letters and spaces only (e.g., `Alice Johnson`)
   - **Age**: Between 13 and 120
   - **Location**: Any text (e.g., `New York`)
   - **Bio**: Any text (e.g., `Software engineer`)

**Example**:
```
Enter User ID: alice_johnson
Enter Name: Alice Johnson
Enter Age: 25
Enter Location: New York
Enter Bio: Software engineer and coffee enthusiast
```

**Validation Rules**:
- User ID: 3+ characters, alphanumeric + underscores
- Name: 2+ characters, letters + spaces
- Age: 13-120 years
- Location/Bio: Any text

### 🗑️ Removing Users (Option 2)

**Purpose**: Remove user profiles and all associated data.

**Steps**:
1. Select option **2** from main menu
2. Enter the User ID to remove
3. Confirm the action

**⚠️ Warning**: This action removes:
- User profile
- All friendships
- All friend requests
- All notifications

### ✏️ Updating Users (Option 3)

**Purpose**: Modify existing user profiles.

**Steps**:
1. Select option **3** from main menu
2. Enter the User ID to update
3. Enter new values (press Enter to keep current values)

**Example**:
```
Enter User ID to update: alice_johnson
Enter new Name (or press Enter to keep current): Alice Smith
Enter new Age (or -1 to keep current): 26
Enter new Location (or press Enter to keep current): California
Enter new Bio (or press Enter to keep current): Senior software engineer
```

### 👀 Viewing User Profiles (Option 4)

**Purpose**: Display detailed user information.

**Steps**:
1. Select option **4** from main menu
2. Enter the User ID to view

**Displayed Information**:
- User ID and name
- Age and location
- Biography
- Friend count
- Activity score
- Last activity time
- Account status

### 📋 Listing All Users (Option 5)

**Purpose**: View all users in the system.

**Steps**:
1. Select option **5** from main menu
2. View the complete user list

---

## Friend Management

### 🤝 Adding Friends (Option 6)

**Purpose**: Create bidirectional friendships between users.

**Steps**:
1. Select option **6** from main menu
2. Enter both User IDs
3. System creates mutual friendship

**Example**:
```
Enter first User ID: alice_johnson
Enter second User ID: bob_smith
```

**Requirements**:
- Both users must exist
- Users cannot be friends with themselves
- Friendship is bidirectional

### 🗑️ Removing Friends (Option 7)

**Purpose**: Remove friendships between users.

**Steps**:
1. Select option **7** from main menu
2. Enter both User IDs
3. System removes mutual friendship

### 📤 Sending Friend Requests (Option 8)

**Purpose**: Send friend requests to other users.

**Steps**:
1. Select option **8** from main menu
2. Enter your User ID
3. Enter target User ID
4. System sends notification

**Example**:
```
Enter your User ID: alice_johnson
Enter target User ID: charlie_brown
```

### ✅ Accepting Friend Requests (Option 9)

**Purpose**: Accept pending friend requests.

**Steps**:
1. Select option **9** from main menu
2. Enter sender's User ID
3. Enter your User ID
4. System creates friendship

### ❌ Rejecting Friend Requests (Option 10)

**Purpose**: Reject pending friend requests.

**Steps**:
1. Select option **10** from main menu
2. Enter sender's User ID
3. Enter your User ID
4. System removes request

### 👥 Viewing Friends (Option 11)

**Purpose**: Display all friends of a user.

**Steps**:
1. Select option **11** from main menu
2. Enter User ID
3. View friend list

### 🤝 Viewing Mutual Friends (Option 12)

**Purpose**: Find common friends between two users.

**Steps**:
1. Select option **12** from main menu
2. Enter both User IDs
3. View mutual friends list

---

## Graph Algorithms

### 🔍 Finding Shortest Path (Option 13)

**Purpose**: Find the minimum number of connections between two users.

**Steps**:
1. Select option **13** from main menu
2. Enter source User ID
3. Enter destination User ID
4. View the shortest path

**Example Output**:
```
Path from alice_johnson to eve_wilson:
1. alice_johnson → 2. bob_smith → 3. charlie_brown → 4. eve_wilson
Path length: 3 connections
```

**Algorithm**: Uses Breadth-First Search (BFS) for optimal shortest path.

### 🔗 Checking Connection (Option 14)

**Purpose**: Determine if two users are connected through any path.

**Steps**:
1. Select option **14** from main menu
2. Enter both User IDs
3. View connection status

**Example Output**:
```
✅ alice_johnson and eve_wilson are connected!
```

### 💡 Getting Friend Suggestions (Option 15)

**Purpose**: Get AI-powered friend recommendations.

**Steps**:
1. Select option **15** from main menu
2. Enter User ID
3. Enter number of suggestions (1-10)
4. View recommendations

**Algorithm**: Based on mutual connections and network proximity.

---

## Analytics & Insights

### 📊 Network Statistics (Option 16)

**Purpose**: View comprehensive network analytics.

**Displays**:
- Total users and connections
- Average degree
- Most popular users
- Least active users
- Network density metrics

### 🏆 Most Popular Users (Option 17)

**Purpose**: View users ranked by friend count.

**Steps**:
1. Select option **17** from main menu
2. Enter number of users to display (1-20)
3. View popularity ranking

**Ranking Criteria**: Number of friends (descending order).

### 😴 Least Active Users (Option 18)

**Purpose**: View users ranked by activity score.

**Steps**:
1. Select option **18** from main menu
2. Enter number of users to display (1-20)
3. View activity ranking

**Ranking Criteria**: Activity score (ascending order).

### 📈 Clustering Coefficient (Option 19)

**Purpose**: Measure how well-connected a user's friends are.

**Steps**:
1. Select option **19** from main menu
2. Enter User ID
3. View clustering coefficient

**Interpretation**:
- **0.0**: No friends are connected to each other
- **1.0**: All friends are connected to each other
- **0.5**: Half of possible connections exist

---

## Notifications

### 📧 Viewing Notifications (Option 20)

**Purpose**: View all notifications for a user.

**Steps**:
1. Select option **20** from main menu
2. Enter User ID
3. View notification list

**Notification Types**:
- Friend requests
- Friend accepted
- Friend removed
- Profile updates
- System messages

### ⚡ Processing Notifications (Option 21)

**Purpose**: Process and display all pending notifications.

**Steps**:
1. Select option **21** from main menu
2. System processes notification queue
3. View processed notifications

---

## Advanced Features

### ↩️ Undo Last Action (Option 22)

**Purpose**: Undo the most recent action.

**Steps**:
1. Select option **22** from main menu
2. System undoes last action
3. View confirmation message

**Supported Actions**:
- Add/remove users
- Add/remove friends
- Update user profiles

### ↪️ Redo Last Action (Option 23)

**Purpose**: Redo the most recently undone action.

**Steps**:
1. Select option **23** from main menu
2. System redoes last undone action
3. View confirmation message

### 🎯 Initialize Sample Data (Option 24)

**Purpose**: Load sample users and connections for testing.

**Steps**:
1. Select option **24** from main menu
2. System loads sample data
3. View confirmation message

**Sample Data Includes**:
- 5 sample users
- Several friendships
- Friend requests
- Notifications

### 🗑️ Clear All Data (Option 25)

**Purpose**: Remove all data from the system.

**Steps**:
1. Select option **25** from main menu
2. Type 'yes' to confirm
3. System clears all data

**⚠️ Warning**: This action removes ALL data permanently.

---

## Troubleshooting

### ❌ Common Issues

#### "User not found" Error
**Cause**: User ID doesn't exist in the system.
**Solution**: Check spelling and ensure user exists.

#### "Invalid input" Error
**Cause**: Input doesn't meet validation requirements.
**Solution**: Follow the validation rules provided.

#### "Already friends" Error
**Cause**: Users are already friends.
**Solution**: Check existing friendships first.

#### "No path found" Error
**Cause**: Users are not connected in the network.
**Solution**: Check if users are in the same connected component.

### 🔧 System Requirements

- **C++17** compatible compiler
- **CMake 3.10+** for building
- **Terminal/Console** for interaction
- **Memory**: 100MB+ available

### 📞 Getting Help

1. **Option 26**: Access built-in help system
2. **Option 27**: View about information
3. **Documentation**: Check README.md and docs/ folder
4. **Error Messages**: Read error descriptions carefully

---

## Tips & Best Practices

### 🎯 Effective Usage

#### 1. **Start with Sample Data**
- Always use option 24 first
- Explore features with existing data
- Understand system behavior

#### 2. **Use Descriptive User IDs**
- Use meaningful names (e.g., `alice_johnson`)
- Avoid special characters
- Keep consistent naming

#### 3. **Build Realistic Networks**
- Create meaningful friendships
- Test different network structures
- Explore various user types

#### 4. **Explore Analytics**
- Use network statistics regularly
- Monitor user activity
- Understand network growth

### 🚀 Advanced Techniques

#### 1. **Network Analysis**
- Use clustering coefficient to find tight-knit groups
- Analyze connected components
- Study network density

#### 2. **Algorithm Testing**
- Test shortest path with different distances
- Verify connectivity across components
- Validate friend suggestions

#### 3. **Performance Testing**
- Add many users to test scalability
- Create complex friendship networks
- Monitor system performance

### 💡 Pro Tips

1. **Use Undo/Redo**: Experiment freely with undo/redo
2. **Save Important Data**: Export data before major changes
3. **Test Edge Cases**: Try unusual inputs and scenarios
4. **Document Findings**: Keep notes on interesting patterns
5. **Share Networks**: Collaborate with others on network analysis

### 🎓 Learning Opportunities

#### Data Structures
- Observe hash table behavior
- Study heap operations
- Understand linked list traversal

#### Algorithms
- Trace BFS path finding
- Analyze DFS connectivity
- Study clustering calculations

#### System Design
- Understand modular architecture
- Learn about memory management
- Study error handling patterns

---

## 🎉 Conclusion

The Social Network Graph System provides a comprehensive platform for learning data structures and algorithms through practical application. By following this guide, you'll be able to:

- ✅ Manage users and friendships effectively
- ✅ Utilize advanced graph algorithms
- ✅ Analyze network properties and patterns
- ✅ Understand data structure implementations
- ✅ Explore real-world social network concepts

**Happy exploring! 🚀**

Remember: This system is designed for educational purposes and demonstrates professional software engineering practices. Use it to learn, experiment, and understand the power of well-designed data structures and algorithms.
