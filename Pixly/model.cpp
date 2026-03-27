/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>

void Model::handleInput(QPoint point)
{
    canvas.setPixel(point.x() / canvasScale, point.y() / canvasScale, color); // TODO: here

    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
}

void Model::handleScrollInput(int scrollAmount)
{
    double scale;

    if (scrollAmount > 0)
    {
        scale = canvasScale * 1.02;
    }
    else
    {
        scale = canvasScale * 0.98;
    }

    if (scale < 1)
    {
        canvasScale = 1;
    }
    else if (scale > 50)
    {
        canvasScale = 50;
    }
    else
    {
        canvasScale = scale;
    }

    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
    emit updateCanvasScale((int)(canvasScale));
}

Model::Model(QObject* parent)
    : QObject(parent)
{
    color = qRgba(0, 0, 0, 255);
    canvasWidth = 32;
    canvasHeight = 32;
    canvasScale = 15;
    canvas = Canvas();

    //TODO: when model is initialize with the user defined canvas W x H,
    // we need to append this first canvas (frame ZERO) to 'animationFrames' to prevent
    // the spritesheet from missing the first Canvas.
    // uncomment below after setting models initial state.
    // animationFrames.append(canvas);
    // currentFrameIndex = 0;
}

void Model::start()
{
    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
    emit updateCanvasScale(canvasScale);
}

//========================================
// New Frame Created
//========================================
    void Model::addFrame(){
    // new blank canvas
    Canvas newFrame(canvasWidth, canvasHeight);
    // add new canvas to list of canvases
    animationFrames.append(newFrame);
    // update frame count index to last position
    currentFrameIndex = animationFrames.size()-1;
    // update current working canvas
    canvas = animationFrames[currentFrameIndex];
    //update spritesheet with the new canvas
    stitchSpriteSheet();
}

    void Model::stitchSpriteSheet(){
    // Get the size of the new spritesheet
    int spriteSheetSize = canvasWidth * (animationFrames.size());
    // Create a new QPixmap with update dimensions
    QPixmap fullImage(spriteSheetSize, canvasHeight);
    // Make it transparent before copying images over
    fullImage.fill(Qt::transparent);

    QPainter painter(&fullImage);
    int xDifference = 0;

    for (const auto& canvas : animationFrames){
        // copies image from QImage onto QPixmap
       painter.drawImage(xDifference, 0, canvas.getImage());
       xDifference += canvasWidth;
    }
    painter.end();
    // Signal to update animation
    emit spriteSheetUpdated(fullImage);
}

//========================================
//
//========================================


bool Model::saveSspFile(std::string fileName) const
{
    QFile saveFile(QString::fromStdString(fileName) + ".ssp");

    if (!saveFile.open(QIODevice::WriteOnly))
    {
        // qWarning("Couldn't open save file.");
        return false;
    }

    QJsonObject gameObject = canvas.toJson();
    saveFile.write(QJsonDocument(gameObject).toJson());

    return true;
}

bool Model::loadSspFile(std::string fileName)
{
    QFile loadFile(QString::fromStdString(fileName) + ".ssp");

    if (!loadFile.open(QIODevice::ReadOnly))
    {
        // qWarning("Couldn't open save file.");
        return false;
    }

    QByteArray saveData = loadFile.readAll();

    QJsonDocument loadDoc(QJsonDocument::fromJson(saveData));

    return true;
}

//========================================
// Button Dialog
//========================================

void Model::colorButtonHandle()
{
    QColor color = QColorDialog::getColor();
    emit colorSelectedSignal(color);

}
