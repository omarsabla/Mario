#include "GUIManager.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QFont>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QPushButton>
#include <QGraphicsProxyWidget>
#include "GameState.h"
#include "Block.h"

GUIManager::GUIManager(Game* gamePtr) : QGraphicsView()
{
	game = gamePtr;
	player = nullptr;
	currentLevel = nullptr;
	livesText = nullptr;
	scoreText = nullptr;
	levelText = nullptr;
	startButtonProxy = nullptr;
	startButton = nullptr;
	settingsButtonProxy = nullptr;
	settingsButton = nullptr;
	settingsTitle = nullptr;
	adwButtonProxy = nullptr;
	adwButton = nullptr;
	arrowButtonProxy = nullptr;
	arrowButton = nullptr;
	backButtonProxy = nullptr;
	backButton = nullptr;
	exitButtonProxy = nullptr;
	exitButton = nullptr;
	restartButtonProxy = nullptr;
	restartButton = nullptr;
	pauseMenuProxy = nullptr;
	resumeButtonProxy = nullptr;
	resumeButton = nullptr;
	pauseSettingsButtonProxy = nullptr;
	pauseSettingsButton = nullptr;
	quitButtonProxy = nullptr;
	quitButton = nullptr;
	pauseTitle = nullptr;
	pauseOverlay = nullptr;
	startText = nullptr;
	coinText = nullptr;
	coinIcon = nullptr;
	timer = new QTimer(this);
	gameStarted = false;
	gamePaused = false;
	leftPressed = false;
	rightPressed = false;
	startingGame = false;

	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setFixedSize(800, 400);
	connect(timer, &QTimer::timeout, this, &GUIManager::updateGame);
}

void GUIManager::loadInitialScreen() {
	QGraphicsScene* introScene = new QGraphicsScene();
	introScene->setSceneRect(0, 0, 1600, 400);

	QPixmap backgroundPixmap(":/images/background.png");
	QGraphicsPixmapItem* bg = new QGraphicsPixmapItem(backgroundPixmap.scaled(1600, 400));
	bg->setZValue(-1);
	introScene->addItem(bg);

	startButton = new QPushButton("Start Game");
	startButton->setFont(QFont("Arial", 18, QFont::Bold));
	startButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 2px solid #45a049; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #45a049; } QPushButton:pressed { background-color: #3d8b40; }");
	startButton->setFixedSize(200, 50);
	
	connect(startButton, &QPushButton::clicked, this, &GUIManager::startGame);
	
	startButtonProxy = introScene->addWidget(startButton);
	startButtonProxy->setZValue(10);
	startButtonProxy->setPos(
		width() / 2 - startButton->width() / 2,
		height() / 2 - startButton->height() / 2
	);

	setScene(introScene);
}

void GUIManager::loadLevelScene(Level* level) {
	leftPressed = false;
	rightPressed = false;

	currentLevel = level;
	player = level->getPlayer();
	setScene(currentLevel);

	if (player->scene()) {
		player->scene()->removeItem(player);
	}
	currentLevel->addItem(player);

	QFont font("Arial", 16, QFont::Bold);

	livesText = currentLevel->addText(QString("Lives: %1").arg(player->getLives()));
	livesText->setDefaultTextColor(Qt::white);
	livesText->setFont(font);
	livesText->setZValue(10);

	scoreText = currentLevel->addText(QString("Score: %1").arg(GameState::score));
	scoreText->setDefaultTextColor(Qt::white);
	scoreText->setFont(font);
	scoreText->setZValue(10);

	levelText = currentLevel->addText("Level");
	levelText->setDefaultTextColor(Qt::white);
	levelText->setFont(font);
	levelText->setZValue(10);

	coinIcon = new QGraphicsPixmapItem(QPixmap(":/images/coin.png").scaled(25, 25));
	coinIcon->setZValue(10);
	currentLevel->addItem(coinIcon);

	coinText = currentLevel->addText(QString("%1").arg(player->getCoins()));
	coinText->setDefaultTextColor(Qt::yellow);
	coinText->setFont(QFont("Arial", 16, QFont::Bold));
	coinText->setZValue(10);
}

