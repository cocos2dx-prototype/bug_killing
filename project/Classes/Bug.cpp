//
//  Bug.cpp
//  BugKilling
//
//  Created by hoangbui-fe on 7/6/26.
//
//

#include "Bug.hpp"
#include "StyleGuide.h"

USING_NS_CC;

Bug::Bug() {

}

Bug::~Bug() {

}

Bug* Bug::createBug(BugID bugID) {
	auto pRet = new Bug();
	if (pRet && pRet->init(bugID)) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool Bug::init(BugID bugID) {
	if (!Node::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects(bugID);
	}
    
	return true;
}

void Bug::update(float delta) {
	Node::update(delta);
}

void Bug::onEnter() {
	Node::onEnter();
    enableTouch();
}

void Bug::onExit() {
	Node::onExit();
    _eventDispatcher->removeEventListener(_touchListener);
}

void Bug::enableTouch() {
    // Enable touch
    {
        auto listener = EventListenerTouchOneByOne::create();
        listener->onTouchBegan = CC_CALLBACK_2(Bug::onTouchBegan, this);

        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
        _touchListener = listener;
    }
}

bool Bug::onTouchBegan(Touch *touch, Event *unused_event) {
    auto touchPos = touch->getLocation();
    CCLOG("touchPos.X = %f , touchPos.Y = %f",touchPos.x, touchPos.y);
    
    Vec2 localPos = _pSprite->convertToNodeSpace(
            touch->getLocation());
    Size size = _pSprite->getBoundingBox().size;
    Rect rect(0, 0, size.width, size.height);
    if (this->isVisible() && rect.containsPoint(localPos)) {
        _dead();
        return true;
    }
    return false;
}

#pragma mark - ### Private Methods ###
void Bug::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
}

void Bug::initObjects(BugID bugID) {
    auto& bugType = BUG_TYPES.at(bugID);
    // Create sprite
    _pSprite = Sprite::createWithSpriteFrameName(bugType.defaultFrame);
    addChild(_pSprite);
    this->setCascadeOpacityEnabled(true);
    
    // Create animation frames
    Vector<SpriteFrame*> frames;

    for (const auto& frameName : bugType.animationFrames)
    {
        auto frame = SpriteFrameCache::getInstance()
            ->getSpriteFrameByName(frameName);

        if (frame)
        {
            frames.pushBack(frame);
        }
    }

    auto animation = Animation::createWithSpriteFrames(frames, 0.15f);
    auto animate = Animate::create(animation);

    _pSprite->runAction(RepeatForever::create(animate));
    
    _deadFrame = bugType.deadFrame;
}

void Bug::_dead() {
    this->stopAllActions();
    _pSprite->stopAllActions();
    _pSprite->setSpriteFrame(_deadFrame);
    _pSprite->setRotation(120.0f);
    Vector<FiniteTimeAction*> listAction;
    listAction.pushBack(FadeTo::create(0.35f, 0));
    listAction.pushBack(CallFunc::create([this](){
        setVisible(false);
        _callback();
    }));
    runAction(Sequence::create(listAction));
}

#pragma mark - ### Public Methods ###
void Bug::registerCB(std::function<void()> callback) {
    _callback = callback;
}

void Bug::move(const Vec2& endPos, float moveSpeed) {
    const Vec2 startPos = getPosition();
    const Vec2 direction = endPos - startPos;

    if (direction.isZero()){
        return;
    }

    // Calculate rotation angle
    float angleRad = atan2f(direction.y, direction.x);
    float angleDeg = CC_RADIANS_TO_DEGREES(angleRad);

    // Assuming Bug image faces right (0 degrees)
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
