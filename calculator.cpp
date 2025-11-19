//
// Created by gamakor on 11/18/25.
//

// You may need to build the project (run Qt uic code generator) to get "ui_Calculator.h" resolved

#include "calculator.h"

#include <QPushButton>

#include "ui_calculator.h"
#include <QRegularExpression>
#include "cmake-build-debug/Calculator_autogen/include/ui_calculator.h"

double calcVal = 0.0;
double memVal = 0.0;
bool divTrigger = false;
bool multTrigger = false;
bool addTrigger = false;
bool subTrigger = false;


Calculator::Calculator(QWidget *parent) : QMainWindow(parent), ui(new Ui::Calculator) {
    ui->setupUi(this);

    ui->Display->setText(QString::number(calcVal));
    QPushButton *numButtons[10];
    for (int i = 0; i < 10; i++) {
        QString butName = "Button" + QString::number(i);
        numButtons[i] = Calculator::findChild<QPushButton *>(butName);
        connect(numButtons[i], SIGNAL(clicked()), this, SLOT(NumPressed()));
    }
    connect(ui->Add, SIGNAL(clicked()), this, SLOT(MathButtonPressed()));
    connect(ui->Subtract, SIGNAL(clicked()), this, SLOT(MathButtonPressed()));
    connect(ui->Multiply, SIGNAL(clicked()), this, SLOT(MathButtonPressed()));
    connect(ui->Divide, SIGNAL(clicked()), this, SLOT(MathButtonPressed()));
    connect(ui->Equal, SIGNAL(clicked()), this, SLOT(EqualPressed()));
    connect(ui->ChangeSign, SIGNAL(clicked()), this, SLOT(ChangeNumberSignPressed()));
    connect(ui->MemAdd, SIGNAL(clicked()), this, SLOT(AddMemPressed()));
    connect(ui->MemSub, SIGNAL(clicked()), this, SLOT(SubMemPressed()));
    connect(ui->MemGet, SIGNAL(clicked()), this, SLOT(GetMemPressed()));
    connect(ui->Clear, SIGNAL(clicked()), this, SLOT(ClearPressed()));

}

Calculator::~Calculator() {
    delete ui;
}

void Calculator::NumPressed() {
    QPushButton *button = (QPushButton *)sender();
    QString buttonVal = button->text();
    QString displayVal = ui->Display->text();
    if (displayVal == "0") {
        ui->Display->setText(buttonVal);
    } else {
        QString newVal = displayVal + buttonVal;
        double newValDouble = newVal.toDouble();
        ui->Display->setText(QString::number(newValDouble,'g', 16));
    }
}

void Calculator::MathButtonPressed() {
    divTrigger = false;
    multTrigger = false;
    addTrigger = false;
    subTrigger = false;

    QString displayVal = ui->Display->text();
    calcVal = displayVal.toDouble();

    QPushButton *button = (QPushButton *)sender();
    QString buttonVal = button->text();

    if (QString::compare(buttonVal, "/",Qt::CaseInsensitive) == 0) {
        divTrigger = true;
    } else if (QString::compare(buttonVal, "*",Qt::CaseInsensitive) == 0) {
        multTrigger = true;
    } else if (QString::compare(buttonVal, "+",Qt::CaseInsensitive) == 0) {
        addTrigger = true;
    } else  {
        subTrigger = true;
    }
    ui->Display->setText("");


}

void Calculator::EqualPressed() {
    double solutionVal = 0.0;
    QString displayVal = ui->Display->text();
    if (divTrigger) {
        solutionVal = calcVal / displayVal.toDouble();
        ui->Display->setText(QString::number(solutionVal));
    } else if (multTrigger) {
        solutionVal = calcVal * displayVal.toDouble();
    } else if (addTrigger) {
        solutionVal = calcVal + displayVal.toDouble();
    } else {
        solutionVal = calcVal - displayVal.toDouble();
    }
    calcVal = solutionVal;
    ui->Display->setText(QString::number(solutionVal));
}

void Calculator::ChangeNumberSignPressed() {
    QString displayVal = ui->Display->text();
    QRegularExpression reg("[-]?[0-9.]*");
    QRegularExpressionMatch match = reg.match(displayVal);
    if(match.hasMatch()) {
        double dblDisplayVal = displayVal.toDouble();
        double dblDisplayValSign = -1 * dblDisplayVal;
        ui->Display->setText(QString::number(dblDisplayValSign));
    }
}

void Calculator::AddMemPressed() {
    QString displayVal = ui->Display->text();
    double dblDisplayVal = displayVal.toDouble();
    memVal += dblDisplayVal;
}

void Calculator::SubMemPressed() {
    QString displayVal = ui->Display->text();
    double dblDisplayVal = displayVal.toDouble();
    memVal -= dblDisplayVal;
}

void Calculator::GetMemPressed() {
    double dblDisplayValSign = memVal;
    ui->Display->setText(QString::number(dblDisplayValSign));
}

void Calculator::ClearPressed() {
    calcVal = 0.0;
    ui->Display->setText("0");
}
