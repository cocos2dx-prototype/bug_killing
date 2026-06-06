//
//  Ant.cpp
//  BugKilling
//
//  Created by hoangbui-fe on 7/6/26.
//
//

#include "Ant.hpp"
#include "StyleGuide.h"

USING_NS_CC;

Ant::Ant() {

}

Ant::~Ant() {

}

Ant* Ant::createAnt() {
	auto pRet = new Ant();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool Ant::init() {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}
    
	return true;
}

void Ant::update(float delta) {
	Node::update(delta);
}

void Ant::onEnter() {
	Node::onEnter();

}

void Ant::onExit() {
	Node::onExit();
	
}

#pragma mark - ### Private Methods ###
void Ant::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
}

void Ant::initObjects() {
    // Create sprite
    _pSprite = Sprite::createWithSpriteFrameName(ANT_MOVE_01);
    addChild(_pSprite);
    this->setCascadeOpacityEnabled(true);

    // Create animation frames
    Vector<SpriteFrame*> frames;
    
    auto frameCache = SpriteFrameCache::getInstance();

    auto frame1 = frameCache->getSpriteFrameByName(ANT_MOVE_01);
    auto frame2 = frameCache->getSpriteFrameByName(ANT_MOVE_02);

    if (!frame1 || !frame2) {
        CCLOGERROR("Ant frames not found in ant.plist");
    }

    frames.pushBack(frame1);
    frames.pushBack(frame2);

    auto animation = Animation::createWithSpriteFrames(frames, 0.15f);
    auto animate = Animate::create(animation);

    _pSprite->runAction(RepeatForever::create(animate));
}

#pragma mark - ### Public Methods ###
void Ant::registerCB(std::function<void()> callback) {
    _callback = callback;
}

void Ant::move(const Vec2& endPos, float moveSpeed) {
    const Vec2 startPos = getPosition();
    const Vec2 direction = endPos - startPos;

    if (direction.isZero()){
        return;
    }

    // Calculate rotation angle
    float angleRad = atan2f(direction.y, direction.x);
    float angleDeg = CC_RADIANS_TO_DEGREES(angleRad);

    // Assuming ant image faces right (0 degrees)
    setRotation(-angleDeg);

    // Calculate move duration
    float distance = direction.length();
    float duration = distance / moveSpeed;

    stopAllActions();
    // Move to destination
    Vector<FiniteTimeAction*> listAction;
    listAction.pushBack(MoveTo::create(duration, endPos));
    listAction.pushBack(FadeTo::create(0.35f, 0));
    listAction.pushBack(CallFunc::create([this](){
        setVisible(false);
        _callback();
    }));
    runAction(Sequence::create(listAction));
}
