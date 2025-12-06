#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsPixmapItem>
#include "Character.h"
#include <QObject> 

class Player :public QObject,  public QGraphicsPixmapItem, public Character {
    Q_OBJECT
public:
    enum MarioState {
        Small,
        Big
    };

    Player(int initialHealth = 1);
    Player(const Player& other);
    void moveLeft(double step = 6.0);
    void moveRight(double step = 6.0);
    void jumpUp(double velocity = 18.0);
    void updatePhysics(double gravity = 0.8, double groundY = 0.0);
    bool isJumping() const { return jumping; }

    void setHealth(int health);
    
    void setState(MarioState state);
    MarioState getState() const { return marioState; }
    
    int getLives() const { return lives; }
    void setLives(int l) { lives = l; }
    void loseLife();
    void gainLife();

    bool isInvincible() const { return invincible; }
    void setInvincible(bool value) { invincible = value; }
    void setInvincibilityTimer(int durationMs);

    void applyPixmap(const QPixmap& pix);
    void startWalking();
    void advanceWalkFrame();
    void setIdle();

    void forceFall();

    double velY;

    bool hasLastPlatform = false;
    double lastPlatformLeft = 0;
    double lastPlatformRight = 0;
    double lastPlatformY = 0;

    bool onGround = true;
    void setOnGround(bool val) { onGround = val; }
    bool isOnGround() const { return onGround; }

    int getCoins() const { return coins; }
    void setCoins(int c) { coins = c; }
    void addCoins(int amount) { coins += amount; }

    bool isFacingRight() const { return facingRight; }

private:
    double normalHeight;
    MarioState marioState;
    int lives;
    
    QPixmap smallIdlePixmap;
    QVector<QPixmap> smallRunFrames;
    QPixmap smallJumpPixmap;
    QPixmap smallSlidePixmap;
    
    QPixmap bigIdlePixmap;
    QVector<QPixmap> bigRunFrames;
    QPixmap bigJumpPixmap;
    QPixmap bigSlidePixmap;
    
    QPixmap* currentIdlePixmap;
    QVector<QPixmap>* currentRunFrames;
    QPixmap* currentJumpPixmap;
    QPixmap* currentSlidePixmap;

    QTimer* walkAnimTimer;
    int currentWalkFrame;
    bool walking;
    bool facingRight;
    bool jumping;

    bool invincible;
    QTimer* invincibilityTimer;
    QTimer* blinkTimer;
    bool visibleState;

    int coins = 0;
    
    void updateSpriteReferences();

public slots:
    void toggleBlinkOpacity();
    void endInvincibility();
};

#endif
