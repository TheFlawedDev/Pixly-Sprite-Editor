/*
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "animation.h"

MainWindow::MainWindow(Model* model, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    workspace = new Workspace(ui->workspace);
    workspace->setGeometry(0, 0, ui->workspace->width(), ui->workspace->height());
    workspace->show();
    animation = nullptr;
    animationSheet = nullptr;
    animationDuration = 200.0;
    animationScaling = ui->Animation_Size_Slider->value() / 10.0;

    // View -> Model
    connect(workspace, &Workspace::canvasInput, model, &Model::handleInput);
    connect(workspace, &Workspace::scrollInput, model, &Model::handleScrollInput);
    connect(ui->Color_Button, &QPushButton::clicked, model, &Model::colorButtonHandle);
    connect(ui->NewFrame_Button, &QPushButton::clicked, model, &Model::addFrame);
    connect(this, &MainWindow::frameSelectedByUser, model, &Model::updateCanvas);
    connect(workspace, &Workspace::actionStarted, model, &Model::handleAction);
    connect(ui->Undo_Button, &QPushButton::clicked, model, &Model::handleUndoPressed);
    connect(ui->Redo_Button, &QPushButton::clicked, model, &Model::handleRedoPressed);
    connect(ui->Eyedropper_Button, &QPushButton::clicked, model, &Model::eyedropperButtonHandle);
    connect(ui->Fill_Button, &QPushButton::clicked, model, &Model::onFillToggle);
    connect(ui->Brush_Button, &QPushButton::clicked, model, &Model::onBrushToggle);
    connect(ui->DeleteFrame_Button, &QPushButton::clicked, model, &Model::deleteCurrentFrame);
    connect(ui->Burn_Button, &QPushButton::clicked, model, &Model::burnButtonHandle);
    connect(ui->Dodge_Button, &QPushButton::clicked, model, &Model::dodgeButtonHandle);
    connect(ui->Burn_Dodge_Slider, &QSlider::sliderMoved, model, &Model::dodgeBurnSliderHandle);
    connect(model, &Model::spriteSheetUpdated, this, &MainWindow::on_Sprite_Sheet_Updated);
    connect(ui->Animation_Size_Slider, &QSlider::sliderMoved, this, &MainWindow::on_Sprite_Size_Slider_Moved);
    connect(ui->Animation_Play_Button, &QPushButton::clicked, this, &MainWindow::on_Sprite_Play_Button_Pressed);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::updateAnimationBase, this, &MainWindow::on_Base_Image_Updated);
    // connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);
    connect(model, &Model::frameListUpdated, this, &MainWindow::on_Sync_Frame_Buttons);

    model->start();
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


void MainWindow::on_Sync_Frame_Buttons(int totalFrames, int activeIndex)
{
    qDebug()<< "Rebuilding Frame_Container";
    // Clear the frame container
    QLayoutItem *item;
    while ((item = ui->Frame_Container->layout()->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }

    // Loop based on the integer provided by the signal
    for (int i = 0; i < totalFrames; ++i) {

        QPushButton* frameButton = new QPushButton("Frame " + QString::number(i), this);
        frameButton->setFixedSize(60, 35);

        // Highlight the active button
        if (i == activeIndex) {
            frameButton->setStyleSheet("background-color: rgb(125,146,158); border-width: 1px; border-radius: 1px; border-color: black;");
        }

        ui->Frame_Container->layout()->addWidget(frameButton);

        // When THIS specific button is clicked, emit the View's signal with THIS specific index.
        connect(frameButton, &QPushButton::clicked, this, [this, i]() {
            emit frameSelectedByUser(i);
        });
    }
}

void MainWindow::on_Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount){
    if (animation != nullptr) {
            delete animation;
    }
    if (animationSheet != nullptr) {
            delete animationSheet;
    }

    animationSheet = new QPixmap(spritesheet);
    animation = new Animation(animationSheet, ui->Animation_Label, frameCount, animationDuration, animationScaling, this);
    animation->resetAnimation();
    // animation->animate(0, 1.0);
}

void MainWindow::on_Sprite_Size_Slider_Moved(int size){
    animationScaling = size / 10.0;
    if (animation != nullptr){
        animation->setScaling(animationScaling);
    }
    animation->resetAnimation();
}

void MainWindow::on_Sprite_Play_Button_Pressed(){
    animation->resetAnimation();
    if (animation != nullptr){
        animation->animate(0, 1.0);
    }
}

void MainWindow::on_Base_Image_Updated(QPixmap baseImage){
    if (animation != nullptr){
        animation->setBaseImage(new QPixmap(baseImage));
    }
}

void MainWindow::on_DeleteFrame_Button_clicked()
{

}


void MainWindow::on_BurnDodge_Slider_sliderMoved(int size)
{
    emit burnDodgeSliderSignal(size);
}

void MainWindow::on_Burn_Button_clicked()
{
    emit burnSignal();
}

void MainWindow::on_Dodge_Button_clicked()
{
    emit dodgeSignal();
}
