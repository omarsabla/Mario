#include "Level.h"
#include "GameState.h"
#include <QGraphicsPixmapItem>
#include <QBrush>
#include "Block.h"

Level::Level(int levelNumber)
    : QGraphicsScene(), levelNum(1), groundLevel(0), flagpole(nullptr)
{
    setSceneRect(0, 0, 1600, 400);
    
    QPixmap bgPixmap(":/images/background.png");
    if (!bgPixmap.isNull()) {
        bgPixmap = bgPixmap.scaled(1600, 400, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        
        setBackgroundBrush(QBrush(bgPixmap));
        
        QGraphicsPixmapItem* background = new QGraphicsPixmapItem(bgPixmap);
        background->setPos(0, 0);
        background->setZValue(-1);
        addItem(background);
    }

    setupLevel1();
}

Level::~Level() {
	delete player;
}

void Level::setupLevel1() {
	groundLevel = 350;
	clear();
	blocks.clear();
	enemies.clear();
	
	player = new Player(1);
	player->setPos(50, groundLevel - player->boundingRect().height());
	player->setCoins(GameState::coins);
	player->setState(GameState::marioState);
	player->setLives(GameState::lives);
	addItem(player);

	for (int i = 0; i < 50; i++) {
		addGroundBlock(i * 32, groundLevel, 32, 32);
	}

	addBlock(QuestionBlock, 200, 250, Block::Coin);
	addBlock(QuestionBlock, 250, 250, Block::Coin);
	addBlock(QuestionBlock, 300, 200, Block::Mushroom);

	addBlock(BrickBlock, 400, 250);
	addBlock(BrickBlock, 432, 250);
	addBlock(BrickBlock, 464, 250);

	Enemy* goomba1 = new Enemy(Goomba, 1);
	goomba1->setPos(500, groundLevel - goomba1->boundingRect().height());
	goomba1->setPatrolArea(500, 700);
	addItem(goomba1);
	enemies.append(goomba1);

	Enemy* goomba2 = new Enemy(Goomba, 1);
	goomba2->setPos(800, groundLevel - goomba2->boundingRect().height());
	goomba2->setPatrolArea(750, 950);
	addItem(goomba2);
	enemies.append(goomba2);

	addGroundBlock(600, 250, 96, 32);
	addBlock(QuestionBlock, 650, 200, Block::Coin);

	addFlagpole(1500);
}

void Level::addBlock(BlockType type, double x, double y, Block::ItemType item) {
	Block* block = new Block(type, x, y);
	block->setItem(item);
	addItem(block);
	blocks.append(block);
}

void Level::addGroundBlock(double x, double y, double width, double height) {
	QPixmap groundPixmap(":/images/ground_block.png");
	QPixmap scaledGround = groundPixmap.scaled(width, height, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	
	QGraphicsPixmapItem* groundPlatform = new QGraphicsPixmapItem(scaledGround);
	groundPlatform->setPos(x, y);
	groundPlatform->setZValue(1);
	addItem(groundPlatform);
}

void Level::addFlagpole(double x) {
	flagpole = new QGraphicsPixmapItem(QPixmap(":/images/flagpole.png").scaled(32, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
	flagpole->setPos(x, groundLevel - 200);
	flagpole->setZValue(2);
	addItem(flagpole);
	
	QGraphicsPixmapItem* flag = new QGraphicsPixmapItem(QPixmap(":/images/flag.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
	flag->setPos(x + 32, groundLevel - 200);
	flag->setZValue(3);
	addItem(flag);
}

void Level::removeEnemy(Enemy* enemy) {
    if (enemy && enemies.contains(enemy)) {
        removeItem(enemy);
        enemies.removeOne(enemy);
        delete enemy;
    }
}
