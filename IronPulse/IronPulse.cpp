#include "IronPulse.h"
#include "ui_IronPulse.h"
#include "LoginWindow.h"
#include "GymManager.h"
#include "Member.h"
#include "Trainer.h"
#include <QMessageBox>

using namespace std;
//constructor
IronPulse::IronPulse(GymManager* mgr, Person* user, QWidget* parent)
    : QMainWindow(parent), manager(mgr), currentUser(user) {

    setupUi(this);


    connect(table_members, &QTableWidget::itemSelectionChanged, this, &IronPulse::on_table_members_itemSelectionChanged);

    // giving welcome message based on their name
    if (currentUser) {
        label_welcome->setText("Welcome, " + QString::fromStdString(currentUser->getName()));
    }

    if (currentUser && currentUser->getRole() == "Member") {

        Member* m = dynamic_cast<Member*>(currentUser);
        if (m) {
            // give user info
            label_user_info->setText(QString::fromStdString("[ID: " + m->getId() + "] | Gender: " + m->getGender() + " | Weight: " + to_string(m->getWeight()).substr(0, 4) + " kg"));

            // giving ppl plan based on their weight and gender
            label_ppl->setText(QString::fromStdString(generate_ppl_plan(m->getWeight(), m->getGender())));
        }
        // hiding widgets when member is logged in
        line_search->hide();
        table_members->hide();
        spin_weight->hide();
        button_update->hide();
        button_delete->hide();
    }
    // if user is trainer
    else {
        label_ppl->hide(); //hiding ppl plan for trainer
        label_user_info->setText("Trainer");

        // because no one is selected hide editin widgets
        spin_weight->hide();
        button_update->hide();
        button_delete->hide();

        //adjusting table rows into window
        table_members->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
        table_members->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        table_members->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
        table_members->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);

        // loading all members into table
        loadTable();
    }
}

//destructor
IronPulse::~IronPulse() {};


//loading member into table
void IronPulse::loadTable(string filter) {
    if (!manager) return;
    table_members->setRowCount(0); // before recreating table clear it
    int row = 0;


    for (Person* p : manager->getUsers()) {
        if (p && p->getRole() == "Member") {
            Member* m = dynamic_cast<Member*>(p);
            if (!m) continue;

            string fullName = m->getName() + " " + m->getSurname();
            string id = m->getId();

            // if filtring does not match go on
            if (!filter.empty()) {
                if (fullName.find(filter) == string::npos && id.find(filter) == string::npos) {
                    continue;
                }
            }

            // put into table
            table_members->insertRow(row);
            table_members->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(m->getId())));
            table_members->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(fullName)));
            table_members->setItem(row, 2, new QTableWidgetItem(QString::number(m->getWeight(), 'f', 1)));
            table_members->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(m->getGender())));
            row++;
        }
    }
}

// when member selected
void IronPulse::on_table_members_itemSelectionChanged() {
    int currentRow = table_members->currentRow();
    if (currentRow >= 0 && table_members->item(currentRow, 0) != nullptr) {
        spin_weight->show();
        button_update->show();
        button_delete->show();
        // put weight of member selected into spinbox when selected
        spin_weight->setValue(table_members->item(currentRow, 2)->text().toDouble());
    }
}

// logic of update button
void IronPulse::on_button_update_clicked() {
    int row = table_members->currentRow();
    if (row < 0 || !manager) return;

    // Give approve box
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Approve", "Do you want to update weight of member?",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply == QMessageBox::No) return;

    // get id of selected user
    string id = table_members->item(row, 0)->text().toStdString();
    for (Person* p : manager->getUsers()) {
        if (p && p->getId() == id) {
            Member* m = dynamic_cast<Member*>(p);
            if (m) {
                //set new weight into member
                m->setWeight(spin_weight->value());
                try {
                    // Saving to file
                    manager->saveToTextFile("database.txt");
                    //stop signals to avoid erros
                    table_members->blockSignals(true);
                    loadTable();
                    table_members->blockSignals(false);

                    QMessageBox::information(this, "Successful", "Weight and PPL plan is updated");
                }
                catch (const std::exception& e) {
                    //Stop signals to avoid errors
                    table_members->blockSignals(false);
                    QMessageBox::critical(this, "Error", e.what());
                }
            }
            break; 
        }
    }
}