void GUIManager::keyPressEvent(QKeyEvent* event) {
	if (!gameStarted)
		return;

	int key = event->key();

	if (key == Qt::Key_Escape) {
		if (gamePaused) {
			resumeGame();
		} else {
			pauseGame();
		}
		return;
	}

	if (gamePaused) {
		QGraphicsView::keyPressEvent(event);
		return;
	}

	if (GameState::controlScheme == ADW_Controls) {
		if (key == Qt::Key_A) {
			leftPressed = true;
		}
		else if (key == Qt::Key_D) {
			rightPressed = true;
		}
		else if (key == Qt::Key_Space || key == Qt::Key_W) {
			if (player != nullptr) {
				player->jumpUp();
			}
		}
		else {
			QGraphicsView::keyPressEvent(event);
		}
	}
	else {
	if (key == Qt::Key_Left) {
		leftPressed = true;
	}
	else if (key == Qt::Key_Right) {
		rightPressed = true;
	}
	else if (key == Qt::Key_Up) {
		if (player != nullptr) {
			player->jumpUp();
		}
			}
			else {
			QGraphicsView::keyPressEvent(event);
		}
	}
}

void GUIManager::keyReleaseEvent(QKeyEvent* event) {
	if (!gameStarted) return;

	if (GameState::controlScheme == ADW_Controls) {
		switch (event->key()) {
		case Qt::Key_A:
			leftPressed = false;
			break;
		case Qt::Key_D:
			rightPressed = false;
			break;
		default:
			QGraphicsView::keyReleaseEvent(event);
		}
	}
	else {
	switch (event->key()) {
	case Qt::Key_Left:
		leftPressed = false;
		break;
	case Qt::Key_Right:
		rightPressed = false;
		break;
	default:
		QGraphicsView::keyReleaseEvent(event);
		}
	}
}

void GUIManager::mousePressEvent(QMouseEvent* event) {
	if (resumeButtonProxy || pauseSettingsButtonProxy || quitButtonProxy) {
		QGraphicsView::mousePressEvent(event);
		return;
	}
	
	if (backButtonProxy || adwButtonProxy || arrowButtonProxy) {
		QGraphicsView::mousePressEvent(event);
		return;
	}
	
	if (!gameStarted) {
		if (startButtonProxy || settingsButtonProxy || exitButtonProxy || restartButtonProxy) {
			QGraphicsView::mousePressEvent(event);
			return;
		}
	}
	QGraphicsView::mousePressEvent(event);
}

void GUIManager::startGame() {
	if (gameStarted || startingGame) {
			return;
		}

	startingGame = true;
	
	nextLevelToLoad = 1;
	
	if (startButton) {
		disconnect(startButton, nullptr, this, nullptr);
	}
	
	startButton = nullptr;
	startButtonProxy = nullptr;

	Level* newLevel = nullptr;

	if (!currentLevel) {
		newLevel = game->startLevel(1);
	}
		else {
			newLevel = game->restartLevel();
		}

		loadLevelScene(newLevel);
		gameStarted = true;
	startingGame = false;
		timer->start(30);
	}

