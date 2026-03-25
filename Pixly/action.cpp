#include "action.h"
#include "canvas.h"

QImage oldPixels;
QImage newPixels;

action::action(QImage newCanvas, QImage oldCanvas) {
   oldPixels = oldCanvas;
   newPixels = newCanvas;
}
QImage redoAction() {
    return newPixels;
}
QImage undoAction() {
    return oldPixels;
}
