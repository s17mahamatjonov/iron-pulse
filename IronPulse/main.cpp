
#include <QApplication>
#include "LoginWindow.h"
#include "GymManager.h"
#include "Trainer.h"
#include "Person.h"

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);
    GymManager manager;
    try {
        manager.loadFromTextFile("database.txt");
    }
    catch (...) {
    }


    LoginWindow w(&manager);
    w.show(); // showing login window

    return a.exec();
}