#ifndef BLOCK_H
#define BLOCK_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>

enum BlockType {
    QuestionBlock,
    BrickBlock,
    UsedBlock,
    GroundBlock,
    HardBlock
};

class Block : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    Block(BlockType type, double x, double y);
    void hitFromBelow();
    bool isHit() const { return hit; }
    BlockType getType() const { return blockType; }
    bool isAnimating() const { return animating; }
    
    enum ItemType { Coin, Mushroom, FireFlower, Star, OneUp };
    void setItem(ItemType item) { itemType = item; }
    ItemType getItem() const { return itemType; }

private slots:
    void updateAnimation();

private:
    BlockType blockType;
    ItemType itemType;
    bool hit;
    bool animating;
    QPixmap hitPixmap;
    double originalY;
    double bounceOffset;
    QTimer* animationTimer;
    int animationFrame;
    void loadSprites();
    void startBounceAnimation();
};

#endif
