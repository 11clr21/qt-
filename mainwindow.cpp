#include <QDebug>
#include <QRegularExpression>
#include "mainwindow.h"
#include "./ui_mainwindow.h"

// 构造函数：初始化UI与信号槽连接
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , operatorSymbol("")         // 运算符变量仅用于记录最后一次的二元运算，用于连续计算
    , isNewInput(true)           // 标记是否为新输入状态（用于数字输入）
{
    ui->setupUi(this);

    // 初始显示 "0"
    ui->lineEdit->setText("0");

    // 数字与小数点按钮：连接clicked信号到统一槽函数
    connect(ui->Bt_0,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_1,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_2,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_3,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_4,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_5,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_6,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_7,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_8,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_9,      &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);
    connect(ui->Bt_spot,   &QPushButton::clicked, this, &MainWindow::on_digitButton_clicked);

    // 加减乘除运算符按钮：连接clicked信号到统一槽函数
    connect(ui->Bt_add,    &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->Bt_min,    &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->Bt_Mult,   &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
    connect(ui->Bt_Divi,   &QPushButton::clicked, this, &MainWindow::on_operatorButton_clicked);
}

// 析构函数：释放UI资源
MainWindow::~MainWindow()
{
    delete ui;
}

// 键盘事件：映射按键到计算器按钮 (无变化)
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // ... (此函数保持不变) ...
    switch (event->key())
    {
    case Qt::Key_0: ui->Bt_0->click(); break;
    case Qt::Key_1: ui->Bt_1->click(); break;
    case Qt::Key_2: ui->Bt_2->click(); break;
    case Qt::Key_3: ui->Bt_3->click(); break;
    case Qt::Key_4: ui->Bt_4->click(); break;
    case Qt::Key_5: ui->Bt_5->click(); break;
    case Qt::Key_6: ui->Bt_6->click(); break;
    case Qt::Key_7: ui->Bt_7->click(); break;
    case Qt::Key_8: ui->Bt_8->click(); break;
    case Qt::Key_9: ui->Bt_9->click(); break;
    case Qt::Key_Plus: ui->Bt_add->click(); break;
    case Qt::Key_Minus: ui->Bt_min->click(); break;
    case Qt::Key_Asterisk: ui->Bt_Mult->click(); break;
    case Qt::Key_Slash: ui->Bt_Divi->click(); break;
    case Qt::Key_Enter:
    case Qt::Key_Return: ui->Bt_equal->click(); break;
    case Qt::Key_Backspace: ui->Bt_back->click(); break;
    case Qt::Key_Period:
    case Qt::Key_Comma: ui->Bt_spot->click(); break;
    default:
        QMainWindow::keyPressEvent(event);
        break;
    }
}

// --- 核心逻辑修改区域 ---

// 数字/小数点按钮槽函数：处理数字与小数点输入
void MainWindow::on_digitButton_clicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QString digit = button->text();
    QString displayText = ui->lineEdit->text();

    // 如果是新输入、错误状态或初始"0"，则直接替换
    if (isNewInput || displayText == "Error" || displayText == "0")
    {
        if (digit == ".")
        {
            ui->lineEdit->setText("0.");
        }
        else
        {
            ui->lineEdit->setText(digit);
        }
    }
    // 否则，追加字符
    else
    {
        // 避免重复输入小数点
        if (digit == "." && displayText.contains('.'))
        {
            return;
        }
        ui->lineEdit->setText(displayText + digit);
    }

    isNewInput = false; // 标记为非新输入
}

// 退格按钮槽函数：删除文本框最后一个字符
void MainWindow::on_Bt_back_clicked()
{
    QString currentText = ui->lineEdit->text();
    if (currentText.isEmpty() || currentText == "Error") return;

    if (currentText.length() > 1)
    {
        currentText = currentText.left(currentText.length() - 1);
    }
    else
    {
        currentText = "0";
        isNewInput = true; // 回到初始状态
    }
    ui->lineEdit->setText(currentText);
}

// 清除所有按钮槽函数：重置所有状态
void MainWindow::on_Bt_C_clicked()
{
    operatorSymbol.clear();
    isNewInput = true;
    ui->lineEdit->setText("0");
}

