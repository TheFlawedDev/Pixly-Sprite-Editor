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

    void on_Width_Input_valueChanged(int arg1);

    void on_Height_Input_valueChanged(int arg1);

    void on_Done_Buton_clicked();

    void handleSetupComplete();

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

    /*
     * @brief Sends the number in the frame buttons title to the Model.
     */
    void frameSelectedByUser(int index);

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
