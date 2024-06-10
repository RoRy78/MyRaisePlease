#include "gamemanager.h"
#include <QVBoxLayout>


GameManager::GameManager(QWidget *parent)
    : QWidget(parent), stackedWidget(new QStackedWidget(this)), menu(new Menu(this)), game(new Game(this))
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(stackedWidget);
    setLayout(layout);

    stackedWidget->addWidget(menu);
    stackedWidget->addWidget(game);

    connect(menu, &Menu::startGame, this, &GameManager::showGame);
    connect(game, &Game::backToMenu, this, &GameManager::showMenu);

    showMenu();
}

GAME* GameManager::getItsGame()
{
    return game;
}

void GameManager::showMenu()
{

}

void GameManager::showGame()
{

}