// logic of delete button
void IronPulse::on_button_delete_clicked() {
    int row = table_members->currentRow();
    if (row < 0 || !manager) return;

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Approve", "Do you want to delete member?", QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::No) return;

    string id = table_members->item(row, 0)->text().toStdString();
    try {
        //
        if (manager->deleteUser(id)) {
            manager->saveToTextFile("database.txt");
            loadTable();
            spin_weight->hide();
            button_update->hide();
            button_delete->hide();
            QMessageBox::information(this, "Deleted", "Member deleted Successfully");
        }
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

// realtime searching when typed 
void IronPulse::on_line_search_textChanged(const QString& arg1) {
    loadTable(arg1.toStdString());
}

// logic of logout window
void IronPulse::on_button_logout_clicked() {
    LoginWindow* login = new LoginWindow(this->manager);
    login->setAttribute(Qt::WA_DeleteOnClose); // when window is closed remove from memory 
    login->show();
    this->close();
}

// based on gender and weight give ppl plan
string IronPulse::generate_ppl_plan(double weight, const string& gender) {
    string plan = "";

    //ppl plan algorithm
    if (gender == "Male") {
        if (weight < 70) {
            int minCalories = int(weight * 40);

            plan += "🏋️‍♂️ PPL MASS PROGRAM (For mens to gain mass)\n";
            plan += "--------------------------------------------------\n";
            plan += "💪 PUSH (Chest/s): Heavy Bench Press | 4 Set x 6-8  (With maximum weight)\n";
            plan += "🚀 PULL (Back and biceps): Barbell Deadlift | 3 Set x 5 \n";
            plan += "🍗 LEGS (Leg): Barbell Squats | 4 Set x 6-8 \n";
            plan += "⏳ INTENSIVITY:Take rest 2 3 minutes between each repetion\n";
            plan += "🏃 CARDIO: Each week (not to loose weight)\n";
            plan += "🎯 DIET: To gain muscle mass" + to_string(minCalories) + " eat.";
        }
        else {
            int waterIntake = int(weight * 0.04);

            plan += "⚡ PPL CUT PROGRAM (Loosing fat)\n";
            plan += "--------------------------------------------------\n";
            plan += "💪 PUSH: Incline Dumbbell Press | 4 Set x 12-15 \n";
            plan += "🚀 PULL: Seated Cable Rows & Pull-ups | 4 Set x 12 (for each leg)\n";
            plan += "🍗 LEGS: Bulgarian Split Squats | 3 Set x 12(for each leg) \n";
            plan += "⏳ INTENSIVITY:After exercise take rest 20 30 seconds(To keep high pulse)\n";
            plan += "🏃 CARDIO: After each day run 25-30 minutes\n";
            plan += "🎯 DIET: Deacrease uglevod,take" + to_string(waterIntake) + " litres of water each day.";
        }
    }
    else {
        if (weight < 55) {
            plan += "🌸 PPL TONING PROGRAM \n";
            plan += "--------------------------------------------------\n";
            plan += "💪 PUSH: Dumbbell Shoulder Press | 3 Set x 12\n";
            plan += "🚀 PULL: Lat Pulldown & Hyperextension | 3 Set x 12 \n";
            plan += "🍗 LEGS: Smith Machine Hip Thrusts \n";
            plan += "⏳ Intensivity: Take rest 60 90 seconds\n";
            plan += "🏃 Cardio: Each week run 30 minutes \n";
            plan += "🎯 Goal:Not to gain mass making good shape ";
        }
        else {
            plan += "💦 PPL CARDIO & SLIMMING (Loosing weight)\n";
            plan += "--------------------------------------------------\n";
            plan += "💪 PUSH: Light Chest Flyes & Push-ups | 3 Set x 15 \n";
            plan += "🚀 PULL: Bodyweight Inverted Rows | 3 Set x 15 \n";
            plan += "🍗 LEGS: Goblet Squats & Lunges | 4 Set x 15 \n";
            plan += "⏳ Intensivity: Take rest 45 50 seconds\n";
            plan += "🏃 Cardio:After each day run 25 30 minutes\n";
            plan += "🎯 Diet:Remove carbohydrates,sweets";
        }
    }

    return plan;
}