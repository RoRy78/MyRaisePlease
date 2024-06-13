#ifndef PAUSE_H
#define PAUSE_H

#include "include.h"

class Pause : public QWidget
{
    //Q_OBJECT
public:
    Pause(QWidget *parent = nullptr);


signals:
    void resumeGameSignal();
private slots:
    void resumeClicked();
    void optionsClicked();
    void quitToMenuClicked();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QPushButton *resumeButton;
    QPushButton *optionsButton;
    QPushButton *quitToMenuButton;
    bool quit = true;
};

#endif // PAUSE_H

