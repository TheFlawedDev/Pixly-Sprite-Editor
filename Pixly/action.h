#ifndef ACTION_H
#define ACTION_H
#include "canvasSnapshot.h"
class action {
public:
    action(canvasSnapshot newCanvas, canvasSnapshot oldCanvas);
    canvasSnapshot redoAction();
    canvasSnapshot undoAction();
private:
    canvasSnapshot oldPixels;
    canvasSnapshot newPixels;
};

#endif // ACTION_H