// 清除当前输入按钮槽函数：仅重置当前输入
void MainWindow::on_Bt_CE_clicked()
{
    isNewInput = true;
    ui->lineEdit->setText("0");
}

// 加减乘除运算符按钮槽函数：处理运算符输入 (已修改)
void MainWindow::on_operatorButton_clicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QString newOperator = button->text();
    QString currentText = ui->lineEdit->text();

    if (currentText.isEmpty() || currentText == "Error")
    {
        return;
    }

    // --- 关键修改：使用 "+×÷" 查找，以正确处理负数 ---
    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = currentText.length() - 1; i >= 0; --i)
    {
        if (operators.contains(currentText[i]))
        {
            lastOpIndex = i;
            break;
        }
    }

    QString newText;
    if (lastOpIndex != -1)
    {
        // 如果表达式末尾已有运算符，则替换它
        newText = currentText.left(lastOpIndex) + newOperator;
    }
    else
    {
        // 否则，追加新运算符
        newText = currentText + newOperator;
    }

    ui->lineEdit->setText(newText);
    operatorSymbol = newOperator;
    isNewInput = false; // 准备输入下一个操作数
}

// 正负号按钮槽函数：切换当前操作数的正负 (已修改)
void MainWindow::on_Bt_add_min_clicked()
{
    QString currentText = ui->lineEdit->text();

    if (currentText.isEmpty() || currentText == "Error" || currentText == "0")
    {
        return;
    }

    // --- 关键修改：使用 "+×÷" 查找，与运算符函数逻辑一致 ---
    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = currentText.length() - 1; i >= 0; --i)
    {
        if (operators.contains(currentText[i]))
        {
            lastOpIndex = i;
            break;
        }
    }

    // 提取当前正在编辑的操作数
    QString numStr;
    if (lastOpIndex != -1)
    {
        numStr = currentText.mid(lastOpIndex + 1);
    }
    else
    {
        numStr = currentText;
    }

    // 切换正负号
    if (numStr.startsWith('-'))
    {
        numStr = numStr.mid(1);
    }
    else
    {
        numStr = '-' + numStr;
    }

    // 重构完整表达式
    QString newText;
    if (lastOpIndex != -1)
    {
        newText = currentText.left(lastOpIndex + 1) + numStr;
    }
    else
    {
        newText = numStr;
    }

    ui->lineEdit->setText(newText);
    // 注意：正负号操作不改变 operatorSymbol 和 isNewInput
}

// 等号按钮槽函数：处理计算逻辑 (已修改)
void MainWindow::on_Bt_equal_clicked()
{
    QString displayText = ui->lineEdit->text();

    if (displayText.isEmpty() || displayText == "Error")
    {
        return;
    }

    // --- 关键修改：使用 "+×÷" 查找，以正确解析表达式 ---
    const QString operators = "+×÷";
    int opIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i)
    {
        if (operators.contains(displayText[i]))
        {
            opIndex = i;
            break;
        }
    }

    if (opIndex == -1)
    {
        return; // 没有找到运算符，不计算
    }

    // 提取两个操作数与运算符
    QString num1Str = displayText.left(opIndex);
    QString op = displayText.mid(opIndex, 1);
    QString num2Str = displayText.mid(opIndex + 1);

    bool num1Ok, num2Ok;
    double num1 = num1Str.toDouble(&num1Ok);
    double num2 = num2Str.toDouble(&num2Ok);

    if (!num1Ok || !num2Ok)
    {
        ui->lineEdit->setText("Error");
        return;
    }

    // 执行计算
    double result = 0;
    bool error = false;
    if (op == "+") result = num1 + num2;
    else if (op == "-") result = num1 - num2;
    else if (op == "×") result = num1 * num2;
    else if (op == "÷")
    {
        if (qFuzzyCompare(num2, 0.0)) error = true;
        else result = num1 / num2;
    }

    // 处理计算结果
    if (error)
    {
        ui->lineEdit->setText("Error");
    }
    else
    {
        QString resultStr = QString::number(result, 'f', 10)
        .replace(QRegularExpression("0+$"), "")
            .replace(QRegularExpression("\\.$"), "");
        ui->lineEdit->setText(resultStr);
    }

    // 更新状态，为连续计算做准备
    isNewInput = true; // 计算结果后，下一次输入是新输入
    operatorSymbol = op;
}

