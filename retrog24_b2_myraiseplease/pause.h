#ifndef PAUSE_H
#define PAUSE_H

#include <QWidget>
#include <QPushButton>
class Pause : public QWidget
{
    //Q_OBJECT
public:
    Pause(QWidget *parent = nullptr);


signals:
    void resumeGameSignal();
private slots:
    void resumeClicked();
    void saveClicked();
    void optionsClicked();
    void quitToMenuClicked();

private:
    QPushButton *resumeButton;
    QPushButton *saveButton;
    QPushButton *optionsButton;
    QPushButton *quitToMenuButton;
};

#endif // PAUSE_H

