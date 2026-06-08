//
//  GameScene.cpp
//  TestDemo
//
//  Created by hoangbui-fe on 6/6/26.
//
//

#include "GameScene.hpp"
#include "HomeScene.hpp"
#include "StyleGuide.h"
#include "GameConfig.h"

USING_NS_CC;

GameScene::GameScene() {

}

GameScene::~GameScene() {

}

Scene* GameScene::createGameScene() {
	auto pRet = new GameScene();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool GameScene::init() {
	if (!Scene::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}

	return true;
}

void GameScene::update(float delta) {
	Scene::update(delta);
}

void GameScene::onEnter() {
	Scene::onEnter();
    // Initial population
    _ensureMinimumBugCount();

    // Spawn one bug every 3 seconds
    schedule(CC_SCHEDULE_SELECTOR(GameScene::_trySpawnBug), SPAWN_INTERVAL);
}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
}

void GameScene::initObjects() {
    // Background
    {
        auto pSprite = Sprite::create(PLAYSCENE_BACKGROUND);
        this->addChild(pSprite, kChildTagPlayBG);
        pSprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pSprite->setPosition(Vec2(_center));
        _pBG = pSprite;
    }
    
    // Btn Play
    {
        auto pBtn = ui::Button::create(BUTTON_EXIT, BUTTON_EXIT, "", ui::Widget::TextureResType::PLIST);
        this->addChild(pBtn, kChildTagBtnExit);
        pBtn->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pBtn->setPosition(Vec2(20.0f + pBtn->getBoundingBox().size.width * 0.5f, 20.0f + pBtn->getBoundingBox().size.height * 0.5f));
        pBtn->addClickEventListener([this](Ref* pSender){
            _onBtnExitTouched();
        });
    }
}

void GameScene::_onBtnExitTouched() {
    CCLOG("===_onBtnExitTouched===");
    auto pScene = HomeScene::createHomeScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, pScene));
}

Vec2 GameScene::_getRandomPositionOutsideScreen(float offset) {
    const auto visibleSize =
        Director::getInstance()->getVisibleSize();

    const float width = visibleSize.width;
    const float height = visibleSize.height;

    int side = RandomHelper::random_int(0, 3);

    switch (side)
    {
    case 0:
        return Vec2(
            RandomHelper::random_real(0.0f, width),
            height + offset);

    case 1:
        return Vec2(
            RandomHelper::random_real(0.0f, width),
            -offset);

    case 2:
        return Vec2(
            -offset,
            RandomHelper::random_real(0.0f, height));

    case 3:
        return Vec2(
            width + offset,
            RandomHelper::random_real(0.0f, height));
    }

    return Vec2::ZERO;
}

Bug* GameScene::_spawnBug() {
    if (_activeBugs.size() >= MAX_BUG_COUNT) {
        return nullptr;
    }

    BugID bugID = static_cast<BugID>(cocos2d::RandomHelper::random_int(1, 2));
    
    auto bug = Bug::createBug(bugID);

    bug->setPosition(_getRandomPositionOutsideScreen());
    addChild(bug, kChildTagBug);
    _activeBugs.push_back(bug);
    bug->registerCB([this, bug](){
        _removeBug(bug);
    });
    bug->move(Vec2(540.0f, 250.0f), 150.0f);
    return bug;
}

void GameScene::_removeBug(Bug* bug) {
    auto it = std::find(
        _activeBugs.begin(),
        _activeBugs.end(),
        bug);

    if (it == _activeBugs.end())
    {
        return;
    }

    _activeBugs.erase(it);

    bug->removeFromParent();
    
    _ensureMinimumBugCount();
}

int GameScene::_getActiveBugCount() const {
    return static_cast<int>(_activeBugs.size());
}

void GameScene::_ensureMinimumBugCount() {
    while (_activeBugs.size() < MIN_BUG_COUNT) {
        _spawnBug();
    }
}

void GameScene::_trySpawnBug(float) {
    if (_activeBugs.size() < MAX_BUG_COUNT) {
        _spawnBug();
    }
}

#pragma mark - ### Public Methods ###

