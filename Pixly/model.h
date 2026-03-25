/*
 * Model
 *
 * 3/23/2026
 * Team
 */

#ifndef MODEL_H
#define MODEL_H

#include "Canvas.h"
#include <string>
#include <QObject>

class Model : public QObject
{
    Q_OBJECT

public:
    explicit Model(QObject* parent = nullptr);

    bool saveSspFile(std::string fileName) const;

    bool loadSspFile(std::string fileName);

private:
    int canvasWidth;
    int canvasHeight;
    int canvasScale;
    Canvas canvas;
};

#endif // MODEL_H
