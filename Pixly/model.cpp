/**
 * @brief Implementation of the model class
 * @date 3/29/2026
 * @author Matthew Knudson, Jorge Velazquez, and Jack Wakefield
 * Reviewed by: Team
 */

#include "model.h"
#include "fill.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include <QTimer>
#include <QFileDialog>
#include <QJsonArray>

Model::Model(QObject* parent)
    : QObject(parent)
{
    color = qRgba(0, 0, 0, 255);
    fill = false;
    widthValid = false;
    heightValid = false;
    canvasWidth = 32;
    canvasHeight = 32;
    canvasScale = 15;
    canvas = Canvas();
    animationFrames.append(canvas);
    currentFrameIndex = 0;
    QTimer::singleShot(10, this, [this]()
                       {
        emit frameListUpdated(animationFrames.size(), currentFrameIndex);
        qDebug() << "Custom signal emitted after delay!";
    });
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    curBrush = PAINT;
    burnDodgeAmount = 3;
    displayCanvas(canvas.getImage());

    curBrush = PAINT;
    tiledMode = false;
    spriteName = "sprite";
}

void Model::startSetup()
{
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    emit setupIncomplete();

}

QString Model::getSpriteName()
{
    return spriteName;
}

void Model::handleInput(QPoint point)
{
    int x = point.x() / canvasScale;
    int y = point.y() / canvasScale;

    if (tiledMode)
    {
        x %= canvas.getWidth();
        y %= canvas.getHeight();
    }

    switch (curBrush)
    {
    case PAINT:
        canvas.setPixel(x, y, color);
        break;
    case ERASE:
        canvas.setPixel(x, y, qRgba(0,0,0,0));
        qDebug() << "Erase";
        break;
    case FILL:
        Fill(canvasWidth, canvasHeight, color).fill(x, y, canvas);
        break;
    case BURN:
    {
        QRgb colorToBurn = canvas.getPixel(x, y);
        int red;
        int green;
        int blue;
        if (qRed(colorToBurn)-burnDodgeAmount > 0)
            red = qRed(colorToBurn) - burnDodgeAmount;
        else
        {
            red = 0;
        }
        if (qBlue(colorToBurn)-burnDodgeAmount > 0)
            blue = qBlue(colorToBurn) - burnDodgeAmount;
        else
        {
            blue = 0;
        }
        if (qGreen(colorToBurn)-burnDodgeAmount > 0)
            green = qGreen(colorToBurn) - burnDodgeAmount;
        else
        {
            green = 0;
        }
        canvas.setPixel(x, y, qRgb(red, green, blue));
        break;
    }
    //dodge
    case DODGE:
    {
        QRgb colorToDodge = canvas.getPixel(x, y);
        int red;
        int green;
        int blue;
        if (qRed(colorToDodge)+burnDodgeAmount <= 255)
            red = qRed(colorToDodge) + burnDodgeAmount;
        else
        {
            red = 255;
        }
        if (qBlue(colorToDodge)+burnDodgeAmount <= 255)
            blue = qBlue(colorToDodge) + burnDodgeAmount;
        else
        {
            blue = 255;
        }
        if (qGreen(colorToDodge)+burnDodgeAmount <= 255)
            green = qGreen(colorToDodge) + burnDodgeAmount;
        else
        {
            green = 255;
        }
        canvas.setPixel(x, y, qRgb(red, green, blue));
        break;
    }

    case EYEDROPPER:
        QRgb selectedColor = canvas.getPixel(x, y);
        color = selectedColor;
        curBrush = PAINT;
    }
    animationFrames[currentFrameIndex] = canvas;
    emit spriteSheetUpdated(stitchSpriteSheet(), animationFrames.size()); // Signal to update animation: after canvas pixels have been update the spritesheet must be update also. DONT REMOVE!

    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
}

void Model::handleHover(QPoint point)
{
    int x = point.x() / canvasScale;
    int y = point.y() / canvasScale;

    if (tiledMode)
    {
        x %= canvas.getWidth();
        y %= canvas.getHeight();
    }

    if (x >= 0 && x < canvasWidth && y >= 0 && y < canvasHeight)
    {
        Canvas canvasCopy(canvasWidth, canvasHeight);
        canvasCopy.setImage(canvas.getImage());

        QRgb currColor = canvasCopy.getPixel(x, y);
        canvasCopy.setPixel(x, y, qRgba(qRed(currColor), qGreen(currColor), qBlue(currColor) , 150));

        displayCanvas(canvasCopy.getImage());
    }
    else
    {
        displayCanvas(canvas.getImage());
    }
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
    else if (scale > 64)
    {
        canvasScale = 64;
    }
    else
    {
        canvasScale = scale;
    }

    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
}

