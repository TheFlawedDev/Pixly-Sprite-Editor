/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "model.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include "fill.h"

int burnDodgeAmount = 3;
Model::Brush curBrush;
void Model::handleInput(QPoint point)
{
    //TODO Do brush handling heeerrrreeee
    switch (curBrush){
    //paint
    case PAINT:
        canvas.setPixel(point.x(), point.y(), color);
        break;
    //fill
    case FILL:
        Fill(canvas.getWidth(), canvas.getHeight(), color).fill(point.x(), point.y(), canvas);
        break;
    //burn
    case BURN:
    {
        QRgb colorToBurn = canvas.getPixel(point.x(), point.y());
        int red;
        int green;
        int blue;
        if(qRed(colorToBurn)-burnDodgeAmount > 0)
            red = qRed(colorToBurn) - burnDodgeAmount;
        else {
            red = 0;
        }
        if(qBlue(colorToBurn)-burnDodgeAmount > 0)
            blue = qBlue(colorToBurn) - burnDodgeAmount;
        else {
            blue = 0;
        }
        if(qGreen(colorToBurn)-burnDodgeAmount > 0)
            green = qGreen(colorToBurn) - burnDodgeAmount;
        else {
            green = 0;
        }
        canvas.setPixel(point.x(), point.y(), qRgb(red, green, blue));
        break;
    }
    //dodge
    case DODGE:
    {
        QRgb colorToDodge = canvas.getPixel(point.x(), point.y());
        int red;
        int green;
        int blue;
        if(qRed(colorToDodge)+burnDodgeAmount <= 255)
            red = qRed(colorToDodge) + burnDodgeAmount;
        else {
            red = 255;
        }
        if(qBlue(colorToDodge)+burnDodgeAmount <= 255)
            blue = qBlue(colorToDodge) + burnDodgeAmount;
        else {
            blue = 255;
        }
        if(qGreen(colorToDodge)+burnDodgeAmount <= 255)
            green = qGreen(colorToDodge) + burnDodgeAmount;
        else {
            green = 255;
        }
        canvas.setPixel(point.x(), point.y(), qRgb(red, green, blue));
        break;
    }


    }
    emit updateCanvasWidget(canvas.getImage().scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
}

Model::Model(QObject* parent)
    : QObject(parent)
{
    color = qRgba(0, 0, 0, 255);
    fill = false;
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
     Brush curBrush = PAINT;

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
    color = colorPicker.getColor().rgba();
}

void Model::eyedropperButtonHandle()
{
    QColor color = QColorDialog::getColor();
    emit colorSelectedSignal(color);
}

void Model::burnButtonHandle()
{
    curBrush =  BURN;
}

void Model::dodgeButtonHandle()
{
    curBrush = DODGE;
}

void Model::dodgeBurnSliderHandle(int size)
{
    burnDodgeAmount = size;
}

void Model::onBrushToggle(){
    curBrush = PAINT;
}

void Model::onFillToggle(){
    curBrush = FILL;
}
