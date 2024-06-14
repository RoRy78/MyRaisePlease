#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
class MusicManager
{
private:
    QMediaPlayer *musicPlayer;
    QAudioOutput* audioOutput;
    std::vector<QUrl> musicTitles;

public:
    MusicManager();
    void playBackgroundMusic(QUrl aTitle);
    void stopBackgroundMusic();
    void changeMusic(QUrl aTitle);
    void addMusicTitle(QUrl aTitle);

    std::vector<QUrl> getMusicTitles();



};

#endif // MUSICMANAGER_H
