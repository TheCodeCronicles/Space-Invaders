#include "spaceinvaders.h"

SpaceInvaders::SpaceInvaders(QWidget *parent)
    : QMainWindow(parent)
{
    movedir = 1;

    setFixedSize(1024, 768);

    spaceship = new QLabel(this);
    spaceship->setText("---oo0oo---");
    spaceship->setFixedWidth(70);
    spaceship->show();

    for (int x = 0; x < 7; ++x)
        for (int y = 0; y < 6; ++y)
        {
            QProgressBar *e = new QProgressBar(this);
            e->setMinimum(0);
            e->setMaximum(100);
            e->setValue(100);
            e->move(x*e->width(), y*e->height());
            e->show();
            enemies.append(e);
        }

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerTick()));
    timer->setInterval(20);
    timer->start();

    //grabMouse();
    setMouseTracking(true);
}

SpaceInvaders::~SpaceInvaders()
{

}

void SpaceInvaders::mouseMoveEvent(QMouseEvent *e)
{
    spaceship->move(e->x()-spaceship->width()/2, height()-spaceship->height());
}

void SpaceInvaders::mousePressEvent(QMouseEvent *)
{
    QLabel *b = new QLabel(this);
    b->setText("^");
    b->setFixedWidth(9);
    b->move(spaceship->x()+spaceship->width()/2-b->width()/2, spaceship->y());
    b->show();
    bullets.append(b);
}

void SpaceInvaders::timerTick()
{
    int toggle = 1;
    QListIterator<QProgressBar*> ei(enemies);
    {
        while (ei.hasNext())
        {
            QProgressBar *e = ei.next();
            e->move(e->x()+3*movedir, e->y());
            // get rid of this if if you can :)
            if ((e->x() <= 0) || (e->x()+e->width() >= width()))
                toggle = -1;
        }
    }
    movedir *= toggle;

    // lose this if too if you can :)
    if (toggle == -1) // everyone must drop down
    ei.toFront();
    while (ei.hasNext())
    {
        QProgressBar *e = ei.next();
        e->move(e->x(), e->y()+e->height());
        // check lose condition here if enemies go down too far
        // handle lose condition
    }

    QListIterator<QLabel*> bi(bullets);
    while (bi.hasNext())
    {
        QLabel *b = bi.next();
        b->move(b->x(), b->y()-5);

        // Check to see if it hits an enemy;
        ei.toFront();
        while (ei.hasNext())
        {
            QProgressBar *e = ei.next();
            if (!((b->x() > e->x()+e->width()) ||
               (b->x()+b->width() < e->x()) ||
               (b->y() > e->y()+e->height()) ||
               (b->y()+b->height() < e->y())))
            {
                e->setValue(e->value()-25);
                if (e->value() == 0)
                {
                    e->deleteLater();
                    enemies.removeOne(e);
                }

                // handle the bullet too, so that it does not fireball

                if (enemies.length() == 0)
                {
                    timer->stop();
                    // you win: handle it
                }
            }
        }
    }
}