// 平方按钮槽函数 (x²)
void MainWindow::on_Bt_2x_clicked()
{
    QString displayText = ui->lineEdit->text();
    if (displayText.isEmpty() || displayText == "Error") return;

    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i) {
        if (operators.contains(displayText[i])) { lastOpIndex = i; break; }
    }

    QString numStr = (lastOpIndex != -1) ? displayText.mid(lastOpIndex + 1) : displayText;
    bool ok; double num = numStr.toDouble(&ok);
    if (!ok) { ui->lineEdit->setText("Error"); return; }

    double result = num * num;
    QString resultStr = QString::number(result, 'f', 10).replace(QRegularExpression("0+$"), "").replace(QRegularExpression("\\.$"), "");

    QString newText = (lastOpIndex != -1) ? displayText.left(lastOpIndex + 1) + resultStr : resultStr;
    ui->lineEdit->setText(newText);
    isNewInput = true; // 一元运算的结果是新输入
}

// 开平方按钮槽函数 (√x)
void MainWindow::on_Bt_x2_clicked() // 注意：您的UI文件中可能命名反了，这里以您代码为准
{
    QString displayText = ui->lineEdit->text();
    if (displayText.isEmpty() || displayText == "Error") return;

    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i) {
        if (operators.contains(displayText[i])) { lastOpIndex = i; break; }
    }

    QString numStr = (lastOpIndex != -1) ? displayText.mid(lastOpIndex + 1) : displayText;
    bool ok; double num = numStr.toDouble(&ok);
    if (!ok || num < 0) { ui->lineEdit->setText("Error"); return; }

    double result = std::sqrt(num);
    QString resultStr = QString::number(result, 'f', 10).replace(QRegularExpression("0+$"), "").replace(QRegularExpression("\\.$"), "");

    QString newText = (lastOpIndex != -1) ? displayText.left(lastOpIndex + 1) + resultStr : resultStr;
    ui->lineEdit->setText(newText);
    isNewInput = true;
}

// 倒数按钮槽函数 (1/x)
void MainWindow::on_Bt_1x_clicked()
{
    QString displayText = ui->lineEdit->text();
    if (displayText.isEmpty() || displayText == "Error") return;

    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i) {
        if (operators.contains(displayText[i])) { lastOpIndex = i; break; }
    }

    QString numStr = (lastOpIndex != -1) ? displayText.mid(lastOpIndex + 1) : displayText;
    bool ok; double num = numStr.toDouble(&ok);
    if (!ok || qFuzzyCompare(num, 0.0)) { ui->lineEdit->setText("Error"); return; }

    double result = 1.0 / num;
    QString resultStr = QString::number(result, 'f', 10).replace(QRegularExpression("0+$"), "").replace(QRegularExpression("\\.$"), "");

    QString newText = (lastOpIndex != -1) ? displayText.left(lastOpIndex + 1) + resultStr : resultStr;
    ui->lineEdit->setText(newText);
    isNewInput = true;
}

// 百分比按钮槽函数 (%)
void MainWindow::on_Bt_percent_clicked()
{
    QString displayText = ui->lineEdit->text();
    if (displayText.isEmpty() || displayText == "Error") return;

    const QString operators = "+×÷";
    int lastOpIndex = -1;
    for (int i = displayText.length() - 1; i >= 0; --i) {
        if (operators.contains(displayText[i])) { lastOpIndex = i; break; }
    }

    QString numStr = (lastOpIndex != -1) ? displayText.mid(lastOpIndex + 1) : displayText;
    bool ok; double num = numStr.toDouble(&ok);
    if (!ok) { ui->lineEdit->setText("Error"); return; }

    double result = num / 100.0;
    QString resultStr = QString::number(result, 'f', 10).replace(QRegularExpression("0+$"), "").replace(QRegularExpression("\\.$"), "");

    QString newText = (lastOpIndex != -1) ? displayText.left(lastOpIndex + 1) + resultStr : resultStr;
    ui->lineEdit->setText(newText);
    isNewInput = true;
}
