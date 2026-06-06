//
//  HomeScene.hpp
//  BugKilling
//
//  Created by hoangbui-fe on 6/6/26.
//
//

#ifndef HomeScene_hpp
#define HomeScene_hpp

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class HomeScene : public cocos2d::Scene {
public:
	HomeScene();
	~HomeScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagMainBG,
        kChildTagBtnPlay,
	};

public:
	static cocos2d::Scene* createHomeScene();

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
	float _scaleRatio;
    
    cocos2d::Sprite *_pBG = nullptr;
    cocos2d::ui::Button *_pBtnPlay = nullptr;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    void _onBtnPlayTouched();

public:

};

#endif /* HomeScene_hpp */
