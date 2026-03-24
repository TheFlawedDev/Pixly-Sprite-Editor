/*
 * Main function
 *
 * 3/23/2026
 * Team
 */

#include "mainwindow.h"
#include "model.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    //QApplication a(argc, argv);
    //Model model;
   // MainWindow w(&model);
   // w.show();
    // ========================
    // TEST setting a pixels color and returning the JSON string format.
    // ========================
    Canvas testCanvas(2,2);

    testCanvas.setPixel(0,0,QColor(255, 0, 0, 127));
    testCanvas.toJson();

    return 0;// a.exec();
}
