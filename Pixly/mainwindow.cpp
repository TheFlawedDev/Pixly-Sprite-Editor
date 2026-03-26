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
    connect(ui->Eyedropper_Button,&QPushButton::clicked, model, &Model::eyedropperButtonHandle);
    connect(ui->NewFrame_Button, &QPushButton::clicked, model, &Model::addFrame); // new frame button click
    connect(ui->Fill_Button, &QPushButton::clicked, model, &Model::onFillToggle);
    connect(ui->Brush_Button, &QPushButton::clicked, model, &Model::onBrushToggle);
    connect(this, &MainWindow::frameSelectedByUser, model, &Model::updateCanvas);
    connect(ui->Burn_Button, &QPushButton::clicked, model, &Model::burnButtonHandle);
    connect(ui->Dodge_Button, &QPushButton::clicked, model, &Model::dodgeButtonHandle);
    connect(ui->Burn_Dodge_Slider, &QSlider::sliderMoved, model, &Model::dodgeBurnSliderHandle);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    //connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);
    connect(model, &Model::frameAdded, this, &MainWindow::on_NewFrame_Added_By_Model);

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
    emit fillSignal();
}


void MainWindow::on_Tile_Button_clicked()
{

}


void MainWindow::on_NewFrame_Added_By_Model(int index)
{
    // create the button with 'index' as the text
    QPushButton* frameButton = new QPushButton("Frame "+ QString::number(index),this);

    frameButton->setFixedSize(60,35);
    ui->Frame_Container->layout()->addWidget(frameButton);

    // When THIS specific button is clicked, emit the View's signal with THIS specific index.
    connect(frameButton, &QPushButton::clicked, this, [this, index]() { emit frameSelectedByUser(index);});
}


void MainWindow::on_DeleteFrame_Button_clicked()
{

}


void MainWindow::on_BurnDodge_Slider_sliderMoved(int size)
{
    emit burnDodgeSliderSignal(size);
}


void MainWindow::on_Color_Button_clicked(QColor& color)
{
    workspace->setPaintColor(color);
}

void MainWindow::on_Burn_Button_clicked()
{
    emit burnSignal();
}

void MainWindow::on_Dodge_Button_clicked()
{
    emit dodgeSignal();
}