void GUIManager::updateGame() {
	if (gamePaused) {
		return;
	}

	QRectF visibleRect = mapToScene(viewport()->rect()).boundingRect();
	if (levelText) {
		levelText->setPos(visibleRect.center().x() - levelText->boundingRect().width() / 2,
			visibleRect.top() + 10);
	}

	if (leftPressed) player->moveLeft();
	if (rightPressed) player->moveRight();

	if ((leftPressed || rightPressed) && !player->isJumping()) {
		player->startWalking();
	}
	else if (!player->isJumping()) {
		player->setIdle();
	}

	double platformGround = currentLevel->groundY();
	bool platformFound = false;
	bool stillSupported = false;
	bool hitHead = false;

	QRectF playerRect = player->boundingRect();
	QPointF playerPos = player->scenePos();
	double playerFeet = playerPos.y() + playerRect.height();
	double playerTop = playerPos.y();
	double playerLeft = playerPos.x();
	double playerRight = playerLeft + playerRect.width();
	double playerCenterX = playerPos.x() + playerRect.width() / 2;

	QList<Block*> blocks = currentLevel->getBlocks();
	for (Block* block : blocks) {
		if (!block) continue;
		
		QRectF blockRect = block->boundingRect();
		QPointF blockPos = block->scenePos();
		double blockTop = blockPos.y();
		double blockBottom = blockPos.y() + blockRect.height();
		double blockLeft = blockPos.x();
		double blockRight = blockLeft + blockRect.width();

		if (playerRight > blockLeft && playerLeft < blockRight &&
			playerFeet > blockTop && playerTop < blockBottom) {
			
			if (player->velY < 0 && playerTop < blockBottom && playerTop > blockTop - 10) {
				if (block->getType() == QuestionBlock && !block->isHit() && !block->isAnimating()) {
					block->hitFromBelow();
					
					hitHead = true;
					player->velY = 0;
					player->setY(blockBottom);
					
					GameState::score += 100;
					
					if (block->getItem() == Block::Coin) {
						player->addCoins(1);
						GameState::score += 200;
					}
					continue;
				} else {
					hitHead = true;
					player->velY = 0;
					player->setY(blockBottom);
					continue;
				}
			}

			if (player->velY >= 0 && playerFeet <= blockTop + 10 &&
				playerCenterX >= blockLeft && playerCenterX <= blockRight) {
				platformGround = blockTop;
				platformFound = true;
				stillSupported = true;
				
				player->lastPlatformY = blockTop;
				player->lastPlatformLeft = blockLeft;
				player->lastPlatformRight = blockRight;
				player->hasLastPlatform = true;
			}
		}
	}

	QList<QGraphicsItem*> collidingItems = player->collidingItems();
	for (QGraphicsItem* item : collidingItems) {
		if (item && item != player) {
			if (item->zValue() < 0) continue;
			
			Block* block = dynamic_cast<Block*>(item);
			if (block) continue;

			QRectF itemRect = item->boundingRect();
			QPointF itemPos = item->scenePos();
			double itemTop = itemPos.y();
			double itemBottom = itemPos.y() + itemRect.height();
			double itemLeft = itemPos.x();
			double itemRight = itemLeft + itemRect.width();

			if (player->velY < 0 && playerTop < itemBottom && playerTop > itemTop - 10 &&
				playerRight > itemLeft && playerLeft < itemRight) {
				hitHead = true;
				player->velY = 0;
				player->setY(itemBottom);
				continue;
			}

			bool fallingOnto = player->velY >= 0 &&
				playerFeet <= itemTop + 10 &&
				playerCenterX >= itemLeft &&
				playerCenterX <= itemRight;

			QRectF playerFeetBox(
				playerCenterX - 5,
				playerFeet,
				10,
				2
			);

			QRectF itemTopSurface(
				itemLeft,
				itemTop,
				itemRight - itemLeft,
				5
			);

			if (playerFeetBox.intersects(itemTopSurface)) {
				stillSupported = true;
			}

			if (fallingOnto) {
				platformGround = itemTop;
				platformFound = true;
				stillSupported = true;

				player->lastPlatformY = itemTop;
				player->lastPlatformLeft = itemLeft;
				player->lastPlatformRight = itemRight;
				player->hasLastPlatform = true;
			}
		}
	}

	if (!stillSupported && player->isOnGround()) {
		player->forceFall();
		player->setOnGround(false);
	}

	if (!platformFound && player->hasLastPlatform) {
		if (player->y() + player->boundingRect().height() <= player->lastPlatformY + 10 &&
			playerCenterX >= player->lastPlatformLeft &&
			playerCenterX <= player->lastPlatformRight) {
			platformGround = player->lastPlatformY;
			platformFound = true;
		}
		else {
			player->hasLastPlatform = false;
		}
	}

	player->updatePhysics(0.8, platformFound ? platformGround : currentLevel->groundY());

	QList<Enemy*> enemiesCopy = currentLevel->getEnemies();
	for (Enemy* enemy : enemiesCopy) {
		if (enemy && currentLevel->items().contains(enemy) && !enemy->isStomped()) {
			enemy->updateAI();
		}
	}

	for (Enemy* enemy : enemiesCopy) {
		if (enemy && currentLevel->items().contains(enemy) && !enemy->isStomped()) {
			if (player->collidesWithItem(enemy)) {
				double playerFeet = player->y() + player->boundingRect().height();
				double playerTop = player->y();
				double playerLeft = player->x();
				double playerRight = player->x() + player->boundingRect().width();
				
				double enemyTop = enemy->y();
				double enemyBottom = enemy->y() + enemy->boundingRect().height();
				double enemyLeft = enemy->x();
				double enemyRight = enemy->x() + enemy->boundingRect().width();
				
				bool isStomping = player->velY > 0 &&
					playerFeet <= enemyTop + 15 &&
					playerTop < enemyTop &&
					playerCenterX >= enemyLeft && 
					playerCenterX <= enemyRight &&
					enemy->canBeStomped();
				
				if (isStomping) {
					enemy->getStomped();
					currentLevel->removeEnemy(enemy);
					player->velY = -8.0;
					GameState::score += 100;
				} else if (!player->isInvincible()) {
					if (player->getState() == Player::Small) {
						player->loseLife();
						player->setInvincibilityTimer(2000);
						if (player->getLives() <= 0) {
						}
					} else {
						player->setState(Player::Small);
						player->setInvincibilityTimer(2000);
					}
				}
			}
		}
	}

	if (player->x() >= 1500) {
		timer->stop();
		QString messageText;
		player->addCoins(10);
		GameState::score += 1000;

		GameState::coins = player->getCoins();
		GameState::lives = player->getLives();
		GameState::marioState = player->getState();
		
			nextLevelToLoad = 0;

		QGraphicsTextItem* winText = currentLevel->addText("Congratulations!\nYou completed the game!");
		winText->setDefaultTextColor(Qt::green);
		winText->setFont(QFont("Arial", 22, QFont::Bold));
		winText->setPos(visibleRect.center().x() - winText->boundingRect().width() / 2,
			visibleRect.center().y() - winText->boundingRect().height() / 2 - 40);
		startText = winText;
		
		exitButton = new QPushButton("Exit Game");
		exitButton->setFont(QFont("Arial", 18, QFont::Bold));
		exitButton->setStyleSheet("QPushButton { background-color: #F44336; color: white; border: 2px solid #D32F2F; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #D32F2F; } QPushButton:pressed { background-color: #C62828; }");
		exitButton->setFixedSize(200, 50);
		connect(exitButton, &QPushButton::clicked, this, &GUIManager::exitGame);
		
		exitButtonProxy = currentLevel->addWidget(exitButton);
		exitButtonProxy->setZValue(10);
		exitButtonProxy->setPos(
			visibleRect.center().x() - exitButton->width() / 2,
			visibleRect.center().y() - exitButton->height() / 2 + 40
		);
		
		gameStarted = false;
		return;
	}

	if (player->getLives() <= 0) {
		timer->stop();
		QString messageText;
		GameState::coins = 0;
		GameState::score = 0;
		nextLevelToLoad = currentLevel->levelNumber();

		QGraphicsTextItem* winText = currentLevel->addText("Game Over!");
		winText->setDefaultTextColor(Qt::red);
		winText->setFont(QFont("Arial", 22, QFont::Bold));
		winText->setPos(visibleRect.center().x() - winText->boundingRect().width() / 2,
			visibleRect.center().y() - winText->boundingRect().height() / 2 - 40);
		startText = winText;
		
		restartButton = new QPushButton("Restart Game");
		restartButton->setFont(QFont("Arial", 18, QFont::Bold));
		restartButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 2px solid #45a049; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #45a049; } QPushButton:pressed { background-color: #3d8b40; }");
		restartButton->setFixedSize(200, 50);
		connect(restartButton, &QPushButton::clicked, this, &GUIManager::restartGame);
		
		restartButtonProxy = currentLevel->addWidget(restartButton);
		restartButtonProxy->setZValue(10);
		restartButtonProxy->setPos(
			visibleRect.center().x() - restartButton->width() / 2,
			visibleRect.center().y() - restartButton->height() / 2 + 40
		);
		
		gameStarted = false;
		return;
	}

	if (livesText) {
		livesText->setPlainText(QString("Lives: %1").arg(player->getLives()));
		livesText->setPos(visibleRect.left() + 10, visibleRect.top() + 10);
	}
	
	if (scoreText) {
		scoreText->setPlainText(QString("Score: %1").arg(GameState::score));
		scoreText->setPos(visibleRect.left() + 10, visibleRect.top() + 40);
	}
	
	if (levelText) {
		levelText->setPos(visibleRect.center().x() - levelText->boundingRect().width() / 2,
			visibleRect.top() + 10);
	}

	centerOn(player);

	if (coinText) {
		coinText->setPlainText(QString("%1").arg(player->getCoins()));
		coinText->setPos(visibleRect.right() - 80, visibleRect.top() + 10);
	}

	if (coinIcon) {
		coinIcon->setPos(visibleRect.right() - 110, visibleRect.top() + 10);
	}
}

