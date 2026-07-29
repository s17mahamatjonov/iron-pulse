#pragma once 

#include <vector>
#include <string>
#include "Person.h"
using namespace std;

class GymManager {
private:
    // To save all Person dynamicly as a pointer
    vector<Person*> users;

public:
    // Constructor and Destructor
    GymManager() {};
    ~GymManager() {
        clearAll();
    }
    // Adding user 
    void addUser(Person* p);

    //deleting user
    bool deleteUser(const string& id);

    // get function to get all data
    const vector<Person*>& getUsers() const;

    // cleaning memory
    void clearAll();

    // savvae to text file
    void saveToTextFile(const string& filename);

    // func to load from file
    void loadFromTextFile(const string& filename);
};

