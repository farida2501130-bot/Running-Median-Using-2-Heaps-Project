#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);//بينشئ QApplication Object علشان يدير تطبيق Qt

    MainWindow window; //بينشئ QApplication Object علشان يدير تطبيق Qt
    window.show();//بيظهر الـ Window على الشاشة

    return app.exec();// beybda2 event loop يعني البرنامج يفضل مستني المستخدم يضغط Buttons أو يدخل بيانات
}