void GUIManager::openSettings() {
	loadSettingsMenu();
}

void GUIManager::loadSettingsMenu() {
	QGraphicsScene* settingsScene = new QGraphicsScene();
	settingsScene->setSceneRect(0, 0, 1600, 400);

	QPixmap backgroundPixmap(":/images/background.png");
	QGraphicsPixmapItem* bg = new QGraphicsPixmapItem(backgroundPixmap.scaled(1600, 400));
	bg->setZValue(-1);
	settingsScene->addItem(bg);

	settingsTitle = settingsScene->addText("Settings - Control Scheme");
	settingsTitle->setDefaultTextColor(Qt::white);
	settingsTitle->setFont(QFont("Arial", 24, QFont::Bold));
	settingsTitle->setZValue(10);
	settingsTitle->setPos(
		width() / 2 - settingsTitle->boundingRect().width() / 2,
		height() / 2 - 120
	);

	adwButton = new QPushButton("A/D/W Controls\n(A/D = Move, W/Space = Jump)");
	adwButton->setFont(QFont("Arial", 14, QFont::Bold));
	if (GameState::controlScheme == ADW_Controls) {
		adwButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 3px solid #45a049; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #45a049; }");
	} else {
		adwButton->setStyleSheet("QPushButton { background-color: #666; color: white; border: 2px solid #555; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #555; }");
	}
	adwButton->setFixedSize(250, 80);
	connect(adwButton, &QPushButton::clicked, this, &GUIManager::selectADWControls);
	
	adwButtonProxy = settingsScene->addWidget(adwButton);
	adwButtonProxy->setZValue(10);
	adwButtonProxy->setPos(
		width() / 2 - adwButton->width() / 2 - 150,
		height() / 2 - adwButton->height() / 2
	);

	arrowButton = new QPushButton("Arrow Keys Controls\n(Left/Right = Move, Up = Jump)");
	arrowButton->setFont(QFont("Arial", 14, QFont::Bold));
	if (GameState::controlScheme == ArrowKeys_Controls) {
		arrowButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 3px solid #45a049; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #45a049; }");
	} else {
		arrowButton->setStyleSheet("QPushButton { background-color: #666; color: white; border: 2px solid #555; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #555; }");
	}
	arrowButton->setFixedSize(250, 80);
	connect(arrowButton, &QPushButton::clicked, this, &GUIManager::selectArrowControls);
	
	arrowButtonProxy = settingsScene->addWidget(arrowButton);
	arrowButtonProxy->setZValue(10);
	arrowButtonProxy->setPos(
		width() / 2 - arrowButton->width() / 2 + 150,
		height() / 2 - arrowButton->height() / 2
	);

	backButton = new QPushButton("Back to Menu");
	backButton->setFont(QFont("Arial", 16, QFont::Bold));
	backButton->setStyleSheet("QPushButton { background-color: #FF9800; color: white; border: 2px solid #F57C00; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #F57C00; } QPushButton:pressed { background-color: #E65100; }");
	backButton->setFixedSize(200, 50);
	connect(backButton, &QPushButton::clicked, this, &GUIManager::backToMenu);
	
	backButtonProxy = settingsScene->addWidget(backButton);
	backButtonProxy->setZValue(10);
	backButtonProxy->setPos(
		width() / 2 - backButton->width() / 2,
		height() / 2 + 80
	);

	setScene(settingsScene);
}

