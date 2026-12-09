#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"boardwidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(new BoardWidget(this));
}

MainWindow::~MainWindow()
{
    delete ui;
}
