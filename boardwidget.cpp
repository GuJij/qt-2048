#include "boardwidget.h"

#include<QColor>
#include<QFont>
#include<QPainter>
#include<QPaintEvent>
#include<QRectF>

BoardWidget::BoardWidget(QWidget *parent)
    : QWidget{parent}
{
    setMinimumSize(400,400);
}

QColor colorFor(int value)
{
    switch(value){
    case 2:
        return QColor(0xee,0xe4,0xda);
    case 4:
        return QColor(0xed,0xe0,0xc8);
    case 8:
        return QColor(0xf2,0xb1,0x79);
    case 16:
        return QColor(0xf5,0x95,0x63);
    default:
        return QColor(Qt::white);
    }
}

void BoardWidget::paintEvent(QPaintEvent*event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing,true);

    painter.fillRect(rect(),QColor(0xfa,0xf8,0xef));
    int board[4][4]={
        {2,0,0,0},
        {0,4,0,0},
        {0,0,8,0},
        {0,0,0,16}
    };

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

            painter.setPen(Qt::NoPen);
            painter.setBrush(colorFor(board[r][c]));
            painter.drawRoundedRect(cellRect,cellSize*0.08,cellSize*0.08);

            if(board[r][c]!=0)
            {
                painter.setPen(board[r][c]<=4?QColor(0x77,0x6e,0x65):Qt::white);
                painter.drawText(cellRect,Qt::AlignCenter,QString::number(board[r][c]));
            }

            painter.setBrush(QColor(0xcd,0xc1,0xb4));

        }
    }
}