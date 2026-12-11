#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>
#include<QPoint>
#include"board.h"

class QKeyEvent;
class QMouseEvent;

class BoardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BoardWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void handleMove(Direction event);

    Board m_board;
    QPoint m_pressPos;

    bool m_winShown = false;
};


#endif // BOARDWIDGET_H
