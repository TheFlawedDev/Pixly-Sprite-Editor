/*
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "animation.h"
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

    foreach(QWidget *child, findChildren<QWidget*>()){
        applyDropShadow(child);
    }
    // ui->frame->setGraphicsEffect(shadowEffect);
    // ui->frame_4->setGraphicsEffect(shadowEffect);


    workspace = new Workspace(ui->workspace);
    workspace->setGeometry(0, 0, ui->workspace->width(), ui->workspace->height());
    workspace->show();
    animation = nullptr;
    animationSheet = nullptr;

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

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    //connect(model, &Model::colorSelectedSignal, this, &MainWindow::on_Color_Button_clicked);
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
            frameButton->setStyleSheet("color: black;");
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
    animation = new Animation(animationSheet, ui->Animation_Label, frameCount, 200, 1.0, this);
    animation->animate(0, 1.0);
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
void MainWindow::applyDropShadow(QWidget* widget){
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect();
    // shadowEffect->setColor("black");
    int random_x_range = QRandomGenerator::global()->bounded(2, 4);
    int random_y_range = QRandomGenerator::global()->bounded(3, 6);
    shadowEffect->setBlurRadius(10);
    shadowEffect->setOffset(random_x_range,random_y_range);
    widget->setGraphicsEffect(shadowEffect);
}
