#pragma once 

#include <string>
#include "Person.h" 
using namespace std;
class Member : public Person {
private:
    double weight;        
    string gender;  

public:
    //constructor
    Member(string id, string n,string s,string u,string p, double w,string g)
        : Person(id, n, s, u, p, "Member"), weight(w), gender(g) {}

    //set and get functions
    void setWeight(double w) 
    { 
        weight = w;}


    double getWeight() const 
    { 
        return weight; 
    }

    string getGender() const 
    { 
        return gender; 
    }


    string toString() const override {
        return id + "|" + name + "|" + surname + "|" + username + "|" + password + "|" + role + "|" + to_string(weight) + "|" + gender;
    } // overrided virtual fuction toString
};