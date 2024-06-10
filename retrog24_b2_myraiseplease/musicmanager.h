#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QMediaPlayer>
#include <QMediaPlaylist>

class MusicManager
{
public:
    MusicManager();
    void playBackgroundMusic();
    void pauseMusic();
    void stopMusic();
    void setVolume(int volume);

private:
    QMediaPlayer *musicPlayer;
    QMediaPlaylist *playlist;
};

#endif // MUSICMANAGER_H