void GUIManager::selectADWControls() {
	GameState::controlScheme = ADW_Controls;
	if (adwButton) {
		adwButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 3px solid #45a049; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #45a049; }");
	}
	if (arrowButton) {
		arrowButton->setStyleSheet("QPushButton { background-color: #666; color: white; border: 2px solid #555; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #555; }");
	}
}

void GUIManager::selectArrowControls() {
	GameState::controlScheme = ArrowKeys_Controls;
	if (arrowButton) {
		arrowButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 3px solid #45a049; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #45a049; }");
	}
	if (adwButton) {
		adwButton->setStyleSheet("QPushButton { background-color: #666; color: white; border: 2px solid #555; border-radius: 5px; padding: 15px 30px; } QPushButton:hover { background-color: #555; }");
	}
}

void GUIManager::backToMenu() {
	if (adwButton) {
		disconnect(adwButton, nullptr, this, nullptr);
		adwButton = nullptr;
	}
	if (arrowButton) {
		disconnect(arrowButton, nullptr, this, nullptr);
		arrowButton = nullptr;
	}
	if (backButton) {
		disconnect(backButton, nullptr, this, nullptr);
		backButton = nullptr;
	}
	
	adwButtonProxy = nullptr;
	arrowButtonProxy = nullptr;
	backButtonProxy = nullptr;
	settingsTitle = nullptr;
	
	if (gameStarted && gamePaused && currentLevel) {
		setScene(currentLevel);
		update();
		showPauseMenu();
	} else {
		gameStarted = false;
		gamePaused = false;
		loadInitialScreen();
	}
}

