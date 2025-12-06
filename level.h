#ifndef LEVEL_H
#define LEVEL_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include "Player.h"
#include "Enemy.h"
#include "Block.h"

class Level : public QGraphicsScene {
    Q_OBJECT

public:
    Level(int levelNumber);
    ~Level();

    void setupLevel1();
    void removeEnemy(Enemy* enemy);
    Player* getPlayer() { return player; }
    QList<Enemy*> getEnemies() { return enemies; }
    QList<Block*> getBlocks() { return blocks; }
    double groundY() const { return groundLevel; }
    int levelNumber() const { return levelNum; }

    void addBlock(BlockType type, double x, double y, Block::ItemType item = Block::Coin);
    void addGroundBlock(double x, double y, double width = 32, double height = 32);
    void addFlagpole(double x);

private:
    int levelNum;
    Player* player;
    QList<Enemy*> enemies;
    QList<Block*> blocks;
    double groundLevel;
    QGraphicsPixmapItem* flagpole;
};

#endif
