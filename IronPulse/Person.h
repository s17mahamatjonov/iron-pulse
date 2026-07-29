#pragma once 

#include <string>
using namespace std;

class Person {
protected:
    string id;
    string name;
    string surname;
    string username;
    string password;
    string role;

public:
//Constructor
    Person(std::string id, std::string n, std::string s, std::string u, std::string p, std::string r)
        : id(id), name(n), surname(s), username(u), password(p), role(r) {}

    // virtual destructor which means memory is clean in polymorphizm
    virtual ~Person() {}

    // get functions
    string getId() const 
    { 
        return id; }

    string getName() const 
    { 
        return name; 
    }
    string getSurname() const { 
        return surname;
    }
    string getUsername() const { 
        return username; 
    }
    string getPassword() const { 
        return password; 
    }
    string getRole() const { 
        return role; 
    }


    virtual string toString() const = 0;  // virtual function to change all  attributes of object into one string
};