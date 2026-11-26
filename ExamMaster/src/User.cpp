// ============================================================
//  User.cpp  —  Implementation of the User base class
//
//  NOTE: Even though User is abstract, its non-pure functions
//  (constructor, destructor, getters, setters) still need
//  to be implemented here.
// ============================================================

#include "../include/User.h"
#include <iostream>

// --------------------------------------------------------
//  Default Constructor
//  Initializes all members to empty strings.
// --------------------------------------------------------
User::User() : userID(""), name(""), email(""), password("") {}

// --------------------------------------------------------
//  Parameterized Constructor — Initializer List Syntax
//  'userID(id)' is equivalent to: this->userID = id;
//  Initializer lists are preferred in C++ because they
//  initialize members BEFORE the constructor body runs.
// --------------------------------------------------------
User::User(std::string id, std::string n, std::string e, std::string p)
    : userID(id), name(n), email(e), password(p)
{
    // Constructor body is empty here — all work done in initializer list
}

// --------------------------------------------------------
//  Virtual Destructor
//  Even if empty, it must be defined when declared.
// --------------------------------------------------------
User::~User() {
    // Nothing to manually clean up (no raw pointers allocated)
}

// --------------------------------------------------------
//  Getters — return copies of the private/protected members
// --------------------------------------------------------
std::string User::getUserID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getEmail() const {
    return email;
}

// --------------------------------------------------------
//  Setters — allow controlled modification of members
// --------------------------------------------------------
void User::setName(std::string newName) {
    name = newName;
}

void User::setEmail(std::string newEmail) {
    email = newEmail;
}

void User::setPassword(std::string newPassword) {
    password = newPassword;
}
