/**
 * @brief Implementation of the model class
 * @date 3/29/2026
 * @author Matthew Knudson, Jorge Velazquez, and Jack Wakefield
 * Reviewed by: [Name]
 */

#include "model.h"
#include "fill.h"
#include <QFile>
#include <QPixmap>
#include <QPainter>
#include <QColorDialog>
#include <QTimer>
#include <QFileDialog>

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
    QTimer::singleShot(10, this, [this]() {
        emit frameListUpdated(animationFrames.size(), currentFrameIndex);
        qDebug() << "Custom signal emitted after delay!";
    });
    // emit updateCanvasWidget(canvas.getImage());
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
    int rawX = point.x() / canvasScale;
    int rawY = point.y() / canvasScale;

    int x = rawX;
    int y = rawY;

    if (tiledMode)
    {
        int w = canvas.getWidth();
        int h = canvas.getHeight();

        // wrap for drawing
        x %= w;
        y %= h;

        if (x < 0) x += w;
        if (y < 0) y += h;

        // detect crossing tile boundary in RAW space
        int dx = rawX - lastPoint.x();
        int dy = rawY - lastPoint.y();

        if (abs(dx) >= w || abs(dy) >= h)
        {
            lmClicked = false;
        }
    }

    int dx = rawX - lastPoint.x();
    int dy = rawY - lastPoint.y();

    int steps = std::max(abs(dx), abs(dy));
    if (steps == 0) steps = 1;

    //TODO Do brush handling here
    switch (curBrush){
    //paint
    case PAINT:
        canvas.setPixel(x, y, color);

        if (lmClicked)
        {
            for (int i = 0; i <= steps; i++)
            {
                float t = i / (float)steps;

                // interpolate in RAW space
                int px = lastPoint.x() + t * dx;
                int py = lastPoint.y() + t * dy;

                // wrap only when drawing
                if (tiledMode)
                {
                    px %= canvas.getWidth();
                    py %= canvas.getHeight();

                    if (px < 0) px += canvas.getWidth();
                    if (py < 0) py += canvas.getHeight();
                }

                canvas.setPixel(px, py, color);
            }
        }

        break;
    //erase
    case ERASE:
        canvas.setPixel(x, y, qRgba(0,0,0,0));
        qDebug() << "Erase";
        break;
    //fill
    case FILL:
        Fill(canvasWidth, canvasHeight, color).fill(x, y, canvas);
        break;
    //burn
    case BURN:
    {
        QRgb colorToBurn = canvas.getPixel(x, y);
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
        canvas.setPixel(x, y, qRgb(red, green, blue));
        break;
    }

    case EYEDROPPER:
        QRgb selectedColor = canvas.getPixel(x, y);
        color = selectedColor;
        curBrush = PAINT;
    }
    animationFrames[currentFrameIndex] = canvas;
    stitchSpriteSheet();// after canvas pixels have been update the spritesheet must be update also. DONT REMOVE!

    lastPoint = QPoint(rawX, rawY);
    lmClicked = true;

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
    if(animationFrames.size() > 8){
        return;
    }
    // add previous canvas to list of canvases
    animationFrames.append(animationFrames[currentFrameIndex]);
    // update frame count index to last position
    currentFrameIndex = animationFrames.size()-1;
    // update current working canvas
    canvas = animationFrames[currentFrameIndex];
    //update spritesheet with the new canvas
    stitchSpriteSheet();

    undoStack.clear();
    redoStack.clear();

    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
    // signal model to add frame button
    emit frameListUpdated(animationFrames.size(), currentFrameIndex);
}

void Model::stitchSpriteSheet()
{
    // Get the size of the new spritesheet
    int spriteSheetSize = canvasWidth * (animationFrames.size());
    // Create a new QPixmap with update dimensions
    QPixmap fullImage(spriteSheetSize, canvasHeight);
    // Make it transparent before copying images over
    fullImage.fill(Qt::transparent);

    QPainter painter(&fullImage);
    int xOffset = 0;

    for (const auto& canvas : animationFrames)
    {
        // copies image from QImage onto QPixmap
        painter.drawImage(xOffset, 0, canvas.getImage());
        xOffset += canvasWidth;
    }
    painter.end();
    // Signal to update animation
    emit spriteSheetUpdated(fullImage, animationFrames.size());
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
    if (animationFrames.size() <= 1) {
        return;
    }

    // Remove the active frame
    animationFrames.removeAt(currentFrameIndex);

    // Adjust the index (if we deleted the last frame in the list, step back by 1)
    if (currentFrameIndex >= animationFrames.size()) {
        currentFrameIndex = animationFrames.size() - 1;
    }

    // Update the active working canvas pointer
    canvas = animationFrames[currentFrameIndex];

    // Rebuild the sprite sheet for the animation preview
    stitchSpriteSheet();

    undoStack.clear();
    redoStack.clear();

    // Tell the View to update the large central drawing area
    emit updateAnimationBase(QPixmap::fromImage(canvas.getImage()));
    displayCanvas(canvas.getImage());
    emit frameListUpdated(animationFrames.size(), currentFrameIndex);
}


void Model::saveSspFile(QString fileName) const
{
    // QFile saveFile(QString::fromStdString(spriteName) + ".ssp");
    QFile saveFile(fileName);

    if (!saveFile.open(QIODevice::WriteOnly))
    {
        // emit // TODO: Couldn't open save file.
    }

    QJsonObject gameObject = canvas.toJson();
    saveFile.write(QJsonDocument(gameObject).toJson());
}

void Model::loadSspFile(QString fileName)
{
    // QJsonObject loadedSprite = QFileDialog::getOpenFileContent();

    QFile loadFile(fileName);

    if (!loadFile.open(QIODevice::ReadOnly))
    {
        // emit // TODO: Couldn't open save file.
    }

    QByteArray saveData = loadFile.readAll();

    QJsonDocument loadDoc(QJsonDocument::fromJson(saveData));

    canvas = Canvas::fromJson(loadDoc.object());

    displayCanvas(canvas.getImage());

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
    lmClicked = false;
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

        QTimer::singleShot(10, this, [this]() {
               emit frameListUpdated(animationFrames.size(), currentFrameIndex);
               qDebug() << "Custom signal emitted after delay!";
        });

        emit stitchSpriteSheet();
        emit setupComplete();
        displayCanvas(canvas.getImage());
    }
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

