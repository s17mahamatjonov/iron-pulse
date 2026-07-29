#pragma once

#include <QDialog>
#include "GymManager.h"
#include "ui_Registration.h" 

class Registration : public QDialog, private Ui::RegistrationClass {
    Q_OBJECT
public:
    //constructor
    Registration(GymManager* mgr, QWidget* parent=nullptr);
    //destructor
    ~Registration();


private slots:
    void on_button_final_register_clicked();
    void on_button_clear_clicked();
    void on_button_back_clicked();

private:
    GymManager* manager; // gym manager  pointer
};