//========================================
// New Frame Created
//========================================

void Model::addFrame()
{
    // return if the size exceeds 8 items.
    if(animationFrames.size() > 8)
    {
        return;
    }

    // add previous canvas to list of canvases
    animationFrames.append(animationFrames[currentFrameIndex]);
    // update frame count index to last position
    currentFrameIndex = animationFrames.size()-1;
    // update current working canvas
    canvas = animationFrames[currentFrameIndex];
    //update spritesheet with the new canvas
    emit spriteSheetUpdated(stitchSpriteSheet(), animationFrames.size()); // Signal to update animation
    undoStack.clear();
    redoStack.clear();
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
    emit frameListUpdated(animationFrames.size(), currentFrameIndex); // signal model to add frame button
}
QPixmap Model::stitchSpriteSheet()
{
    int spriteSheetSize = canvasWidth * (animationFrames.size()); // Get the size of the new spritesheet
    QPixmap fullImage(spriteSheetSize, canvasHeight); // Create a new QPixmap with update dimensions
    fullImage.fill(Qt::transparent); // Make it transparent before copying images over
    QPainter painter(&fullImage);
    int xOffset = 0;

    for (const auto& canvas : animationFrames)
    {
        painter.drawImage(xOffset, 0, canvas.getImage()); // copies image from QImage onto QPixmap
        xOffset += canvasWidth;
    }
    painter.end();
    return fullImage;
}

//========================================
// Frame button clicked updates working canvas
//========================================
void Model::updateCanvas(int index)
{
        qDebug() << "Canvas index: " << index;
        currentFrameIndex = index;
        canvas = animationFrames[index];
        undoStack.clear();
        redoStack.clear();
        emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));

        displayCanvas(canvas.getImage());

        emit frameListUpdated(animationFrames.size(), currentFrameIndex);
}

void Model::deleteCurrentFrame()
{
    // Prevent deleting the very last frame
    if (animationFrames.size() <= 1)
    {
        return;
    }

    // Remove the active frame
    animationFrames.removeAt(currentFrameIndex);

    // Adjust the index (if we deleted the last frame in the list, step back by 1)
    if (currentFrameIndex >= animationFrames.size())
    {
        currentFrameIndex = animationFrames.size() - 1;
    }

    // Update the active working canvas pointer
    canvas = animationFrames[currentFrameIndex];

    // Rebuild the sprite sheet for the animation preview
    emit spriteSheetUpdated(stitchSpriteSheet(), animationFrames.size()); // Signal to update animation


    undoStack.clear();
    redoStack.clear();

    // Tell the View to update the large central drawing area
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
    emit frameListUpdated(animationFrames.size(), currentFrameIndex);
}


void Model::saveSspFile(QString fileName)
{
    // QFile saveFile(QString::fromStdString(spriteName) + ".ssp");
    QFile saveFile(fileName);

    if (!saveFile.open(QIODevice::WriteOnly))
    {
        // emit // TODO: Couldn't open save file.
    }

    QPixmap spriteSheet = stitchSpriteSheet();
    Canvas sheetCanvas{spriteSheet.width(), spriteSheet.height()};
    sheetCanvas.setImage(spriteSheet.toImage());

    QJsonObject jsonCanvas{sheetCanvas.toJson(animationFrames.count())};
    saveFile.write(QJsonDocument(jsonCanvas).toJson());
}

