#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>
#include "Character.h"

enum EnemyType {
    Goomba,
    Koopa
};

class Enemy : public QObject, public QGraphicsPixmapItem, public Character {
    Q_OBJECT
public:
    Enemy(EnemyType type = Goomba, int initialHealth = 1);
    void setPatrolArea(double leftX, double rightX);
    void updateAI();
    void setEnemyType(EnemyType type) { enemyType = type; }
    EnemyType getEnemyType() const { return enemyType; }
    
    bool canBeStomped() const { return enemyType == Goomba && !stomped; }
    void getStomped();
    bool isStomped() const { return stomped; }

private slots:
    void advanceWalkFrame();

private:
    EnemyType enemyType;
    double leftBound, rightBound;
    double speed;
    int direction;
    bool stomped;
    
    QVector<QPixmap> walkFrames;
    QTimer* walkAnimTimer;
    int currentWalkFrame;
    bool walking;
    
    void loadSprites();
};

#endif
