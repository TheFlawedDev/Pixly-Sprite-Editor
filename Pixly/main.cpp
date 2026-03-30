/**
 * Main function
 *
 * @date 3/23/2026
 * @authors Team
 * Reviewed by: Jorge Velazquez 3/30/26
 */

#include "mainwindow.h"
#include "model.h"

#include <QApplication>

int main(int argc, char* argv[])
{
   QApplication a(argc, argv);
   Model model;
   MainWindow w(&model);
   w.show();
   return a.exec();
}
