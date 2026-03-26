/*
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model* model, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    canvas = new CanvasWidget(ui->canvasWidget, 32, 32);
    canvas->setGeometry(0, 0, ui->canvasWidget->width(), ui->canvasWidget->height());
    canvas->show();

    // View -> Model
    connect(ui->Color_Button,&QPushButton::clicked, model, &Model::colorButtonHandle);
    connect(ui->NewFrame_Button, &QPushButton::clicked, model, &Model::addFrame); // new frame button click

    // Model -> View
    connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);
    connect(model, &Model::frameAdded, this, &MainWindow::on_NewFrame_Added_By_Model); //

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Load_Button_clicked()
{

}


void MainWindow::on_Save_Button_clicked()
{

}


void MainWindow::on_Undo_Button_clicked()
{

}


void MainWindow::on_Redo_Button_clicked()
{

}


void MainWindow::on_Brush_Button_clicked()
{

}


void MainWindow::on_Erase_Button_clicked()
{

}


void MainWindow::on_Eyedropper_Button_clicked()
{

}


void MainWindow::on_Fill_Button_clicked()
{

}


void MainWindow::on_Tile_Button_clicked()
{

}


void MainWindow::on_NewFrame_Added_By_Model()
{
    QPushButton* frameButton = new QPushButton(this);

    frameButton->setFixedSize(30,30);
    frameButton->setText("ogaBooga");

    ui->Frame_Container->layout()->addWidget(frameButton);

}


void MainWindow::on_DeleteFrame_Button_clicked()
{

}


void MainWindow::on_Size_Slider_sliderMoved(int size)
{

}


void MainWindow::on_Color_Button_clicked(const QColor& color)
{
    canvas->setPaintColor(color);
}

