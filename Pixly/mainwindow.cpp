/**
 * @brief Implementation of mainwindow
 * @date 3/29/2026
 * @authors Team
 * Checked by Petros Flagg
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "animation.h"
#include <QString>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QStyle>
#include <QFileDialog>
#include <QStandardPaths>

MainWindow::MainWindow(Model* model, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Style ui's appearance
    int fontId = QFontDatabase::addApplicationFont(":/UI-Custom-Design/Retro_Gaming.ttf");
    QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).first();
    QFont pixelFont(fontFamily,32);
    ui->companyName->setFont(pixelFont);
    buttonPixelFont = QFont(fontFamily, 10);

    applyDropShadow(ui->Frame_Color_Preview);
    applyDropShadow(ui->companyName);
    applyDropShadow(ui->Frame_Toolbar);
    applyDropShadow(ui->Frame_Container);
    applyDropShadow(ui->frame);
    applyDropShadow(ui->workspace);

    colorizer = new QGraphicsColorizeEffect();

    // Initialize transparancy ui data
    ui->Transparency_Slider->setRange(0, 255);  // min = 0, max = 255
    ui->Transparency_Slider->setValue(255);     // default value

    // Initialize workspace and workspace settings
    workspace = new Workspace(ui->workspace);
    workspace->setGeometry(0, 0, ui->workspace->width(), ui->workspace->height());
    workspace->show();

    // Initialize animation and animation settings
    animation = nullptr;
    animationSheet = nullptr;
    animationDuration = 1000.0 / ui->FPS_SpinBox->value();
    animationScaling = ui->Animation_Size_Slider->value() / 10.0;
    animationLooping = false;

    // View (file save/load) -> Model
    connect(this, &MainWindow::saveFile, model, &Model::saveSspFile);
    connect(this, &MainWindow::loadFile, model, &Model::loadSspFile);

    // View (Workspace) -> Model
    connect(workspace, &Workspace::canvasInput, model, &Model::handleInput);
    connect(workspace, &Workspace::canvasHover, model, &Model::handleHover);
    connect(workspace, &Workspace::scrollInput, model, &Model::handleScrollInput);
    connect(workspace, &Workspace::actionStarted, model, &Model::handleAction);

    // View (tools) -> Model
    connect(ui->Color_Button, &QPushButton::clicked, model, &Model::colorButtonHandle);
    connect(ui->Undo_Button, &QPushButton::clicked, model, &Model::handleUndoPressed);
    connect(ui->Redo_Button, &QPushButton::clicked, model, &Model::handleRedoPressed);
    connect(ui->Eyedropper_Button, &QPushButton::clicked, model, &Model::eyedropperButtonHandle);
    connect(ui->Fill_Button, &QPushButton::clicked, model, &Model::onFillToggle);
    connect(ui->Brush_Button, &QPushButton::clicked, model, &Model::onBrushToggle);
    connect(ui->Erase_Button, &QPushButton::clicked, model, &Model::onEraseToggle);
    connect(ui->Burn_Button, &QPushButton::clicked, model, &Model::burnButtonHandle);
    connect(ui->Dodge_Button, &QPushButton::clicked, model, &Model::dodgeButtonHandle);
    connect(ui->Tile_Button, &QPushButton::clicked, model, &Model::toggleTiledMode);
    connect(ui->Burn_Dodge_Slider, &QSlider::sliderMoved, model, &Model::dodgeBurnSliderHandle);
    connect(ui->Transparency_Slider, &QSlider::sliderMoved, model, &Model::handleTransparencySlider);

    // View (animation) -> Model
    connect(ui->NewFrame_Button, &QPushButton::clicked, model, &Model::addFrame);
    connect(ui->DeleteFrame_Button, &QPushButton::clicked, model, &Model::deleteCurrentFrame);
    connect(ui->Animation_Play_Button, &QPushButton::clicked, this, &MainWindow::Sprite_Play_Button_Pressed);
    connect(ui->Animation_Size_Slider, &QSlider::sliderMoved, this, &MainWindow::Sprite_Size_Slider_Moved);
    connect(ui->FPS_SpinBox, &QDoubleSpinBox::valueChanged, this, &MainWindow::Sprite_FPS_Changed);
    connect(ui->Looping_Checkbox, &QCheckBox::clicked, this, &MainWindow::Sprite_Looping_Set);
    connect(this, &MainWindow::frameSelectedByUser, model, &Model::updateCanvas);

    // Setup
    connect(ui->Width_Input, &QSpinBox::valueChanged, model, &Model::handleWidthInput);
    connect(ui->Height_Input, &QSpinBox::valueChanged, model, &Model::handleHeightInput);
    connect(ui->Done_Buton, &QPushButton::clicked, model, &Model::handleSetup);

    // Model -> View
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::frameListUpdated, this, &MainWindow::Sync_Frame_Buttons);
    connect(model, &Model::setupIncomplete, this, &MainWindow::handleSetupIncomplete);
    connect(model, &Model::setupComplete, this, &MainWindow::handleSetupComplete);
    connect(model, &Model::updateCanvasWidget, workspace, &Workspace::updateDisplay);
    connect(model, &Model::updateAnimationBase, this, &MainWindow::Base_Image_Updated);
    connect(model, &Model::spriteSheetUpdated, this, &MainWindow::Sprite_Sheet_Updated);
    connect(model, &Model::frameListUpdated, this, &MainWindow::Sync_Frame_Buttons);
    connect(model, &Model::colorSelectedSignal, this, &MainWindow::updateColorPreview);

    model->startSetup();
}

MainWindow::~MainWindow()
{
    delete colorizer;
    delete ui;
}

void MainWindow::handleSetupComplete()
{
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
    ui->Tile_Button->setEnabled(true);
    ui->Animation_Play_Button->setEnabled(true);
    ui->Animation_Size_Slider->setEnabled(true);
    ui->Transparency_Slider->setEnabled(true);

}

void MainWindow::handleSetupIncomplete()
{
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
    ui->Tile_Button->setEnabled(false);
    ui->Animation_Play_Button->setEnabled(false);
    ui->Animation_Size_Slider->setEnabled(false);
    ui->Transparency_Slider->setEnabled(false);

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

void MainWindow::on_Save_Button_clicked()
{

    QString fileName = QFileDialog::getSaveFileName(this, tr("Save .ssp File"),
                                                    QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/sprite", // TODO: put project name for preview
                                                    tr("Sprites (*.ssp)"));

    if(!fileName.isEmpty())
    {
        emit saveFile(fileName);
    }
}

void MainWindow::Sync_Frame_Buttons(int totalFrames, int activeIndex)
{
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
        frameButton->setFont(buttonPixelFont);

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

void MainWindow::Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount)
{
    if (animation != nullptr)
    {
            delete animation;
    }
    if (animationSheet != nullptr)
    {
            delete animationSheet;
    }

    animationSheet = new QPixmap(spritesheet);
    animation = new Animation(animationSheet, ui->Animation_Label, frameCount, animationDuration, animationScaling, this);
    animation->resetAnimation();
}

void MainWindow::Sprite_Size_Slider_Moved(int size)
{
    animationScaling = size / 10.0;
    if (animation != nullptr)
    {
        animation->setScaling(animationScaling);
        animation->resetAnimation();
    }
}

void MainWindow::Sprite_Play_Button_Pressed()
{
    if (animation != nullptr)
    {
        animation->resetAnimation();
        animation->animate(0, 1.0, animationLooping);
    }
}

void MainWindow::Base_Image_Updated(QPixmap baseImage)
{
    if (animation != nullptr)
    {
        animation->setBaseImage(new QPixmap(baseImage));
    }
}

void MainWindow::Sprite_FPS_Changed(float fps)
{
    animationDuration = 1000.0 / fps;
    if (animation != nullptr)
    {
        animation->resetAnimation();
        animation->setFramesDuration(animationDuration);
    }
}

void MainWindow::Sprite_Looping_Set(bool looping)
{
    animationLooping = looping;
    if (!looping && animation != nullptr)
    {
        animation->resetAnimation();
    }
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
void MainWindow::applyDropShadow(QWidget* widget)
{
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect();
    shadowEffect->setBlurRadius(10);
    shadowEffect->setOffset(3,5);
    widget->setGraphicsEffect(shadowEffect);
}

void MainWindow::on_Width_Input_valueChanged(int width)
{
    emit widthSignal(width);
}

void MainWindow::on_Height_Input_valueChanged(int height)
{
    emit heightSignal(height);
}

void MainWindow::updateColorPreview(QRgb color)
{
    colorizer->setColor(color);
    ui->Color_Preview_Label->setGraphicsEffect(colorizer);
}
