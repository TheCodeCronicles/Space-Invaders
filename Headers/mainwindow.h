#ifndef MainWindow_H
#define MainWindow_H

#include <QMainWindow>
#include <QLabel>
#include <QMouseEvent>
#include <QList>
#include <QTimer>
#include <QProgressBar>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

private:
    void mouseMoveEvent(QMouseEvent *);
    void mousePressEvent(QMouseEvent *);

    QLabel *spaceship;
    QList<QLabel*> bullets;
    QList<QProgressBar*> enemies;
    QTimer *timer;
    int movedir;
    int x = 5;

private slots:
    void timerTick();


};

#endif // MainWindow_H
