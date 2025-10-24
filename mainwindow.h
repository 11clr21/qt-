#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QKeyEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event);

private slots:

    void on_digitButton_clicked();

    void on_Bt_back_clicked();

    void on_Bt_C_clicked();

    void on_Bt_CE_clicked();

    void on_Bt_add_clicked();

    void on_operatorButton_clicked();

    void on_Bt_equal_clicked();

    void on_Bt_add_min_clicked();

    void on_Bt_x2_clicked();

    void on_Bt_2x_clicked();

    void on_Bt_1x_clicked();

    void on_Bt_percent_clicked();

private:
    Ui::MainWindow *ui;
    QString currentInput;
    QString previousOperand;
    QString operatorSymbol;
    QString buttonText;
    bool isNewInput;
};

#endif // MAINWINDOW_H
