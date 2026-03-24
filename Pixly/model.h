/*
 * Model
 *
 * 3/23/2026
 * Team
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvasSnapshot.h"
#include <QObject>

class Model : public QObject
{
    Q_OBJECT

public:
    explicit Model(QObject* parent = nullptr);

private:
    canvasSnapshot canvas;
    int canvasScale;
};

#endif // MODEL_H