void GUIManager::backToPauseMenu() {
	backToMenu();
}

void GUIManager::exitGame() {
	if (exitButton) {
		disconnect(exitButton, nullptr, this, nullptr);
		exitButton = nullptr;
	}
	exitButtonProxy = nullptr;
	
	if (startText && currentLevel) {
		currentLevel->removeItem(startText);
		delete startText;
		startText = nullptr;
	}
	
	qApp->quit();
}

void GUIManager::restartGame() {
	if (restartButton) {
		disconnect(restartButton, nullptr, this, nullptr);
		restartButton = nullptr;
	}
	restartButtonProxy = nullptr;
	
	if (startText && currentLevel) {
		currentLevel->removeItem(startText);
		delete startText;
		startText = nullptr;
	}
	
	Level* newLevel = game->restartLevel();
	loadLevelScene(newLevel);
	gameStarted = true;
	gamePaused = false;
	timer->start(30);
}

void GUIManager::pauseGame() {
	if (!gameStarted || gamePaused) {
		return;
	}
	
	gamePaused = true;
	timer->stop();
	showPauseMenu();
}

void GUIManager::resumeGame() {
	if (!gamePaused) {
		return;
	}
	
	if (!gameStarted) {
		return;
	}
	
	gamePaused = false;
	
	if (timer) {
		timer->start(30);
	}
	
	QTimer::singleShot(0, this, [this]() {
		hidePauseMenu();
	});
}

