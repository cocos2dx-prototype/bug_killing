//
//  GameScene.hpp
//  TestDemo
//
//  Created by hoangbui-fe on 6/6/26.
//
//

#ifndef GameScene_hpp
#define GameScene_hpp

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagPlayBG,
        kChildTagBtnExit,
        kChildTagBugAnt,
        kChildTagSpider,
	};

public:
	static cocos2d::Scene* createGameScene();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
	cocos2d::Rect _safeArea;
    
    cocos2d::Sprite* _pBG;
    cocos2d::ui::Button* _pBtnExit;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

    void _onBtnExitTouched();
public:

};

#endif /* GameScene_hpp */
