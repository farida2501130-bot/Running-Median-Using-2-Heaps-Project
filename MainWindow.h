#pragma once  //بيمنع تكرار قراءة نفس الـ Header File أكتر من مرة

#include <QWidget>  //علشان نقدر نعمل GUI Window
#include "RunningMedianFinder.h" //ـ GUI تقدر تستخدم Class المسؤول عن حساب الـ Median.

class QLineEdit; //مكان كتابة الرقم.
class QPlainTextEdit; //مكان عرض النتائج

class MainWindow : public QWidget { //ben3mel class esmha main window
    //public QWidget معناها إن MainWindow بتعمل Inheritance من QWidget.
public:
    explicit MainWindow(QWidget* parent = nullptr); // constructor
    //بيشتغل تلقائيًا لما نعمل Object من MainWindow.
private:
    void insertNumber();
    void clearAll();
    void showMedian();
    void showMaxHeap();
    void showMinHeap();
    void showSorted();
    void showCount();
    void saveToFile();
    void loadFromFile();
    void log(const QString& text);

    RunningMedianFinder finder;  //Object بيتعامل مع الـ two heaps
    QLineEdit* input; //	مكان المستخدم يدخل الرقم
    QPlainTextEdit* output; //مكان عرض النتائج
};
