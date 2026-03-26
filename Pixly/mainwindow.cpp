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

    workspace = new Workspace(ui->workspace);
    workspace->setGeometry(0, 0, ui->workspace->width(), ui->workspace->height());
    workspace->show();

    // View -> Model
    connect(workspace, &Workspace::canvasInput, model, &Model::handleInput);
    connect(ui->Color_Button,&QPushButton::clicked, model, &Model::colorButtonHandle);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);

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


void MainWindow::on_NewFrame_Button_clicked()
{

}


void MainWindow::on_DeleteFrame_Button_clicked()
{

}


void MainWindow::on_Size_Slider_sliderMoved(int size)
{

}


void MainWindow::on_Color_Button_clicked(const QColor& color)
{
    workspace->setPaintColor(color);
}

