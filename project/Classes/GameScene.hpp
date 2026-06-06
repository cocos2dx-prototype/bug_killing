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
#include "Ant.hpp"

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
    
    std::vector<Ant*> _activeBugs;
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();

    void _onBtnExitTouched();
    cocos2d::Vec2 _getRandomPositionOutsideScreen(float offset = 50.0f);
    
    Ant* _spawnBug();
    void _removeBug(Ant* bug);
    int _getActiveBugCount() const;
    void _ensureMinimumBugCount();
    void _trySpawnBug(float delta = 0);
public:

};

#endif /* GameScene_hpp */
