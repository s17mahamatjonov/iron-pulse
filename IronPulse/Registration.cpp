#include "Registration.h"
#include "ui_Registration.h"
#include "GymManager.h"
#include "Member.h"
#include "Person.h"
#include "LoginWindow.h"
#include <QMessageBox>

using namespace std;
//constructor
Registration::Registration(GymManager* mgr, QWidget* parent)
    : QDialog(parent), manager(mgr) {
    setupUi(this);
    line_name->setFocus();
}
//destructor
Registration::~Registration() {};


//logic of final_register button
void Registration::on_button_final_register_clicked() {

    string n = line_name->text().toStdString();
    string s = line_surname->text().toStdString();
    string u = line_username->text().toStdString();
    string p = line_password->text().toStdString();
    double w = spin_weight->value();
    string g = combo_gender->currentText().toStdString();

    //validation
    if (n.empty() || s.empty() || u.empty() || p.empty()) {
        QMessageBox::warning(this, "Warning", "Please fill in all fields!");
        return;
    }

    if (!manager) return;

    //counting number of members to set and ID
    int memberCount = 0;
    for (Person* user : manager->getUsers()) {
        if (user && user->getRole() == "Member") {
            memberCount++;
        }
    }


    string num = to_string(memberCount + 1); //get number and change into string and set index to generate ID
    string letter(4 - num.length(), '0');  //set 0 to other places
    string id = "M" + letter + num;    // generate id
    manager->addUser(new Member(id, n, s, u, p, w, g));// and add to member list

    try {
        // saving into file
        manager->saveToTextFile("database.txt");

        // giving that the user registered successfully
        QMessageBox::information(this, "Successful",
            "You registered successfully!\nYour ID: " + QString::fromStdString(id));
        this->close();

        //after registered successfully opening login page
        LoginWindow* login = new LoginWindow(this->manager);
        login->setAttribute(Qt::WA_DeleteOnClose);
        login->show();
    }
    catch (const std::exception& e) {
        // if there is problem with writin into file giving error
        QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
    }
}

// logic of clear button
void Registration::on_button_clear_clicked() {
    line_name->clear();
    line_surname->clear();
    line_username->clear();
    line_password->clear();
    spin_weight->setValue(0.0);
    combo_gender->setCurrentIndex(0); //return combobox into 0 index which mean it did not show andy gender after clear button 
}

//logic of back button
void Registration::on_button_back_clicked() {
    //create new window login dynamicalyy
    LoginWindow* login = new LoginWindow(this->manager);
    //after exiting removing it from memory
    login->setAttribute(Qt::WA_DeleteOnClose);

    // show login
    login->show();

    // close this window
    this->close();
}