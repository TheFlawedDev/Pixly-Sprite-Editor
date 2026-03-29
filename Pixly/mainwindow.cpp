/*
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "animation.h"
#include <QString>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QRandomGenerator>


MainWindow::MainWindow(Model* model, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    int fontId = QFontDatabase::addApplicationFont(":/UI-Custom-Design/Retro_Gaming.ttf");
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).first();
    QFont pixelFont(fontFamily,32);
    ui->companyName->setFont(pixelFont);
    // ui->Frame_Container->setFont(pixelFont);

    // foreach(QWidget *child, findChildren<QWidget*>()){
    //     applyDropShadow(child);
    // }
    // ui->frame->setGraphicsEffect(shadowEffect);
    // ui->frame_4->setGraphicsEffect(shadowEffect);


    workspace = new Workspace(ui->workspace);
    workspace->setGeometry(0, 0, ui->workspace->width(), ui->workspace->height());
    workspace->show();
    animation = nullptr;
    animationSheet = nullptr;
    animationDuration = 1000.0 / ui->FPS_SpinBox->value();
    animationScaling = ui->Animation_Size_Slider->value() / 10.0;
    animationLooping = false;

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
    connect(model, &Model::spriteSheetUpdated, this, &MainWindow::Sprite_Sheet_Updated);
    connect(ui->Animation_Size_Slider, &QSlider::sliderMoved, this, &MainWindow::Sprite_Size_Slider_Moved);
    connect(ui->Animation_Play_Button, &QPushButton::clicked, this, &MainWindow::Sprite_Play_Button_Pressed);
    connect(ui->FPS_SpinBox, &QDoubleSpinBox::valueChanged, this, &MainWindow::Sprite_FPS_Changed);
    connect(ui->Looping_Checkbox, &QCheckBox::clicked, this, &MainWindow::Sprite_Looping_Set);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::updateAnimationBase, this, &MainWindow::Base_Image_Updated);
    // connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);
    connect(model, &Model::frameListUpdated, this, &MainWindow::Sync_Frame_Buttons);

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


void MainWindow::Sync_Frame_Buttons(int totalFrames, int activeIndex)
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
            frameButton->setStyleSheet("color: black;");
        }

        ui->Frame_Container->layout()->addWidget(frameButton);

        // When THIS specific button is clicked, emit the View's signal with THIS specific index.
        connect(frameButton, &QPushButton::clicked, this, [this, i]() {
            emit frameSelectedByUser(i);
        });
    }
}

void MainWindow::Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount){
    if (animation != nullptr) {
            delete animation;
    }
    if (animationSheet != nullptr) {
            delete animationSheet;
    }

    animationSheet = new QPixmap(spritesheet);
    animation = new Animation(animationSheet, ui->Animation_Label, frameCount, animationDuration, animationScaling, this);
    animation->resetAnimation();
}

void MainWindow::Sprite_Size_Slider_Moved(int size){
    animationScaling = size / 10.0;
    if (animation != nullptr){
        animation->setScaling(animationScaling);
        animation->resetAnimation();
    }
}

void MainWindow::Sprite_Play_Button_Pressed(){
    if (animation != nullptr){
        animation->resetAnimation();
        animation->animate(0, 1.0, animationLooping);
    }
}

void MainWindow::Base_Image_Updated(QPixmap baseImage){
    if (animation != nullptr){
        animation->setBaseImage(new QPixmap(baseImage));
    }
}

void MainWindow::Sprite_FPS_Changed(float fps){
    animationDuration = 1000.0 / fps;
    if (animation != nullptr){
        animation->resetAnimation();
        animation->setFramesDuration(animationDuration);
    }
}

void MainWindow::Sprite_Looping_Set(bool looping){
    animationLooping = looping;
    if (!looping && animation != nullptr){
        animation->resetAnimation();
    }
}


void MainWindow::DeleteFrame_Button_clicked()
{

}


void MainWindow::BurnDodge_Slider_sliderMoved(int size)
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
void MainWindow::applyDropShadow(QWidget* widget){
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect();
    // shadowEffect->setColor("black");
    int random_x_range = QRandomGenerator::global()->bounded(2, 4);
    int random_y_range = QRandomGenerator::global()->bounded(3, 6);
    shadowEffect->setBlurRadius(10);
    shadowEffect->setOffset(random_x_range,random_y_range);
    widget->setGraphicsEffect(shadowEffect);
}
