/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>

Model::Model(QObject* parent)
    : QObject{parent}
{
    //TODO: when model is initialize with the user defined canvas W x H,
    // we need to append this first canvas (frame ZERO) to 'animationFrames' to prevent
    // the spritesheet from missing the first Canvas.
    // uncomment below after setting models initial state.
     animationFrames.append(canvas);
     currentFrameIndex = 0;
}

//========================================
// New Frame Created
//========================================
    void Model::addFrame(){
        // TODO: what should be the limit of allowable frames the user can make?
        if(animationFrames.size() > 2){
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
    // signal model to add frame button
    emit frameAdded();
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
