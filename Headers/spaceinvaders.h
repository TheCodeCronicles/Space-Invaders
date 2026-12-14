#ifndef SPACEINVADERS_H
#define SPACEINVADERS_H

#include <QtGui/QMainWindow>
#include <QLabel>
#include <QMouseEvent>
#include <QList>
#include <QTimer>
#include <QProgressBar>

class SpaceInvaders : public QMainWindow
{
    Q_OBJECT

public:
    SpaceInvaders(QWidget *parent = 0);
    ~SpaceInvaders();

private:
    void mouseMoveEvent(QMouseEvent *);
    void mousePressEvent(QMouseEvent *);

    QLabel *spaceship;
    QList<QLabel*> bullets;
    QList<QProgressBar*> enemies;
    QTimer *timer;
    int movedir;

private slots:
    void timerTick();


};

#endif // SPACEINVADERS_H