void GUIManager::showPauseMenu() {
	if (!currentLevel) {
		return;
	}
	
	if (pauseOverlay && currentLevel) {
		currentLevel->removeItem(pauseOverlay);
		delete pauseOverlay;
		pauseOverlay = nullptr;
	}
	if (pauseTitle && currentLevel) {
		currentLevel->removeItem(pauseTitle);
		delete pauseTitle;
		pauseTitle = nullptr;
	}
	if (resumeButtonProxy && currentLevel) {
		if (resumeButton) {
			disconnect(resumeButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(resumeButtonProxy);
		resumeButtonProxy->deleteLater();
		resumeButtonProxy = nullptr;
		resumeButton = nullptr;
	}
	if (pauseSettingsButtonProxy && currentLevel) {
		if (pauseSettingsButton) {
			disconnect(pauseSettingsButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(pauseSettingsButtonProxy);
		pauseSettingsButtonProxy->deleteLater();
		pauseSettingsButtonProxy = nullptr;
		pauseSettingsButton = nullptr;
	}
	if (quitButtonProxy && currentLevel) {
		if (quitButton) {
			disconnect(quitButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(quitButtonProxy);
		quitButtonProxy->deleteLater();
		quitButtonProxy = nullptr;
		quitButton = nullptr;
	}
	
	QRectF visibleRect = mapToScene(viewport()->rect()).boundingRect();
	
	pauseOverlay = new QGraphicsRectItem(visibleRect);
	pauseOverlay->setBrush(QBrush(QColor(0, 0, 0, 180)));
	pauseOverlay->setPen(Qt::NoPen);
	pauseOverlay->setZValue(100);
	pauseOverlay->setAcceptHoverEvents(false);
	pauseOverlay->setAcceptedMouseButtons(Qt::NoButton);
	pauseOverlay->setFlag(QGraphicsItem::ItemIsSelectable, false);
	pauseOverlay->setFlag(QGraphicsItem::ItemIsFocusable, false);
	pauseOverlay->setFlag(QGraphicsItem::ItemStopsClickFocusPropagation, false);
	currentLevel->addItem(pauseOverlay);
	
	pauseTitle = currentLevel->addText("PAUSED");
	pauseTitle->setDefaultTextColor(Qt::white);
	pauseTitle->setFont(QFont("Arial", 32, QFont::Bold));
	pauseTitle->setZValue(101);
	pauseTitle->setPos(
		visibleRect.center().x() - pauseTitle->boundingRect().width() / 2,
		visibleRect.center().y() - 120
	);
	
	resumeButton = new QPushButton("Resume");
	resumeButton->setFont(QFont("Arial", 18, QFont::Bold));
	resumeButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; border: 2px solid #45a049; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #45a049; } QPushButton:pressed { background-color: #3d8b40; }");
	resumeButton->setFixedSize(200, 50);
	resumeButton->setEnabled(true);
	resumeButton->setVisible(true);
	connect(resumeButton, &QPushButton::clicked, this, &GUIManager::resumeGame);
	
	resumeButtonProxy = currentLevel->addWidget(resumeButton);
	resumeButtonProxy->setZValue(101);
	resumeButtonProxy->setFlag(QGraphicsItem::ItemIsFocusable, true);
	resumeButtonProxy->setFlag(QGraphicsItem::ItemIsSelectable, false);
	resumeButtonProxy->setAcceptedMouseButtons(Qt::LeftButton);
	resumeButtonProxy->setPos(
		visibleRect.center().x() - resumeButton->width() / 2,
		visibleRect.center().y() - 40
	);
	
	pauseSettingsButton = new QPushButton("Settings");
	pauseSettingsButton->setFont(QFont("Arial", 18, QFont::Bold));
	pauseSettingsButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; border: 2px solid #1976D2; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #1976D2; } QPushButton:pressed { background-color: #1565C0; }");
	pauseSettingsButton->setFixedSize(200, 50);
	connect(pauseSettingsButton, &QPushButton::clicked, this, &GUIManager::openSettings);
	
	pauseSettingsButtonProxy = currentLevel->addWidget(pauseSettingsButton);
	pauseSettingsButtonProxy->setZValue(101);
	pauseSettingsButtonProxy->setFlag(QGraphicsItem::ItemIsFocusable, true);
	pauseSettingsButtonProxy->setAcceptedMouseButtons(Qt::LeftButton);
	pauseSettingsButtonProxy->setPos(
		visibleRect.center().x() - pauseSettingsButton->width() / 2,
		visibleRect.center().y() + 20
	);
	
	quitButton = new QPushButton("Quit to Menu");
	quitButton->setFont(QFont("Arial", 18, QFont::Bold));
	quitButton->setStyleSheet("QPushButton { background-color: #F44336; color: white; border: 2px solid #D32F2F; border-radius: 5px; padding: 10px 30px; } QPushButton:hover { background-color: #D32F2F; } QPushButton:pressed { background-color: #C62828; }");
	quitButton->setFixedSize(200, 50);
	connect(quitButton, &QPushButton::clicked, this, &GUIManager::quitToMenu);
	
	quitButtonProxy = currentLevel->addWidget(quitButton);
	quitButtonProxy->setZValue(101);
	quitButtonProxy->setFlag(QGraphicsItem::ItemIsFocusable, true);
	quitButtonProxy->setAcceptedMouseButtons(Qt::LeftButton);
	quitButtonProxy->setPos(
		visibleRect.center().x() - quitButton->width() / 2,
		visibleRect.center().y() + 80
	);
	
	update();
}

void GUIManager::hidePauseMenu() {
	if (!currentLevel) {
		return;
	}
	
	if (pauseTitle) {
		currentLevel->removeItem(pauseTitle);
		delete pauseTitle;
		pauseTitle = nullptr;
	}
	
	if (resumeButtonProxy && currentLevel) {
		if (resumeButton) {
			resumeButton->setVisible(false);
			disconnect(resumeButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(resumeButtonProxy);
		resumeButtonProxy->deleteLater();
		resumeButtonProxy = nullptr;
		resumeButton = nullptr;
	}
	
	if (pauseSettingsButtonProxy && currentLevel) {
		if (pauseSettingsButton) {
			pauseSettingsButton->setVisible(false);
			disconnect(pauseSettingsButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(pauseSettingsButtonProxy);
		pauseSettingsButtonProxy->deleteLater();
		pauseSettingsButtonProxy = nullptr;
		pauseSettingsButton = nullptr;
	}
	
	if (quitButtonProxy && currentLevel) {
		if (quitButton) {
			quitButton->setVisible(false);
			disconnect(quitButton, nullptr, this, nullptr);
		}
		currentLevel->removeItem(quitButtonProxy);
		quitButtonProxy->deleteLater();
		quitButtonProxy = nullptr;
		quitButton = nullptr;
	}
	
	pauseMenuProxy = nullptr;
	
	if (pauseOverlay && currentLevel) {
		currentLevel->removeItem(pauseOverlay);
		delete pauseOverlay;
		pauseOverlay = nullptr;
	}
	
	if (currentLevel) {
		QRectF visibleRect = mapToScene(viewport()->rect()).boundingRect();
		currentLevel->update(visibleRect);
	}
	
	update();
	
	if (viewport()) {
		viewport()->update();
	}
}

void GUIManager::quitToMenu() {
	hidePauseMenu();
	
	timer->stop();
	gameStarted = false;
	gamePaused = false;
	
	GameState::reset();
	
	loadInitialScreen();
}
