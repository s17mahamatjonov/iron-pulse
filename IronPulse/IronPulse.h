#pragma once 

#include <QMainWindow>
#include "ui_IronPulse.h"
#include <string>
#include "GymManager.h"   
#include "Person.h"  
#include "Member.h"
using namespace std;

class IronPulse : public QMainWindow, private Ui::IronPulseClass{
    Q_OBJECT

public:
    //constructor and destructor
    IronPulse(GymManager* mgr, Person* user, QWidget* parent=nullptr);
    ~IronPulse();

private slots:
    //slots
    void on_button_update_clicked();
    void on_button_delete_clicked();
    void on_line_search_textChanged(const QString& arg1);
    void on_button_logout_clicked();
    void on_table_members_itemSelectionChanged();

private:

    GymManager* manager;     // Pointer to gym manager
    Person* currentUser;     //Pointer to current logged user

    //function to load member to table
    void loadTable(string filter = "");

    // function to load ppl plan based on weight and gender
    string generate_ppl_plan(double weight, const std::string& gender);
};