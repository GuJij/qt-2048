#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>

class BoardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BoardWidget(QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event);

signals:
};

#endif // BOARDWIDGET_H
