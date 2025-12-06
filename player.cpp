#include "Player.h"
#include <QPixmap>
#include <QGraphicsScene>
#include <QTimer>

Player::Player(int initialHealth)
	: QGraphicsPixmapItem(), Character(initialHealth), velY(0), jumping(false), 
	  marioState(Small), lives(3), normalHeight(32), onGround(true) {

	invincible = false;
	visibleState = true;

	invincibilityTimer = new QTimer();
	invincibilityTimer->setSingleShot(true);
	connect(invincibilityTimer, &QTimer::timeout, this, &Player::endInvincibility);

	blinkTimer = new QTimer();
	connect(blinkTimer, &QTimer::timeout, this, &Player::toggleBlinkOpacity);
	
	smallIdlePixmap = QPixmap(":/images/mario_small_idle.png");
	smallRunFrames.append(QPixmap(":/images/mario_small_run1.png"));
	smallRunFrames.append(QPixmap(":/images/mario_small_run2.png"));
	smallRunFrames.append(QPixmap(":/images/mario_small_run3.png"));
	smallJumpPixmap = QPixmap(":/images/mario_small_jump.png");
	smallSlidePixmap = QPixmap(":/images/mario_small_slide.png");
	
	bigIdlePixmap = QPixmap(":/images/mario_big_idle.png");
	bigRunFrames.append(QPixmap(":/images/mario_big_run1.png"));
	bigRunFrames.append(QPixmap(":/images/mario_big_run2.png"));
	bigRunFrames.append(QPixmap(":/images/mario_big_run3.png"));
	bigJumpPixmap = QPixmap(":/images/mario_big_jump.png");
	bigSlidePixmap = QPixmap(":/images/mario_big_slide.png");
	
	updateSpriteReferences();
	
	applyPixmap(*currentIdlePixmap);

	facingRight = true;
	currentWalkFrame = 0;
	walking = false;
	walkAnimTimer = new QTimer(this);
	walkAnimTimer->setInterval(100);
	connect(walkAnimTimer, &QTimer::timeout, this, &Player::advanceWalkFrame);

	setFlag(QGraphicsItem::ItemIsFocusable);
	setFocus();
}

void Player::updateSpriteReferences() {
	if (marioState == Small) {
		currentIdlePixmap = &smallIdlePixmap;
		currentRunFrames = &smallRunFrames;
		currentJumpPixmap = &smallJumpPixmap;
		currentSlidePixmap = &smallSlidePixmap;
		normalHeight = 32;
	} else {
		currentIdlePixmap = &bigIdlePixmap;
		currentRunFrames = &bigRunFrames;
		currentJumpPixmap = &bigJumpPixmap;
		currentSlidePixmap = &bigSlidePixmap;
		normalHeight = 48;
	}
}

void Player::setState(MarioState state) {
	if (marioState == state) return;
	
	double oldHeight = normalHeight;
	marioState = state;
	updateSpriteReferences();
	
	if (oldHeight != normalHeight) {
		double deltaY = oldHeight - normalHeight;
		setY(y() + deltaY);
	}
	
	if (!jumping && !walking) {
		applyPixmap(*currentIdlePixmap);
	}
}

void Player::loseLife() {
	if (lives > 0) {
		lives--;
	}
}

void Player::gainLife() {
	lives++;
}

Player::Player(const Player& other)
	: QGraphicsPixmapItem(), Character(other.health)
{
	this->setPixmap(other.pixmap());

	velY = 0;
	jumping = false;
	normalHeight = other.normalHeight;
	health = other.health;
	marioState = other.marioState;
	lives = other.lives;
	updateSpriteReferences();
}

void Player::setHealth(int h)
{
	health = h;
}

void Player::applyPixmap(const QPixmap& pix) {
	QPixmap final = facingRight ? pix : pix.transformed(QTransform().scale(-1, 1));
	int width = (marioState == Small) ? 32 : 40;
	setPixmap(final.scaled(width, normalHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void Player::startWalking() {
	if (walking || isJumping()) return;
	walking = true;
	currentWalkFrame = 0;
	walkAnimTimer->start();
}

void Player::advanceWalkFrame() {
	if (!walking) return;

	if (currentRunFrames->isEmpty()) return;

	currentWalkFrame = (currentWalkFrame + 1) % currentRunFrames->size();
	applyPixmap((*currentRunFrames)[currentWalkFrame]);
}

void Player::setIdle() {
	walking = false;
	walkAnimTimer->stop();
	applyPixmap(*currentIdlePixmap);
}

void Player::endInvincibility() {
	invincible = false;
	blinkTimer->stop();
	setOpacity(1.0);
}

void Player::setInvincibilityTimer(int durationMs) {
    invincible = true;
    setOpacity(0.2);
    blinkTimer->start(150);
    invincibilityTimer->start(durationMs);
}

void Player::toggleBlinkOpacity() {
	visibleState = !visibleState;
	setOpacity(visibleState ? 1.0 : 0.2);
}

void Player::moveLeft(double step) {
	double newX = x() - step;
	if (newX < 0) newX = 0;
	setX(newX);
	facingRight = false;
}

void Player::moveRight(double step) {
	if (scene()) {
		double maxX = scene()->sceneRect().width() - pixmap().width();
		double newX = x() + step;
		if (newX > maxX) newX = maxX;
		setX(newX);
	}
	else {
		setX(x() + step);
	}
	facingRight = true;
}

void Player::jumpUp(double velocity) {
	if (!jumping && onGround) {
		jumping = true;
		velY = -velocity;
		onGround = false;

		if (walking) {
			walking = false;
			walkAnimTimer->stop();
		}

		if (currentJumpPixmap && !currentJumpPixmap->isNull()) {
			applyPixmap(*currentJumpPixmap);
		}
	}
}

void Player::forceFall() {
	jumping = true;
	velY = 1.0;
}

void Player::updatePhysics(double gravity, double groundY) {
	if (jumping) {
		setY(y() + velY);
		velY += gravity;

		if (velY > 0 && y() + boundingRect().height() >= groundY) {
			setY(groundY - boundingRect().height());
			velY = 0;
			jumping = false;
			onGround = true;
		}
	}
}
