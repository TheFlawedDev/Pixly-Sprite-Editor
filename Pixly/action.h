#ifndef ACTION_H
#define ACTION_H
#include "canvas.h"
class action {
public:
    action(Canvas newCanvas, Canvas oldCanvas);
    Canvas redoAction();
    Canvas undoAction();
private:
    Canvas oldPixels;
    Canvas newPixels;
};

#endif // ACTION_H
