/*
 * 3/23/2026
 * Team
 */

#include "model.h"
#include <QColorDialog>

Model::Model(QObject* parent)
    : QObject{parent}
{

}

void Model::colorButtonHandle()
{
    QColor color = QColorDialog::getColor();
    emit colorSelectedSignal(color);

}
