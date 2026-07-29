#include "GymManager.h"
#include "Member.h"
#include "Trainer.h"
#include <fstream>
#include <stdexcept>

using namespace std;

// definiton of clearAll function
void GymManager::clearAll() {
    for (Person* p : users) {
        delete p; 
    }
    users.clear(); 
}

// Function definiton of adduser 
void GymManager::addUser(Person* p) {
    users.push_back(p);
}

//definiton of deleteUser
bool GymManager::deleteUser(const string& id) {
    for (int i = 0; i < users.size(); ++i) {
        if (users[i] != nullptr && users[i]->getId() == id) {
            delete users[i];              
            users.erase(users.begin() + i);
            return true;                   
        }
    }
    return false;
}

//getter to get all date 
const vector<Person*>& GymManager::getUsers() const {
    return users;
}

// saving into file 
void GymManager::saveToTextFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Error while openign!");
    }

    for (Person* p : users) {
        if (p) {
            file << p->toString() << "\n"; 
        }
    }
    file.close();
}

// reading from file
void GymManager::loadFromTextFile(const string& filename) {
    ifstream file(filename); 
    if (!file.is_open()) return; 

    clearAll(); 
    string line;

    
    while (getline(file, line)) {
        if (line.empty()) continue;

        string id, name, surname, username, password, role, weightStr, gender;
        size_t start = 0;
        size_t end = line.find('|');

        // extractin id part
        id = line.substr(start, end - start);

        //extractin name part
        start = end + 1;
        end = line.find('|', start);
        name = line.substr(start, end - start);

        //extracting surname
        start = end + 1;
        end = line.find('|', start);
        surname = line.substr(start, end - start);

        // username
        start = end + 1;
        end = line.find('|', start);
        username = line.substr(start, end - start);

        // password
        start = end + 1;
        end = line.find('|', start);
        password = line.substr(start, end - start);

        // Rolw
        start = end + 1;
        end = line.find('|', start);
        role = line.substr(start, end - start);

        // weight
        start = end + 1;
        end = line.find('|', start);
        weightStr = line.substr(start, end - start);

        // gender
        start = end + 1;
        gender = line.substr(start);

        // based on the role save into container
        if (role == "Trainer") {
            users.push_back(new Trainer(id, name, surname, username, password));
        }
        else if (role == "Member") {
            double weight = stod(weightStr);  //changing weight into double 
            users.push_back(new Member(id, name, surname, username, password, weight, gender));
        }
    }
    file.close(); 
}