void Model::loadSspFile(QString fileName)
{
    QFile loadFile(fileName);

    if (!loadFile.open(QIODevice::ReadOnly))
    {
        // emit // TODO: Couldn't open save file.
    }

    QByteArray saveData = loadFile.readAll();
    QJsonDocument loadDoc(QJsonDocument::fromJson(saveData));
    QJsonObject jsonData = loadDoc.object();

    int frameCount = 1;
    if (jsonData.contains("frames")){
        frameCount = jsonData.value("frames").toInt();
    }
    int frameHeight = jsonData.value("height").toInt();
    int frameWidth = jsonData.value("width").toInt() / frameCount;


    Canvas tempCanvas = Canvas::fromJson(jsonData);
    QImage spriteSheet = tempCanvas.getImage();
    animationFrames.clear();
    for (int i = 0; i < frameCount; i++){
        QRect cropRect(i*frameWidth, 0, frameWidth, frameHeight);
        Canvas currentFrame{frameWidth, frameHeight};
        currentFrame.setImage(spriteSheet.copy(cropRect));
        animationFrames.append(currentFrame);
    }
    canvas = animationFrames[0];
    currentFrameIndex = 0;

    displayCanvas(canvas.getImage());
    emit spriteSheetUpdated(stitchSpriteSheet(), animationFrames.size()); // Signal to update animation
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    emit frameListUpdated(animationFrames.size(), currentFrameIndex); // signal model to add frame button

    undoStack.clear();
    redoStack.clear();

    canvasWidth = canvas.getWidth();
    canvasHeight = canvas.getHeight();
}

//========================================
// Button Dialog
//========================================

void Model::colorButtonHandle()
{
    color = colorPicker.getColor(Qt::white, nullptr, "Pick Color", QColorDialog::ShowAlphaChannel).rgba();
}

void Model::eyedropperButtonHandle()
{
    curBrush = EYEDROPPER;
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

void Model::onFillToggle()
{
    curBrush = FILL;
}

void Model::onBrushToggle()
{
    curBrush = PAINT;
}

void Model::onEraseToggle()
{
    curBrush = ERASE;
}

void Model::toggleTiledMode()
{
    tiledMode = !tiledMode;

    displayCanvas(canvas.getImage());
}

void Model::handleAction()
{
    undoStack.push(canvas.getImage());
    redoStack.clear();
}

void Model::handleUndoPressed()
{
    if(undoStack.isEmpty())
    {
        return;
    }

    redoStack.push(canvas.getImage());

    canvas.setImage(undoStack.pop());
    animationFrames[currentFrameIndex] = canvas;
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));

    displayCanvas(canvas.getImage());
}

void Model::handleRedoPressed()
{
    if(redoStack.isEmpty())
    {
        return;
    }

    undoStack.push(canvas.getImage());

    canvas.setImage(redoStack.pop());
    animationFrames[currentFrameIndex] = canvas;
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));

    displayCanvas(canvas.getImage());
}

void Model::handleWidthInput(int width)
{
    qDebug() << "Width: " << width;

    if (width >= 8 && width <= 64)
    {
        canvasWidth = width;
        widthValid = true;
    }
}

void Model::handleHeightInput(int height)
{
    qDebug() << "Height: " << height;

    if (height >= 8 && height <= 64)
    {
        canvasHeight = height;
        heightValid = true;
    }
}

void Model::handleSetup()
{
    if (widthValid && heightValid && (canvasWidth == canvasHeight))
    {
        qDebug() << "Start!";

        animationFrames.clear();
        currentFrameIndex = 0;

        canvas = Canvas(canvasWidth, canvasHeight);
        animationFrames.append(canvas);

        QTimer::singleShot(10, this, [this]()
                           {
            emit frameListUpdated(animationFrames.size(), currentFrameIndex);
            qDebug() << "Custom signal emitted after delay!";
        });

        emit spriteSheetUpdated(stitchSpriteSheet(), animationFrames.size()); // Signal to update animation
        emit setupComplete();
        displayCanvas(canvas.getImage());
    }
}

void Model::handleTransparencySlider(int value)\
{
    color = qRgba(qRed(color), qGreen(color), qBlue(color), value);
}


void Model::displayCanvas(const QImage& canvasData)
{
    if (tiledMode)
    {
        QImage canvasToDisplay(canvasWidth * 3, canvasHeight * 3, QImage::Format_ARGB32);
        canvasToDisplay.fill(Qt::transparent);
        QPainter painter(&canvasToDisplay);
        for (int y = 0; y < 3; y++)
        {
            for (int x = 0; x < 3; x++)
            {
                painter.drawImage(QPoint(x * canvasWidth, y * canvasHeight), canvasData);
            }
        }
        painter.end();
        emit updateCanvasWidget(canvasToDisplay.scaled(canvasWidth * 3 * canvasScale, canvasHeight * 3 * canvasScale));
    }
    else
    {
        emit updateCanvasWidget(canvasData.scaled(canvasWidth * canvasScale, canvasHeight * canvasScale));
    }
}

