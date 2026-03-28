/*
 * MainWindow
 *
 * 3/23/2026
 * Team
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
    MainWindow(Model* model, QWidget* parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow* ui;
    Workspace* workspace;
    Animation* animation;
    QPixmap* animationSheet;
    float animationDuration;
    float animationScaling;

private slots:
    void on_Load_Button_clicked();

    void on_Save_Button_clicked();

    void on_Undo_Button_clicked();

    void on_Redo_Button_clicked();

    void on_Brush_Button_clicked();

    void on_Erase_Button_clicked();

    void on_Eyedropper_Button_clicked();

    void on_Fill_Button_clicked();

    void on_Tile_Button_clicked();

    void on_Burn_Button_clicked();

    void on_Dodge_Button_clicked();

    /*
     * @brief Creates a new frame button in Frame container.
     */
    void on_Sync_Frame_Buttons(int totalFrames, int activeIndex);

    void on_DeleteFrame_Button_clicked();

    void on_BurnDodge_Slider_sliderMoved(int size);

    void on_Sprite_Sheet_Updated(QPixmap spritesheet, int frameCount);

    void on_Sprite_Size_Slider_Moved(int size);

    void on_Sprite_Play_Button_Pressed();

    void on_Base_Image_Updated(QPixmap baseImage);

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

    /*
     * @brief Sends the number in the frame buttons title to the Model.
     */
    void frameSelectedByUser(int index);

    void deleteFrameSignal(int index);

    void sizeSignal();

    void colorSignal();

};

#endif // MAINWINDOW_H
