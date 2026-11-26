// ============================================================
//  Admin.h  —  Admin class declaration
//
//  PURPOSE:
//    Represents an administrator who manages the system:
//    adds/removes questions, manages students, views rankings.
//    Inherits from User (public inheritance).
// ============================================================

#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"   // Admin IS-A User

class Admin : public User {
private:
    // --------------------------------------------------------
    //  Admin-specific data
    // --------------------------------------------------------
    std::string adminLevel;   // e.g., "Super Admin", "Moderator"

public:
    // --------------------------------------------------------
    //  Default Constructor
    //  Required by DynamicArray<Admin>.
    // --------------------------------------------------------
    Admin();

    // --------------------------------------------------------
    //  Parameterized Constructor
    // --------------------------------------------------------
    Admin(std::string id, std::string n, std::string e,
          std::string p, std::string level = "Admin");

    // --------------------------------------------------------
    //  Overriding pure virtual functions from User
    // --------------------------------------------------------
    void login()            override;
    void displayDashboard() override;

    // --------------------------------------------------------
    //  Admin-specific placeholder functions
    //  These will be fully implemented in later phases.
    // --------------------------------------------------------
    void manageQuestions();  // Add, edit, delete MCQ questions
    void manageStudents();   // View, add, or remove students
    void viewLeaderboard();  // See top-scoring students

    // --------------------------------------------------------
    //  Getter
    // --------------------------------------------------------
    std::string getAdminLevel() const;
    std::string getPassword()   const;   // Needed for file saving

    // --------------------------------------------------------
    //  File serialization
    //  Format: ID|NAME|EMAIL|PASSWORD|LEVEL
    // --------------------------------------------------------
    std::string toFileString() const;

    // --------------------------------------------------------
    //  Destructor
    // --------------------------------------------------------
    ~Admin() override;
};

#endif // ADMIN_H
