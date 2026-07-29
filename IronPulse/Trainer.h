#pragma once 
#include <string>
#include "Person.h"
using namespace std;


class Trainer : public Person {
public:
//constructor
    Trainer(string id,string n,string s,string u,string p)
        : Person(id, n, s, u, p, "Trainer") {}


    string toString() const override {
        return id + "|" + name + "|" + surname + "|" + username + "|" + password + "|" + role + "|0.0|None";
    }
};