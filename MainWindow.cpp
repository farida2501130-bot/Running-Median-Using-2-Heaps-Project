#include "MainWindow.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QStringList>

static QString medianToText(double median) {
    if (median == (long long)median)
        return QString::number(median, 'f', 0);
    return QString::number(median, 'f', 1);
}

static QString vectorToText(const vector<int>& v) {
    QStringList parts;
    for (size_t i = 0; i < v.size(); i++)
        parts << QString::number(v[i]);
    return "[" + parts.join(", ") + "]";
}

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Running Median Finder");
    resize(560, 480);

    input = new QLineEdit;
    input->setPlaceholderText("Enter an integer");

    output = new QPlainTextEdit;
    output->setReadOnly(true);

    QPushButton* insertButton = new QPushButton("Insert");
    QPushButton* clearButton = new QPushButton("Clear");
    QPushButton* medianButton = new QPushButton("Median");
    QPushButton* maxHeapButton = new QPushButton("Max-Heap");
    QPushButton* minHeapButton = new QPushButton("Min-Heap");
    QPushButton* sortedButton = new QPushButton("Sorted");
    QPushButton* countButton = new QPushButton("Count");
    QPushButton* saveButton = new QPushButton("Save to file");
    QPushButton* loadButton = new QPushButton("Load from file");

    QHBoxLayout* inputRow = new QHBoxLayout;
    inputRow->addWidget(new QLabel("Number:"));
    inputRow->addWidget(input, 1);
    inputRow->addWidget(insertButton);
    inputRow->addWidget(clearButton);

    QHBoxLayout* actionRow = new QHBoxLayout;
    actionRow->addWidget(medianButton);
    actionRow->addWidget(maxHeapButton);
    actionRow->addWidget(minHeapButton);
    actionRow->addWidget(sortedButton);
    actionRow->addWidget(countButton);

    QHBoxLayout* fileRow = new QHBoxLayout;
    fileRow->addWidget(saveButton);
    fileRow->addWidget(loadButton);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(inputRow);
    mainLayout->addLayout(actionRow);
    mainLayout->addLayout(fileRow);
    mainLayout->addWidget(output, 1);

    connect(insertButton, &QPushButton::clicked, this, &MainWindow::insertNumber);
    connect(input, &QLineEdit::returnPressed, this, &MainWindow::insertNumber);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearAll);
    connect(medianButton, &QPushButton::clicked, this, &MainWindow::showMedian);
    connect(maxHeapButton, &QPushButton::clicked, this, &MainWindow::showMaxHeap);
    connect(minHeapButton, &QPushButton::clicked, this, &MainWindow::showMinHeap);
    connect(sortedButton, &QPushButton::clicked, this, &MainWindow::showSorted);
    connect(countButton, &QPushButton::clicked, this, &MainWindow::showCount);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveToFile);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadFromFile);

    log("Welcome! Type an integer and press Insert.");
    input->setFocus();
}

void MainWindow::log(const QString& text) {
    output->appendPlainText(text);
}

void MainWindow::insertNumber() { 
    bool ok = false;//بنعمل Boolean Variable علشان نعرف إذا تحويل النص إلى رقم نجح
    int number = input->text().trimmed().toInt(&ok);//text - تجيب النص المكتوب.
   // -trimmed() : تشيل المسافات الزائدة.
       // - toInt() : تحوّل النص إلى Integer.
       // - &ok : تعرفنا إذا التحويل نجح.

    if (!ok) {
        log("Invalid input. Please enter a whole number (e.g. 25 or -8).");
        input->setFocus();
        return;
    }
    //لو الرقم صحيح
    finder.addNumber(number);//هنا بنبعت الرقم للـ RunningMedianFinder
    log("Inserted " + QString::number(number) +
        ". Current median = " + medianToText(finder.getMedian()));//بنطلب حساب الـ Median الجديد

    input->clear();
    input->setFocus();
}

void MainWindow::clearAll() {
    finder.clear();
    output->clear();
    log("Cleared. All numbers were removed.");
    input->setFocus();
}

void MainWindow::showMedian() {
    if (finder.isEmpty())
        log("No numbers inserted yet, so there is no median.");
    else
        log("Current median = " + medianToText(finder.getMedian()));
}

void MainWindow::showMaxHeap() {
    log("Max-Heap (lower half), size " + QString::number(finder.maxHeapSize()));

    if (finder.maxHeapEmpty())
        log("  Top (maximum)       : (empty)");
    else
        log("  Top (maximum)       : " + QString::number(finder.maxHeapTop()));

    log("  Largest -> smallest : " + vectorToText(finder.getMaxHeapDescending()));
}

void MainWindow::showMinHeap() {
    log("Min-Heap (upper half), size " + QString::number(finder.minHeapSize()));

    if (finder.minHeapEmpty())
        log("  Top (minimum)       : (empty)");
    else
        log("  Top (minimum)       : " + QString::number(finder.minHeapTop()));

    log("  Smallest -> largest : " + vectorToText(finder.getMinHeapAscending()));
}

void MainWindow::showSorted() {
    if (finder.isEmpty())  
        //بتتأكد إذا البرنامج فاضي
        log("No numbers inserted yet."); 
    else
        log("Sorted numbers: " + vectorToText(finder.getAllSorted()));//بتجيب كل الأرقام مرتبة من الأصغر للأكبر
}

void MainWindow::showCount() {
    log("Total elements inserted: " + QString::number(finder.getTotalCount()));
}

void MainWindow::saveToFile() {
    if (finder.isEmpty()) {
        log("Nothing to save yet.");
        return;
    }

    QString path = QFileDialog::getSaveFileName(this, "Save numbers",
        "numbers.txt", "Text files (*.txt)");
    if (path.isEmpty()) return;

    if (finder.saveToFile(path.toStdString()))
        log("Saved " + QString::number(finder.getTotalCount()) + " numbers to " + path);
    else
        log("Could not write to that file.");
}

void MainWindow::loadFromFile() {
    QString path = QFileDialog::getOpenFileName(this, "Load numbers",
        "", "Text files (*.txt)");
    if (path.isEmpty()) return;

    int count = 0;
    if (finder.loadFromFile(path.toStdString(), &count)) {
        log("Loaded " + QString::number(count) + " numbers from " + path);
        if (!finder.isEmpty())
            log("Current median = " + medianToText(finder.getMedian()));
    }
    else {
        log("Could not open that file.");
    }
}