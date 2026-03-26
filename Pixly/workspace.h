/*
 * Workspace
 *
 * 3/26/2026
 * Keaton Voordeckers and Jack Wakefield
 */

#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <QImage>
#include <QWidget>

class Workspace : public QWidget
{
    Q_OBJECT

signals:
    void canvasInput(QPoint point);

    void actionPerformed(QImage canvasData);

public slots:
    void updateDisplay(QImage canvas);

public:
    explicit Workspace(QWidget* parent = nullptr);

    void setPaintColor(const QColor &newColor); // TODO: remove

protected:
    void mousePressEvent(QMouseEvent* event) override;

    void mouseMoveEvent(QMouseEvent* event) override;

    void mouseReleaseEvent(QMouseEvent* event) override;

    void paintEvent(QPaintEvent* event) override;

    void resizeEvent(QResizeEvent* event) override;

private:
    QImage display;

    bool leftButtonActive;

    QColor paintColor; // TODO: mode to model

};

#endif // WORKSPACE_H
