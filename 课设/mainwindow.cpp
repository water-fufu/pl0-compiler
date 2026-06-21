#include "mainwindow.h"
//#include "ui_mainwindow.h"
#include <QLayout>
#include <QBoxLayout>
#include <QGroupBox>
#include <QRadioButton>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QGridLayout>
#include <QMessageBox>
#include <QFontDatabase>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent):QMainWindow(parent){
    setWindowTitle(tr("广东工业大学 PL0编译器"));   //设置标题

    createPL0Page();
    setCentralWidget(pl0Page);
}

MainWindow::~MainWindow(){
}

void MainWindow::createPL0Page(){
    pl0Page = new QWidget;

    // 定义页面字体样式
    QFont qfont;
    qfont.setPointSize(30);
    qfont.setFamily("黑体");
    qfont.setBold(true);

    QFont qfont1;
    qfont1.setPointSize(30);
    qfont1.setFamily("Courier New");
    qfont1.setBold(true);



    // 左部文本框
    pl0TextEdit = new QTextEdit();
    pl0TextEdit->setText(tr("***** PL/0 Compiler Demo *****"));
    pl0TextEdit->setFont(qfont1);

    // 右部
    sourceLabel = new QLabel(tr("源程序名"));
    sourceLabel->setFont(qfont);

    sourceLineEdit = new QLineEdit(tr("E01"));
    sourceLineEdit->setFont(qfont1);

    isVisibleGroupBox = new QGroupBox(tr("目标代码"));
    visibleRadioButton = new QRadioButton(tr("显示"));
    invisibleRadioButton = new QRadioButton(tr("不显示"));
    visibleRadioButton->setChecked(true);

    QLayout *isVisibleLayout = new QVBoxLayout;
    isVisibleLayout->addWidget(visibleRadioButton);
    isVisibleLayout->addWidget(invisibleRadioButton);
    isVisibleGroupBox->setLayout(isVisibleLayout);
    isVisibleGroupBox->setFont(qfont);

    runButton = new QPushButton(tr("RUN"));
    connect(runButton, SIGNAL(clicked(bool)), this, SLOT(runClicked()));
    runButton->setFont(qfont);

    // 个人班级、学号、姓名部分
    // 定义页面字体样式
    QFont idFont;
    idFont.setPointSize(14);
    idFont.setFamily("黑体");
    idFont.setBold(true);
    idGroupBox = new QGroupBox(tr("作者信息"));

    classLabel = new QLabel(tr("班级：人工智能4班"));
    noLabel = new QLabel(tr("学号：3123009156"));
    nameLabel = new QLabel(tr("姓名：陈华洪"));

    // 添加调试时间信息
    QLabel *startTimeLabel = new QLabel(tr("开始调试：2026.4.29"));
    QLabel *endTimeLabel = new QLabel(tr("完成调试：2026.5.20"));

    QLayout *idLayout = new QVBoxLayout;
    idLayout->addWidget(classLabel);
    idLayout->addWidget(noLabel);
    idLayout->addWidget(nameLabel);
    idLayout->addWidget(startTimeLabel);
    idLayout->addWidget(endTimeLabel);

    idGroupBox->setLayout(idLayout);
    idGroupBox->setFont(idFont);

    QGridLayout *pageLayout = new QGridLayout;
    pageLayout->setColumnStretch(0,5);
    pageLayout->setColumnStretch(1,1);
    pageLayout->setRowStretch(0,1);     // label
    pageLayout->setRowStretch(1,1);     // lineedit
    pageLayout->setRowStretch(2,1);
    pageLayout->setRowStretch(3,5);     // groupbox
    pageLayout->setRowStretch(4,1);
    pageLayout->setRowStretch(5,2);     // button
    pageLayout->setRowStretch(6,3);
    pageLayout->setRowStretch(7,4);     // idgroupbox
    pageLayout->setRowStretch(8,3);
    pageLayout->addWidget(pl0TextEdit,0,0,9,1);
    pageLayout->addWidget(sourceLabel,0,1,1,1);
    pageLayout->addWidget(sourceLineEdit,1,1,1,1);
    pageLayout->addWidget(isVisibleGroupBox,3,1,1,1);
    pageLayout->addWidget(runButton,5,1,1,1);
    pageLayout->addWidget(idGroupBox,7,1,1,1);
    pl0Page->setLayout(pageLayout);
}

void MainWindow::pl0printf(QString s){
    pl0TextEdit->moveCursor(QTextCursor::End);
    pl0TextEdit->insertPlainText("\n"+s);
}

void MainWindow::printfs(const char* s){
    QString qs=QString(s);
    pl0printf(qs);
}
void MainWindow::printcs(const char c){
    QString qs=QString(c);
    pl0printf(qs);
}
void MainWindow::printls(const char *s0, long v){
    QString qs=QString(s0)+QString::number(v);
    pl0printf(qs);
}
void MainWindow::printrs(const char *s0, float v){
    QString qs=QString(s0)+QString("%1").arg(0);
    pl0printf(qs);
}

// ========== 以下为新增的调试函数 ==========

// DEBUG: 符号转字符串
QString MainWindow::symToString(int sym) {
    switch(sym) {
    case 1: return "IDENT";
    case 2: return "NUMBER";
    case 3: return "PLUS";
    case 4: return "MINUS";
    case 5: return "TIMES";
    case 6: return "SLASH";
    case 17: return "SEMICOLON";
    case 20: return "BEGINSYM";
    case 21: return "ENDSYM";
    case 22: return "IFSYM";
    case 23: return "THENSYM";
    case 24: return "ELSESYM";
    case 25: return "FORSYM";
    case 26: return "STEPSYM";
    case 27: return "UNTILSYM";
    case 28: return "DOSYM";
    case 29: return "WHILESYM";
    case 30: return "WRITESYM";
    case 31: return "READSYM";
    case 32: return "CALLSYM";
    case 33: return "CONSTSYM";
    case 34: return "VARSYM";
    case 35: return "PROCSYM";
    case 36: return "PROGSYM";
    default: return QString::number(sym);
    }
}

// DEBUG: 调试打印
void MainWindow::debugPrint(const char* msg, int sym) {
    QString debug = QString("[DEBUG] %1, SYM = %2").arg(msg).arg(symToString(sym));
    pl0printf(debug);
}
