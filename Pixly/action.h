#ifndef ACTION_H
#define ACTION_H
#include "canvas.h"
class action {
public:
    action(QImage newCanvas, QImage oldCanvas);
    QImage redoAction();
    QImage undoAction();
private:
    QImage oldPixels;
    QImage newPixels;
};

#endif // ACTION_H
