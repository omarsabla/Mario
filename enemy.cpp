#include "enemy.h"
#include <QPixmap>

Enemy::Enemy(EnemyType type, int initialHealth)
    : QGraphicsPixmapItem(), Character(initialHealth), enemyType(type),
      leftBound(0), rightBound(0), speed(1.5), direction(1), 
      stomped(false), currentWalkFrame(0), walking(false)
{
    loadSprites();
    
    walkAnimTimer = new QTimer(this);
    walkAnimTimer->setInterval(200);
    connect(walkAnimTimer, &QTimer::timeout, this, &Enemy::advanceWalkFrame);
    walkAnimTimer->start();
    
    if (!walkFrames.isEmpty()) {
        setPixmap(walkFrames[0].scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void Enemy::loadSprites() {
    if (enemyType == Goomba) {
        walkFrames.append(QPixmap(":/images/goomba_walk1.png"));
        walkFrames.append(QPixmap(":/images/goomba_walk2.png"));
        speed = 1.5;
    } else if (enemyType == Koopa) {
        walkFrames.append(QPixmap(":/images/koopa_walk1.png"));
        walkFrames.append(QPixmap(":/images/koopa_walk2.png"));
        speed = 1.2;
    }
}

void Enemy::setPatrolArea(double leftX, double rightX) {
    leftBound = leftX;
    rightBound = rightX;
}

void Enemy::updateAI() {
    if (stomped) return;
    
    double newX = x() + direction * speed;
    if (newX < leftBound) {
        newX = leftBound;
        direction = 1;
    }
    if (newX > rightBound) {
        newX = rightBound;
        direction = -1;
    }
    setX(newX);
}

void Enemy::getStomped() {
    if (stomped) return;
    
    stomped = true;
    walkAnimTimer->stop();
    
    if (enemyType == Goomba) {
        QPixmap flatSprite(":/images/goomba_flat.png");
        setPixmap(flatSprite.scaled(32, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        setZValue(-1);
    }
}

void Enemy::advanceWalkFrame() {
    if (stomped || walkFrames.isEmpty()) return;
    
    currentWalkFrame = (currentWalkFrame + 1) % walkFrames.size();
    QPixmap frame = walkFrames[currentWalkFrame];
    
    if (direction < 0) {
        frame = frame.transformed(QTransform().scale(-1, 1));
    }
    
    setPixmap(frame.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
