#include "Block.h"
#include <QPixmap>

Block::Block(BlockType type, double x, double y)
    : blockType(type), hit(false), itemType(Coin), animating(false),
      originalY(y), bounceOffset(0), animationFrame(0)
{
    loadSprites();
    setPos(x, y);
    setZValue(1);
    
    animationTimer = new QTimer(this);
    animationTimer->setInterval(16);
    connect(animationTimer, &QTimer::timeout, this, &Block::updateAnimation);
}

void Block::loadSprites() {
    switch (blockType) {
        case QuestionBlock:
            setPixmap(QPixmap(":/images/mystery_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            hitPixmap = QPixmap(":/images/empty_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            break;
        case BrickBlock:
            setPixmap(QPixmap(":/images/brick_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            break;
        case UsedBlock:
            setPixmap(QPixmap(":/images/empty_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            break;
        case GroundBlock:
            setPixmap(QPixmap(":/images/ground_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            break;
        case HardBlock:
            setPixmap(QPixmap(":/images/hard_block.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            break;
    }
}

void Block::hitFromBelow() {
    if (hit || animating) return;
    
    if (blockType == QuestionBlock) {
        hit = true;
        blockType = UsedBlock;
        startBounceAnimation();
    } else if (blockType == BrickBlock) {
        hit = true;
        startBounceAnimation();
    }
}

void Block::startBounceAnimation() {
    if (animating) return;
    
    animating = true;
    animationFrame = 0;
    originalY = y();
    bounceOffset = 0;
    animationTimer->start();
}

void Block::updateAnimation() {
    animationFrame++;
    
    if (animationFrame <= 5) {
        bounceOffset = animationFrame * 3.0;
    } else if (animationFrame <= 10) {
        bounceOffset = (10 - animationFrame) * 3.0;
    } else {
        animationTimer->stop();
        animating = false;
        bounceOffset = 0;
        
        if (blockType == UsedBlock) {
            setPixmap(hitPixmap);
        }
    }
    
    setY(originalY - bounceOffset);
}
