#include "LoginWindow.h"
#include "ui_LoginWindow.h"
#include "IronPulse.h"
#include "Registration.h"
#include "GymManager.h"
#include "Person.h"
#include <QMessageBox>

using namespace std;
//constructor definiton
LoginWindow::LoginWindow(GymManager* manager, QWidget* window)
    : QMainWindow(window), manager(manager) {

    setupUi(this);

    if (!manager) {
        manager = new GymManager();
        try {
            manager->loadFromTextFile("database.txt");
        }
        catch (...) {}
    }
}

//destructor
LoginWindow::~LoginWindow() {}


// logic of button login
void LoginWindow::on_button_login_clicked() {
    string u = line_username->text().toStdString();
    string p = line_password->text().toStdString();

    // checking wheter all fields is completed
    if (u.empty() || p.empty()) {
        QMessageBox::warning(this, "Warning", "Please enter username and password!");
        return;
    }

    Person* foundUser = nullptr; // pointer to save found users

    // Searching member
    for (Person* user : manager->getUsers()) {
        if (user && user->getUsername() == u && user->getPassword() == p) {
            foundUser = user;
            break;            
        }
    }

    //if user found
    if (foundUser) {
        QMessageBox::information(this, "Successful", "Welcome, " + QString::fromStdString(foundUser->getName()));
        IronPulse* dashboard = new IronPulse(manager, foundUser);
        dashboard->setAttribute(Qt::WA_DeleteOnClose); 
        dashboard->show();                            
        this->close();
    }
    else {
        //If user not found
        QMessageBox::critical(this, "Error", "Username or Password incorrect!");
    }
}

//logic of register button 
void LoginWindow::on_button_register_clicked() {
    if (!manager) 
        return;

    // next window dynamically 
    Registration* reg = new Registration(manager, nullptr);

    reg->setAttribute(Qt::WA_DeleteOnClose);// clearing window

    reg->show();// showing  new window

    //closing  window fully
    this->close();
}