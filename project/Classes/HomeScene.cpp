//
//  HomeScene.cpp
//  BugKilling
//
//  Created by hoangbui-fe on 6/6/26.
//
//

#include "HomeScene.hpp"
#include "GameScene.hpp"
#include "StyleGuide.h"

USING_NS_CC;

HomeScene::HomeScene() {

}

HomeScene::~HomeScene() {

}

Scene* HomeScene::createHomeScene() {
	auto pRet = new HomeScene();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool HomeScene::init() {
	if (!Scene::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}

	return true;
}

void HomeScene::update(float delta) {
	Scene::update(delta);
}

void HomeScene::onEnter() {
	Scene::onEnter();

}

void HomeScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void HomeScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
}

void HomeScene::initObjects() {
    // Background
    {
        auto pSprite = Sprite::create(MAINSCENE_BACKGROUND);
        this->addChild(pSprite, kChildTagMainBG);
        pSprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pSprite->setPosition(Vec2(_center));
        _pBG = pSprite;
    }
    
    // Btn Play
    {
        auto pBtn = ui::Button::create(BUTTON_PLAY, BUTTON_PLAY, "", ui::Widget::TextureResType::PLIST);
        this->addChild(pBtn, kChildTagBtnPlay);
        pBtn->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        pBtn->setPosition(Vec2(_center.x, _winSize.height * 0.1f + pBtn->getBoundingBox().size.height * 0.5f));
        pBtn->addClickEventListener([this](Ref* pSender){
            _onBtnPlayTouched();
        });
    }
}

void HomeScene::_onBtnPlayTouched() {
    CCLOG("===_onBtnPlayTouched===");
    auto pScene = GameScene::createGameScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, pScene));
}

#pragma mark - ### Public Methods ###

