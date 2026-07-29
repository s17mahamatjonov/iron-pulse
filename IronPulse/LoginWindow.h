#pragma once

#include <QMainWindow>
#include "GymManager.h"   
#include "ui_LoginWindow.h" 

class LoginWindow : public QMainWindow, private Ui::LoginWindowClass {
    Q_OBJECT 

public:
    //constructor which takes gym manager pointer and parent window
    LoginWindow(GymManager* manager, QWidget* window=nullptr);
    //destructor
    ~LoginWindow();

private slots:
    void on_button_login_clicked();
    void on_button_register_clicked();

private:
    GymManager* manager;  // gym manager pointer
};