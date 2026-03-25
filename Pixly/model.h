/*
 * Model
 *
 * 3/23/2026
 * Team
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvas.h"
#include <QObject>
#include <QColor>

class Model : public QObject
{
    Q_OBJECT

public:
    explicit Model(QObject* parent = nullptr);

private:
    canvas canvas;
    int canvasScale;

public slots:
    void colorButtonHandle();

signals:
    void colorSelectedSignal(const QColor& color);

};

#endif // MODEL_H
