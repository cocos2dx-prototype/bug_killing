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
#include "Ant.hpp"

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
    
    auto ant = Ant::createAnt();
    ant->setPosition(Vec2(100, 100));
    this->addChild(ant, kChildTagBugAnt);

    ant->move(Vec2(540.0f, 250.0f), 150.0f);
}

void GameScene::_onBtnExitTouched() {
    CCLOG("===_onBtnExitTouched===");
    auto pScene = HomeScene::createHomeScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, pScene));
}

#pragma mark - ### Public Methods ###

