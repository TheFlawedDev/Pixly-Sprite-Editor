#include "action.h"
#include "Canvas.h"

Canvas oldPixels;
Canvas newPixels;

action::action(Canvas newCanvas, Canvas oldCanvas) {
    oldPixels = oldCanvas;
    newPixels = newCanvas;
}
Canvas redoAction() {
    return newPixels;
}
Canvas undoAction() {
    return oldPixels;
}
