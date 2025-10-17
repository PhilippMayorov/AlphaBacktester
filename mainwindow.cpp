#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->btnOk, &QPushButton::clicked, this, &MainWindow::on_btnOk_Clicked);
    connect(ui->btnCancel, &QPushButton::clicked, this, &MainWindow::on_btnCancel_Clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnOk_Clicked()
{
    qDebug() << "Ok button clicked";
    // std::cout << "Ok button clicked" << std::endl;
}

void MainWindow::on_btnCancel_Clicked()
{
    qDebug() << "Cancel button clicked";
    // std::cout << "Cancel button clicked" << std::endl;
}