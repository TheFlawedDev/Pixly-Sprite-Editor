/**
 * @brief A QMainWindow that displays the entire sprite editor
 * @date 3/29/2026
 * @authors Team
 * Checked by Petros Flagg
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "model.h"
#include "workspace.h"
#include "animation.h"
#include <QMainWindow>
#include <QGraphicsColorizeEffect>

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief MainWindow sets up connections
     * @param model for method access
     * @param parent QWidget
     */
    MainWindow(Model* model, QWidget* parent = nullptr);

    /**
     * @brief Destructor for MainWindow
     */
    ~MainWindow();

private:
    /**
     * @brief ui
     * The ui element that mainwindow will conect to.
    */
    Ui::MainWindow* ui;
    /**
     * @brief workspace
     * The workspace instance that the user will paint onto
     */
    Workspace* workspace;
    /**
     * @brief animation
     * The animation class instance that will handle changing of frames and animation of frames.
     */
    Animation* animation;
    /**
     * @brief animationSheet
     * The animation sheet instance that handles the placement of sprite frames for animation.
     */
    QPixmap* animationSheet;
    /**
     * @brief animationDuration
     * How long each frame should last.
     */
    float animationDuration;
    /**
     * @brief animationScaling
     * The size of the animation.
     */
    float animationScaling;
    /**
     * @brief animationLooping
     * Whether the animation is looping or not.
     */
    bool animationLooping;
    /**
     * @brief applyDropShadow
     * @param widget
     *
     * To apply drop shadow to certain UI elements for aesthetics.
     */
    void applyDropShadow(QWidget* widget);
    /**
     * @brief buttonPixelFont
     * The font for certain buttons, to be used for non tool buttons.
     */
    QFont buttonPixelFont;
    /**
     * @brief colorizer
     * The coloring effect for the color preview.
     */
    QGraphicsColorizeEffect* colorizer;


public slots:
    /**
     * @brief on_Load_Button_clicked displays file dialog
     *
     * Loads the sprite file.
     */
    void on_Load_Button_clicked();

    /**
     * @brief on_Save_Button_clicked displays file dialog
     *
     * Saves the sprite to a file.
     */
    void on_Save_Button_clicked();

    /**
     * @brief on_Burn_Button_clicked
     *
     * Changes the current tool to burn.
     */
    void on_Burn_Button_clicked();

    /**
     * @brief on_Dodge_Button_clicked
     *
     * Changes the current tool to dodge.
     */
    void on_Dodge_Button_clicked();


    /**
     * @brief sync_Frame_Buttons Updates the Frame Container in UI when interacted with.
     * @param totalFrames The size of all the frames.
     * @param activeIndex The index of the current frame.
     *
     * Syncronizes frame container buttons based on number of frames and buttons.
     */
    void Sync_Frame_Buttons(int totalFrames, int activeIndex);


    /**
     * @brief BurnDodge_Slider_sliderMoved
     * @param size
     *
     * This changes the intensity of both the burn and dodge tools.
     */
    void BurnDodge_Slider_sliderMoved(int size);
    /**
     * @brief Sprite_Sheet_Updated Updates preview animation.
     * @param spritesheet A QPixmap of the working spritesheet.
     * @param frameCount The number of frames in the spritesheet.
     *
     * Shows an updated preview of the sprite sheet.
     */
    void Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount);

    /**
     * @brief Sprite_Size_Slider_Moved Resizes the animation preview.
     * @param size The new size setting from the slider.
     */
    void Sprite_Size_Slider_Moved(int size);

    /**
     * @brief Sprite_FPS_Changed Changes the FPS of the animation preview.
     * @param fps The new fps.
     */
    void Sprite_FPS_Changed(float fps);

    /**
     * @brief Sprite_Looping_Set Sets whether an animation loops or not.
     * Also stops a currently looping animation if set to false.
     * @param looping If the animation should loop or not.
     */
    void Sprite_Looping_Set(bool looping);

    /**
     * @brief Sprite_Play_Button_Pressed Plays the animation currently contained in the sprites.
     */
    void Sprite_Play_Button_Pressed();

    /**
     * @brief Base_Image_Updated Updates the base image of the sprite that's previewed in response to the model.
     * @param baseImage The new static image to display.
     */
    void Base_Image_Updated(QPixmap baseImage);

    /**
     * @brief on_Width_Input_valueChanged
     * @param arg1
     *
     * Change the width of the image to the selected value.
     */
    void on_Width_Input_valueChanged(int arg1);

    /**
     * @brief on_Height_Input_valueChanged
     * @param arg1
     *
     * Change the height of the image.
     */
    void on_Height_Input_valueChanged(int arg1);

    /**
     * @brief handleSetupComplete
     *
     * Handles setup of the sprite editor.
     */
    void handleSetupComplete();

    /**
     * @brief handleSetupIncomplete
     *
     * Tells the model that the setup was incomplete.
     */
    void handleSetupIncomplete();

    /**
     * @brief updateColorPreview Updates the color preview label.
     * @param color The color to change the preview to.
     */
    void updateColorPreview(QRgb color);

