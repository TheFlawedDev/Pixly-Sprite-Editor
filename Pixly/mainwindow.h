/**
 * @brief A QMainWindow that displays the entire sprite editor
 * @date 3/29/2026
 * @authors Team
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "model.h"
#include "workspace.h"
#include <QMainWindow>
#include "animation.h"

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
    Ui::MainWindow* ui;
    Workspace* workspace;
    Animation* animation;
    QPixmap* animationSheet;
    float animationDuration;
    float animationScaling;
    bool animationLooping;
    void applyDropShadow(QWidget* widget);
    QFont buttonPixelFont;


public slots:
    /**
     * @brief on_Load_Button_clicked displays file dialog
     */
    void on_Load_Button_clicked();

    /**
     * @brief on_Save_Button_clicked displays file dialog
     */
    void on_Save_Button_clicked();

    /**
     * @brief on_Undo_Button_clicked
     */
    void on_Undo_Button_clicked();

    /**
     * @brief on_Redo_Button_clicked
     */
    void on_Redo_Button_clicked();

    /**
     * @brief on_Brush_Button_clicked
     */
    void on_Brush_Button_clicked();

    /**
     * @brief on_Erase_Button_clicked
     */
    void on_Erase_Button_clicked();

    /**
     * @brief on_Eyedropper_Button_clicked
     */
    void on_Eyedropper_Button_clicked();

    /**
     * @brief on_Fill_Button_clicked
     */
    void on_Fill_Button_clicked();

    /**
     * @brief on_Tile_Button_clicked
     */
    void on_Tile_Button_clicked();

    /**
     * @brief on_Burn_Button_clicked
     */
    void on_Burn_Button_clicked();

    /**
     * @brief on_Dodge_Button_clicked
     */
    void on_Dodge_Button_clicked();


    // DO NOT USE on_X_Y convention for non-widgets!
    /**
     * @brief sync_Frame_Buttons Updates the Frame Container in UI when interacted with.
     * @param totalFrames The size of all the frames.
     * @param activeIndex The index of the current frame.
     */
    void Sync_Frame_Buttons(int totalFrames, int activeIndex);

    /**
     * @brief DeleteFrame_Button_clicked
     */
    void DeleteFrame_Button_clicked();

    /**
     * @brief BurnDodge_Slider_sliderMoved
     * @param size
     */
    void BurnDodge_Slider_sliderMoved(int size);
    /**
     * @brief Sprite_Sheet_Updated Updates preview animation.
     * @param spritesheet A QPixmap of the working spritesheet.
     * @param frameCount The number of frames in the spritesheet.
     */
    void Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount);

    /**
     * @brief Sprite_Size_Slider_Moved
     * @param size
     */
    void Sprite_Size_Slider_Moved(int size);

    /**
     * @brief Sprite_FPS_Changed
     * @param fps
     */
    void Sprite_FPS_Changed(float fps);

    /**
     * @brief Sprite_Looping_Set
     * @param looping
     */
    void Sprite_Looping_Set(bool looping);

    /**
     * @brief Sprite_Play_Button_Pressed
     */
    void Sprite_Play_Button_Pressed();

    /**
     * @brief Base_Image_Updated
     * @param baseImage
     */
    void Base_Image_Updated(QPixmap baseImage);

    /**
     * @brief on_Width_Input_valueChanged
     * @param arg1
     */
    void on_Width_Input_valueChanged(int arg1);

    /**
     * @brief on_Height_Input_valueChanged
     * @param arg1
     */
    void on_Height_Input_valueChanged(int arg1);

    /**
     * @brief on_Done_Buton_clicked
     */
    void on_Done_Buton_clicked();

    /**
     * @brief handleSetupComplete
     */
    void handleSetupComplete();

    /**
     * @brief handleSetupIncomplete
     */
    void handleSetupIncomplete();

signals:

    void burnDodgeSliderSignal(int size);

    void burnSignal();

    void dodgeSignal();

    void loadSignal();

    void saveSignal();

    void undoSignal();

    void redoSignal();

    void brushSignal();

    void eraseSignal();

    void eyedropperSignal();

    void fillSignal();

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

    void sizeSignal();

    void colorSignal();

    void saveFile(QString fileName);

    void loadFile(QString fileName);

    void widthSignal(int width);

    void heightSignal(int height);

    void setupSignal();

};

#endif // MAINWINDOW_H
