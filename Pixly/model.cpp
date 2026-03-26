/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include <QTimer>

void Model::handleInput(QPoint point)
{
    canvas.setPixel(point.x(), point.y(), color);
    qDebug() << "a pixel on the UI was clicked.";
    animationFrames[currentFrameIndex] = canvas;
    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
}

Model::Model(QObject* parent)
    : QObject(parent)
{
    color = qRgba(0, 0, 0, 255);
    canvasWidth = 32;
    canvasHeight = 32;
    canvasScale = 20;
    canvas = Canvas();
    animationFrames.append(canvas);
    currentFrameIndex = 0;
    QTimer::singleShot(10, this, [this]() {
            emit frameAdded(currentFrameIndex);
            qDebug() << "Custom signal emitted after delay!";
        });
    emit updateCanvasWidget(canvas.getImage());
}


//========================================
// New Frame Created
//========================================
    void Model::addFrame(){
        // TODO: what should be the limit of allowable frames the user can make?
        if(animationFrames.size() > 8){
            qDebug() << "TOO MANY FRAMES.";
            return;
        }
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
    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
    // signal model to add frame button
    emit frameAdded(currentFrameIndex);
}

    void Model::stitchSpriteSheet(){
    // Get the size of the new spritesheet
    int spriteSheetSize = canvasWidth * (animationFrames.size());
    // Create a new QPixmap with update dimensions
    QPixmap fullImage(spriteSheetSize, canvasHeight);
    // Make it transparent before copying images over
    fullImage.fill(Qt::transparent);

    QPainter painter(&fullImage);
    int xOffset = 0;

    for (const auto& canvas : animationFrames){
        // copies image from QImage onto QPixmap
       painter.drawImage(xOffset, 0, canvas.getImage());
       xOffset += canvasWidth;
    }
    painter.end();
    // Signal to update animation
    emit spriteSheetUpdated(fullImage);
}

//========================================
// Frame button clicked updates working canvas
//========================================
    void Model::updateCanvas(int index){
        qDebug() << "Canvas index: " << index;
        currentFrameIndex = index;
        canvas = animationFrames[index];
        emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
    }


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
