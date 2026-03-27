/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include "action.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include <iostream>

void Model::handleInput(QPoint point)
{
    canvas.setPixel(point.x(), point.y(), color);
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
    emit updateCanvasWidget(canvas.getImage());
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
        canvas = animationFrames[index];
        //TODO: We want to pass the QImage(from canvas) to CanvasWidget so the UI uses the image the frame relates too.
        //IF the View holds the instance of CanvasWidget then this slot needs to emit a signal that passes canvas.getImage to the view.
        // So that Canvas can change its drawing to the models current image.
        //IF Model holds the instance we pass the QImage directly but need to figure out how to update the Views version. BIG BRAIN.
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

void Model::handleAction() {
    undoStack.push(canvas.getImage());
    redoStack.clear();
    std::cout<<"action handled (added to undo stack)"<<std::endl;
}

void Model::handleUndoPressed() {
    std::cout<<"undo pressed"<<std::endl;

    //temp, ideally disable undo when stack empty
    if(undoStack.isEmpty())
        return;

    redoStack.push(canvas.getImage());

    QImage lastCanvas = undoStack.pop();
    canvas.setImage(lastCanvas);
    emit updateCanvasWidget(lastCanvas.scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
}

void Model::handleRedoPressed() {
    std::cout<<"redo pressed"<<std::endl;

    //temp, ideally disable redo when stack empty
    if(redoStack.isEmpty())
        return;

    undoStack.push(canvas.getImage());

    QImage lastCanvas = redoStack.pop();
    canvas.setImage(lastCanvas);
    emit updateCanvasWidget(lastCanvas.scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
}


