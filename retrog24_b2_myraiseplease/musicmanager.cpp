#include "musicmanager.h"

MusicManager::MusicManager() {

    musicPlayer = new QMediaPlayer;
    audioOutput = new QAudioOutput;

}

void MusicManager::playBackgroundMusic(QUrl aTitle)
{
    musicPlayer->setAudioOutput(audioOutput);
    musicPlayer->setSource(aTitle);
    audioOutput->setVolume(20);
    musicPlayer->setLoops(QMediaPlayer::Infinite);
    musicPlayer->play();


}

void MusicManager::stopBackgroundMusic()
{
    musicPlayer->stop();
}

void MusicManager::changeMusic(QUrl aTitle)
{
    musicPlayer->stop();
    musicPlayer->setSource(aTitle);
    musicPlayer->setLoops(QMediaPlayer::Infinite);

    musicPlayer->play();
}


void MusicManager::addMusicTitle(QUrl aTitle)
{
    musicTitles.push_back(aTitle);
}

std::vector<QUrl> MusicManager::getMusicTitles()
{
    return musicTitles;
}


