#ifndef GUIMANAGER_H
#define GUIMANAGER_H

#include <QGraphicsView>
#include <QTimer>
#include <QPushButton>
#include <QGraphicsProxyWidget>
#include "Game.h"
#include "Player.h"
#include "Enemy.h"
#include "Level.h"

class GUIManager : public QGraphicsView {
    Q_OBJECT

public:
    GUIManager(Game* gamePtr);
    void loadLevelScene(Level* level);
    void loadInitialScreen();
    void loadSettingsMenu();
    void showPauseMenu();
    void hidePauseMenu();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    Game* game;
    Player* player;
    Level* currentLevel;
    QGraphicsTextItem* livesText;
    QGraphicsTextItem* scoreText;
    QGraphicsTextItem* levelText;
    QGraphicsProxyWidget* startButtonProxy;
    QPushButton* startButton;
    QGraphicsProxyWidget* settingsButtonProxy;
    QPushButton* settingsButton;
    QGraphicsTextItem* startText;
    QGraphicsTextItem* settingsTitle;
    QGraphicsProxyWidget* adwButtonProxy;
    QPushButton* adwButton;
    QGraphicsProxyWidget* arrowButtonProxy;
    QPushButton* arrowButton;
    QGraphicsProxyWidget* backButtonProxy;
    QPushButton* backButton;
    QGraphicsProxyWidget* exitButtonProxy;
    QPushButton* exitButton;
    QGraphicsProxyWidget* restartButtonProxy;
    QPushButton* restartButton;
    QGraphicsProxyWidget* pauseMenuProxy;
    QGraphicsProxyWidget* resumeButtonProxy;
    QPushButton* resumeButton;
    QGraphicsProxyWidget* pauseSettingsButtonProxy;
    QPushButton* pauseSettingsButton;
    QGraphicsProxyWidget* quitButtonProxy;
    QPushButton* quitButton;
    QGraphicsTextItem* pauseTitle;
    QGraphicsRectItem* pauseOverlay;
    QGraphicsTextItem* coinText;
    QGraphicsPixmapItem* coinIcon;
    
    QTimer* timer;
    bool gameStarted;
    bool gamePaused;
    bool leftPressed;
    bool rightPressed;
    bool startingGame;
    int nextLevelToLoad = 1;

private slots:
    void updateGame();
    void startGame();
    void openSettings();
    void selectADWControls();
    void selectArrowControls();
    void backToMenu();
    void backToPauseMenu();
    void exitGame();
    void restartGame();
    void pauseGame();
    void resumeGame();
    void quitToMenu();
};

#endif
