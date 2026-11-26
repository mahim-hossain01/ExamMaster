// ============================================================
//  User.h  —  Abstract Base Class for all system users
//
//  PURPOSE:
//    Defines the common interface and shared data for every
//    user in ExamMaster (Student or Admin).
//    Because it has pure virtual functions, you CANNOT create
//    a User object directly — it is an abstract class.
// ============================================================

#ifndef USER_H      // Include guard: prevents this file from being
#define USER_H      // included more than once during compilation.

#include <string>   // We use std::string for names, emails, etc.

class User {
protected:
    // --------------------------------------------------------
    //  Protected data members
    //  'protected' means: accessible in this class AND in
    //  derived classes (Student, Admin), but NOT from outside.
    // --------------------------------------------------------
    std::string userID;
    std::string name;
    std::string email;
    std::string password;

public:
    // --------------------------------------------------------
    //  Default Constructor (needed by derived class default ctors)
    // --------------------------------------------------------
    User();

    // --------------------------------------------------------
    //  Parameterized Constructor
    //  Initializes all four data members using an initializer list.
    // --------------------------------------------------------
    User(std::string id, std::string n, std::string e, std::string p);

    // --------------------------------------------------------
    //  Pure Virtual Functions
    //  The '= 0' makes this class ABSTRACT.
    //  Every derived class MUST override these functions.
    // --------------------------------------------------------
    virtual void login()            = 0;   // How each user logs in
    virtual void displayDashboard() = 0;   // What each user sees after login

    // --------------------------------------------------------
    //  Virtual Destructor
    //  ALWAYS use a virtual destructor in a base class with
    //  virtual functions. This ensures the correct destructor
    //  is called when deleting via a base class pointer.
    // --------------------------------------------------------
    virtual ~User();

    // --------------------------------------------------------
    //  Getters (Accessor functions)
    //  'const' at the end means: this function does NOT
    //  modify any member variables.
    // --------------------------------------------------------
    std::string getUserID()   const;
    std::string getName()     const;
    std::string getEmail()    const;

    // --------------------------------------------------------
    //  Setters (Mutator functions)
    //  Used to safely update private/protected data.
    // --------------------------------------------------------
    void setName(std::string newName);
    void setEmail(std::string newEmail);
    void setPassword(std::string newPassword);
};

#endif // USER_H
