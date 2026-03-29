/*
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QStandardPaths>
#include <iostream>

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
    connect(workspace, &Workspace::canvasHover, model, &Model::handleHover);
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
    connect(ui->Erase_Button, &QPushButton::clicked, model, &Model::onEraseToggle);
    connect(ui->DeleteFrame_Button, &QPushButton::clicked, model, &Model::deleteCurrentFrame);
    connect(ui->Burn_Button, &QPushButton::clicked, model, &Model::burnButtonHandle);
    connect(ui->Dodge_Button, &QPushButton::clicked, model, &Model::dodgeButtonHandle);
    connect(ui->Burn_Dodge_Slider, &QSlider::sliderMoved, model, &Model::dodgeBurnSliderHandle);
    connect(ui->Tile_Button, &QPushButton::clicked, model, &Model::toggleTileMode);
    connect(this, &MainWindow::saveFile, model, &Model::saveSspFile);
    connect(this, &MainWindow::loadFile, model, &Model::loadSspFile);

    // Setup
    connect(ui->Width_Input, &QSpinBox::valueChanged, model, &Model::handleWidthInput);
    connect(ui->Height_Input, &QSpinBox::valueChanged, model, &Model::handleHeightInput);
    connect(ui->Done_Buton, &QPushButton::clicked, model, &Model::handleSetup);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::frameListUpdated, this, &MainWindow::on_Sync_Frame_Buttons);

    connect(model, &Model::setupIncomplete, this, &MainWindow::handleSetupIncomplete);
    connect(model, &Model::setupComplete, this, &MainWindow::handleSetupComplete);


    model->startSetup();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Load_Button_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Load .ssp File"),
                                                    QStandardPaths::writableLocation(QStandardPaths::DownloadLocation),
                                                    tr("Sprites (*.ssp)"));
    if(!fileName.isEmpty())
    {
        emit loadFile(fileName);
    }
}

void MainWindow::handleSetupComplete(){
    // Disable setup window after setup complete
    ui->setupwindow->setEnabled(false);
    ui->setupwindow->setVisible(false);

    // Enable workspace after setup complete
    ui->workspace->setEnabled(true);
    ui->workspace->setVisible(true);

    // Enable all buttons before setup
    ui->Color_Button->setEnabled(true);
    ui->Save_Button->setEnabled(true);
    ui->Load_Button->setEnabled(true);
    ui->Undo_Button->setEnabled(true);
    ui->Redo_Button->setEnabled(true);
    ui->Brush_Button->setEnabled(true);
    ui->Erase_Button->setEnabled(true);
    ui->Eyedropper_Button->setEnabled(true);
    ui->Fill_Button->setEnabled(true);
    ui->Burn_Button->setEnabled(true);
    ui->Dodge_Button->setEnabled(true);
    ui->Burn_Dodge_Slider->setEnabled(true);
    ui->NewFrame_Button->setEnabled(true);
    ui->DeleteFrame_Button->setEnabled(true);
}

void MainWindow::handleSetupIncomplete(){
    // Disable workspace before setup complete
    ui->workspace->setEnabled(false);
    ui->workspace->setVisible(false);

    // Disable all buttons before setup
    ui->Color_Button->setEnabled(false);
    ui->Save_Button->setEnabled(false);
    ui->Load_Button->setEnabled(false);
    ui->Undo_Button->setEnabled(false);
    ui->Redo_Button->setEnabled(false);
    ui->Brush_Button->setEnabled(false);
    ui->Erase_Button->setEnabled(false);
    ui->Eyedropper_Button->setEnabled(false);
    ui->Fill_Button->setEnabled(false);
    ui->Burn_Button->setEnabled(false);
    ui->Dodge_Button->setEnabled(false);
    ui->Burn_Dodge_Slider->setEnabled(false);
    ui->NewFrame_Button->setEnabled(false);
    ui->DeleteFrame_Button->setEnabled(false);
}

void MainWindow::on_Save_Button_clicked(){

    QString fileName = QFileDialog::getSaveFileName(this, tr("Save .ssp File"),
                                                    QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/sprite", // TODO: put project name for preview
                                                    tr("Sprites (*.ssp)"));

    if(!fileName.isEmpty())
    {
        emit saveFile(fileName);
    }
}

void MainWindow::on_Undo_Button_clicked(){

}

void MainWindow::on_Redo_Button_clicked(){

}

void MainWindow::on_Brush_Button_clicked(){

}

void MainWindow::on_Erase_Button_clicked(){

}

void MainWindow::on_Eyedropper_Button_clicked(){

}

void MainWindow::on_Fill_Button_clicked(){

}

void MainWindow::on_Tile_Button_clicked(){

}

void MainWindow::on_DeleteFrame_Button_clicked(){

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

void MainWindow::on_Width_Input_valueChanged(int width)
{
    emit widthSignal(width);
}

void MainWindow::on_Height_Input_valueChanged(int height)
{
    emit heightSignal(height);
}

void MainWindow::on_Done_Buton_clicked()
{
    emit setupSignal();
}

