/**
 * @brief Model for the sprite editor that handles all internal logic.
 * @date 3/24/2026
 * @authors Matthew Knudson, Jorge Velazquez, Benjamin Lingwall, and Jack Wakefield
 * Reviewed by: Team
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvas.h"
#include <QObject>
#include <QPixmap>
#include <QStack>
#include <QColorDialog>

class Model : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief Model Constructor from the sprite editor model.
     * @param parent QObject
     */
    explicit Model(QObject* parent = nullptr);

    enum Brush {PAINT, ERASE, FILL, BURN, DODGE, EYEDROPPER};

    /**
     * @brief startSetup Starts the model by signaling the view after connections have been made.
     */
    void startSetup();

public slots:
    /**
     * @brief handleInput Updates the model so canvas holds the correct input values.
     * @param point Point in the unscaled canvas where the input occurred.
     */
    void handleInput(QPoint point);

    /**
     * @brief handleHover Updated the view to display the canvas where the pixel that is hovered over is hilighted.
     * @param point Point where the mouse is being hovered.
     */
    void handleHover(QPoint point);

    /**
     * @brief handleScrollInput Updates the scale of the canvas based on the scroll.
     * @param scrollAmount Amount of scroll input.
     */
    void handleScrollInput(int scrollAmount);

    /**
     * @brief addFrame Creates a new working Canvas.
     */
    void addFrame();

    /**
     * @brief updateCanvas Updates canvas interacted by model.
     * @param index The frame the in the ui represented as an index in the model.
     */
    void updateCanvas(int index);

    /**
     * @brief deleteCurrentFrame Removes the canvas in the list.
     */
    void deleteCurrentFrame();

    /**
     * @brief saveSspFile Saves the current canvas to a .ssp file with the specified name.
     * @param fileName Name of the file to be saved.
     */
    void saveSspFile(QString fileName);
    /**
     * @brief loadSspFile Loads the specified .ssp file into the canvas to be displayed.
     * @param fileName Neme of the file to be loaded.
     */
    void loadSspFile(QString fileName);

    /**
     * @brief saveSspSpriteSheet Saves the current frames to a .ssp file with the specified name.
     * @param fileName Name of the file to be saved.
     */
    void colorButtonHandle();

    /**
     * @brief eyedropperButtonHandle Handles the selection of the eyedropper tool.
     */
    void eyedropperButtonHandle();

    /**
     * @brief burnButtonHandle Updates tool to the burn tool.
     */
    void burnButtonHandle();

    /**
     * @brief dodgeButtonHandle Updates tool to the dodge tool.
     */
    void dodgeButtonHandle();

    /**
     * @brief dodgeBurnSliderHandle Updates slider slide.
     * @param size The size of the slider.
     */
    void dodgeBurnSliderHandle(int size);

    /**
     * @brief onFillToggle Sets current brush (curBrush) to FILL.
     */
    void onFillToggle();

    /**
     * @brief onBrushToggle Sets current brush (curBrush) to PAINT.
     */
    void onBrushToggle();

    /**
     * @brief onEraseToggle Sets current brush (curBrush) to ERASE.
     */
    void onEraseToggle();

    /**
     * @brief toggleTiledMode Toggles the boolean for tiled mode and updates the display.
     */
    void toggleTiledMode();

    /**
     * @brief handleAction Updates the undo and redo stack.
     */
    void handleAction();

    /**
     * @brief handleUndoPressed Updates the canvas being displayed as well as the undo and redo stack appropriatley.
     */
    void handleUndoPressed();

    /**
     * @brief handleRedoPressedUpdates the canvas being displayed as well as the undo and redo stack appropriatley.
     */
    void handleRedoPressed();

    /**
     * @brief handleWidthInput Takes the given int and assigns it to be the canvas width.
     * @param width int representing number of pixels wide
     */
    void handleWidthInput(int width);

    /**
     * @brief handleHeightInput Takes the given int and assigns it to tbe the canvas height.
     * @param height int representing number of pixels tall
     */
    void handleHeightInput(int height);

    /**
     * @brief handleSetup Validates the dimensions are square (height = width), then resets animation frames creates a new canvas,
     *        and intializes first frame.
     */
    void handleSetup();

    /**
     * @brief handleTransparencySlider Based on the range of 0-255 update the alpha value of the currently selected color.
     * @param value int value representing transparency from 0-255
     */
    void handleTransparencySlider(int value);

signals:
    /**
     * @brief updateCanvasWidget Updates the canvas widget to display the current canvas.
     * @param image QImage to be displayed in the canvas
     */
    void updateCanvasWidget(QImage image);

    /**
     * @brief updateAnimationBase Signals the view that the image to display for the animation preview, when not animating,
     * has changed.
     * @param baseImage The new static image to display for the animation preview.
     */
    void updateAnimationBase(QPixmap baseImage);

    /**
     * @brief spriteSheetUpdated Signals to View a sprite sheet update, allowing
     * animation to be updated with the current canvas.
     * @param spriteSheet The updated sprite sheet.
     * @param frameCount The frames in the spritesheet.
     */
    void spriteSheetUpdated(QPixmap spriteSheet, int frameCount);

    /**
     * @brief frameListUpdated Signals the View that a new frame was added successfully.
     * @param totalFrames The size of the models Canvas list.
     * @param activeIndex The current Canvas.
     */
    void frameListUpdated(int totalFrames, int activeIndex);

    /**
     * @brief colorSelectedSignal Signals the View that a new color has been selected to paint with.
     * @param color RGBA values of current color selected
     */
    void colorSelectedSignal(QRgb color);

    /**
     * @brief setupIncomplete Signal to be emitted initially before canvas size has been selected.
     */
    void setupIncomplete();

    /**
     * @brief setupComplete Signal to be emitted after canvas size has been selected.
     */
    void setupComplete();

private:

    /**
     * @brief stitchSpriteSheet Helper method to stitch Canvas together into a QPixmap for animation.
     */
    QPixmap stitchSpriteSheet();

    /**
     * @brief displayCanvas Updates the canvas and any tiling view labels.
     * @param canvasData The updated canvas to display.
     */
    void displayCanvas(const QImage& canvasData);

    // Canvas
    Canvas canvas;
    int canvasWidth;
    int canvasHeight;
    double canvasScale;

    // Tools
    QRgb color;
    int burnDodgeAmount;
    Brush curBrush;
    QColorDialog colorPicker;
    QStack<QImage> undoStack;
    QStack<QImage> redoStack;

    // Animation
    QList<Canvas> animationFrames;
    int currentFrameIndex;

    // Settings
    bool tiledMode;

    // Other
    bool widthValid;
    bool heightValid;
};

#endif
