#ifndef PAUSE_H
#define PAUSE_H

#include <QWidget>
#include <QPushButton>
#include <QKeyEvent>
class Pause : public QWidget
{
    //Q_OBJECT
public:
    Pause(QWidget *parent = nullptr);
    bool getQuit();


signals:
    void resumeGameSignal();
private slots:
    void resumeClicked();
    void saveClicked();
    void optionsClicked();
    void quitToMenuClicked();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QPushButton *resumeButton;
    QPushButton *saveButton;
    QPushButton *optionsButton;
    QPushButton *quitToMenuButton;
    bool quit = true;
};

#endif // PAUSE_H

