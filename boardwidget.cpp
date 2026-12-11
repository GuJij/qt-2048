#include "boardwidget.h"

#include<QColor>
#include<QFont>
#include<QPainter>
#include<QPaintEvent>
#include<QRectF>
#include<QDebug>
#include<QKeyEvent>
#include<QMouseEvent>
#include<QMessageBox>

BoardWidget::BoardWidget(QWidget *parent)
    : QWidget{parent}
{
    setMinimumSize(400,400);
    setFocusPolicy(Qt::StrongFocus);
}

QColor colorFor(int value)
{
    switch(value){
    case 0:
        return QColor(0xcd,0xc1,0xb4);
    case 2:
        return QColor(0xee,0xe4,0xda);
    case 4:
        return QColor(0xed,0xe0,0xc8);
    case 8:
        return QColor(0xf2,0xb1,0x79);
    case 16:
        return QColor(0xf5,0x95,0x63);
    case 32:
        return QColor(0xf6, 0x7c, 0x5f);
    case 64:
        return QColor(0xf6, 0x5e, 0x3b);
    case 128:
        return QColor(0xed, 0xcf, 0x72);
    case 256:
        return QColor(0xed, 0xcc, 0x61);
    case 512:
        return QColor(0xed, 0xc8, 0x50);
    case 1024:
        return QColor(0xed, 0xc5, 0x3f);
    case 2048:
        return QColor(0xed, 0xc2, 0x2e);
    default:
        return QColor(0x3c, 0x3a, 0x32);
    }
}

void BoardWidget::paintEvent(QPaintEvent*event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing,true);

    painter.fillRect(rect(),QColor(0xfa,0xf8,0xef));

    const qreal side=qMin(width(),height());
    const qreal left=(width()-side)/2.0;
    const qreal top =(height()-side)/2.0;
    const qreal margin=side*0.03;
    const qreal gap=side*0.02;
    const qreal cellSize=(side-2*margin-3*gap)/4.0;

    QFont font=painter.font();
    font.setPixelSize(int(cellSize*0.4));
    font.setBold(true);
    painter.setFont(font);

    for(int r=0;r<4;++r){
        for(int c=0;c<4;++c)
        {
            const qreal x=left+margin+c*(cellSize+gap);
            const qreal y=top+margin+r*(cellSize+gap);
            const QRectF cellRect(x,y,cellSize,cellSize);

            const int value=m_board.at(r,c);

            painter.setPen(Qt::NoPen);
            painter.setBrush(colorFor(value));
            painter.drawRoundedRect(cellRect,cellSize*0.08,cellSize*0.08);

            if(value!=0)
            {
                painter.setPen(value<=4?QColor(0x77,0x6e,0x65):Qt::white);
                painter.drawText(cellRect,Qt::AlignCenter,QString::number(value));
            }

        }
    }
}

void BoardWidget::handleMove(Direction dir)
{
    const bool moved=m_board.move(dir);

    if(moved)
    {
        m_board.spawnTile();
        update();
    }

    if(QWidget *w=window())
        w->setWindowTitle(QString("2048 分数：%1").arg(m_board.score()));
    if (m_board.hasWon() && !m_winShown)
    {
        m_winShown = true;
        QMessageBox::information(this, "胜利", "你拼出了 2048！可以继续挑战。");
    }
    if(!m_board.canMove())
    {
        QMessageBox::information(this, "游戏结束", QString("没有可移动的格子了，得分：%1") .arg(m_board.score()));
        m_board.reset();
        m_winShown = false;
        update();

        if (QWidget *w = window())
            w->setWindowTitle(QString("2048 分数：%1").arg(m_board.score()));
    }
}

void BoardWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        handleMove(Direction::Left);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        handleMove(Direction::Right);
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        handleMove(Direction::Up);
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        handleMove(Direction::Down);
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void BoardWidget::mousePressEvent(QMouseEvent *event)
{
    m_pressPos=event->position().toPoint();
}

void BoardWidget::mouseReleaseEvent(QMouseEvent *event)
{
    const QPoint delta = event->position().toPoint() - m_pressPos;

    if (qAbs(delta.x()) < 30 && qAbs(delta.y()) < 30)
        return;

    if (qAbs(delta.x()) > qAbs(delta.y()))
        qDebug() << (delta.x() > 0 ? "Right" : "Left");
    else
        qDebug() << (delta.y() > 0 ? "Down" : "Up");
}