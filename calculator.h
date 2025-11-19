//
// Created by gamakor on 11/18/25.
//

#ifndef CALCULATOR_CALCULATOR_H
#define CALCULATOR_CALCULATOR_H

#include <QMainWindow>


QT_BEGIN_NAMESPACE

namespace Ui {
    class Calculator;
}

QT_END_NAMESPACE

class Calculator : public QMainWindow {
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);

    ~Calculator() override;

private:
    Ui::Calculator *ui;
private slots:
    void NumPressed();
    void MathButtonPressed();
    void EqualPressed();
    void ChangeNumberSignPressed();
    void AddMemPressed();
    void SubMemPressed();
    void GetMemPressed();
    void ClearPressed();

};


#endif //CALCULATOR_CALCULATOR_H