/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include <iostream>

Model::Model(QObject* parent)
    : QObject{parent}
{
    //TODO: when model is initialize with the user defined canvas W x H,
    // we need to append this first canvas (frame ZERO) to 'animationFrames' to prevent
    // the spritesheet from missing the first Canvas.
    // uncomment below after setting models initial state.
    // animationFrames.append(canvas);
    // currentFrameIndex = 0;

}

//========================================
// New Frame Created
//========================================
void Model::addFrame(){
    // new blank canvas
    // Canvas newFrame(canvasWidth, canvasHeight);
    QImage newFrame(canvasWidth, canvasHeight, QImage::Format_ARGB32);
    newFrame.fill(Qt::transparent);
    // add new canvas to list of canvases
    animationFrames.append(newFrame);
    // update frame count index to last position
    currentFrameIndex = animationFrames.size()-1;
    // update current working canvas
    // canvas = animationFrames[currentFrameIndex]; Dont need? just use index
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

    // might've messed up
    for (int i = 0; i < animationFrames.size(); i++){
        // copies image from QImage onto QPixmap
       painter.drawImage(xDifference, 0, animationFrames[currentFrameIndex]);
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

    // QJsonObject gameObject = animationFrames[currentFrameIndex].toJson();// TODO: how to get JSON from QImage w/o canvas
    // saveFile.write(QJsonDocument(gameObject).toJson());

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



// potential handling for canvaswidget

void Model::handleCanvasUpdated(QImage newCanvasData) {
    undoStack.push(newCanvasData);
    redoStack.emplace(); //clears redos?

    std::cout<<"added to undoStack"<<std::endl;
}

void Model::handleUndoPressed() {
    std::cout<<"reached undo handle"<<std::endl;
    //temp, ideally disable undo when stack empty
    if(undoStack.empty())
        return;

    std::cout<<"reached inside undo handle"<<std::endl;

    QImage lastCanvas = undoStack.top();
    emit undoCanvas(lastCanvas);

    //todo update redo stack
    redoStack.push(lastCanvas);


    undoStack.pop();

}

void Model::handleUpdateRedoStack(QImage oldCanvasData) {
    redoStack.push(oldCanvasData);

    std::cout<<"added to redoStack"<<std::endl;
}


void Model::handleRedoPressed() {
    std::cout<<"reached redo handle"<<std::endl;
    //temp, ideally disable redo when stack empty
    if(redoStack.empty())
        return;

    std::cout<<"reached inside redo handle"<<std::endl;

    //todo
    QImage lastCanvas = redoStack.top();
    emit redoCanvas(lastCanvas);
    undoStack.push(lastCanvas);
    redoStack.pop();
}