signals:

    /**
     * @brief burnDodgeSliderSignal
     * @param size
     *
     * Signal to be sent that designates intensity of burn and dodge. Sent to model.
     */
    void burnDodgeSliderSignal(int size);

    /**
     * @brief burnSignal
     *
     * Changes the current tool to burn. Sent to model.
     */
    void burnSignal();

    /**
     * @brief dodgeSignal
     *
     * Changes the current to to dodge. Sent to model.
     */
    void dodgeSignal();

    /**
     * @brief loadSignal
     *
     * Loads the sprite. Sent to model.
     */
    void loadSignal();


    /**
     * @brief saveSignal
     *
     * Saves the sprite. Sent to model.
     */
    void saveSignal();

    /**
     * @brief undoSignal
     *
     * Undoes the previous action. Sent to model.
     */
    void undoSignal();

    /**
     * @brief redoSignal
     *
     * Redoes the last undone action. Sent to model.
     */
    void redoSignal();

    /**
     * @brief brushSignal
     *
     * Changes the current tool to brush. Sent to model.
     */
    void brushSignal();

    /**
     * @brief eraseSignal
     *
     * Changes the current tool to erase. Sent to model.
     */
    void eraseSignal();

    /**
     * @brief eyedropperSignal
     *
     * Sets the current tool to eyedropper. Sent to model.
     */
    void eyedropperSignal();

    /**
     * @brief fillSignal
     *
     * Sets the current tool to fill. Sent to model.
     */
    void fillSignal();

    /**
     * @brief tileSignal
     *
     * Activates tiling. Sent to model.
     */
    void tileSignal();

    /**
     * @brief frameSelectedByUser Sends the number in the frame buttons title to the Model.
     * @param index The number in the buttons title.
     */
    void frameSelectedByUser(int index);
    /**
     * @brief deleteFrameSignal Sends the number in the frame buttons title to the Model.
     * @param index The number in the buttons title.
     */
    void deleteFrameSignal(int index);

    /**
     * @brief sizeSignal
     *
     * Changes the size of the brush. Sent to model.
     */
    void sizeSignal();

    /**
     * @brief colorSignal
     *
     * Changes the color of the brush. Sent to model.
     */
    void colorSignal();

    /**
     * @brief saveFile
     * @param fileName
     *
     * Saves the file sprite. Sent to model.
     */
    void saveFile(QString fileName);

    /**
     * @brief loadFile
     * @param fileName
     *
     * Loads the designated file, named fileName, from the file system. Sent to model.
     */
    void loadFile(QString fileName);

    /**
     * @brief widthSignal
     * @param width
     *
     * Changes the width of the sprite. Sent to model.
     */
    void widthSignal(int width);

    /**
     * @brief heightSignal
     * @param height
     *
     * Changes the height of the sprite. Sent to model.
     */
    void heightSignal(int height);

    /**
     * @brief setupSignal
     *
     * Signals that setup is complete. Sent to model.
     */
    void setupSignal();

};

#endif // MAINWINDOW_H
