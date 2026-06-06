//
//  Ant.hpp
//  BugKilling
//
//  Created by hoangbui-fe on 7/6/26.
//
//

#ifndef Ant_hpp
#define Ant_hpp

#include "cocos2d.h"

class Ant : public cocos2d::Node {
public:
	Ant();
	~Ant();

public:
	enum ChildTag {

	};

public:
	static Ant* createAnt();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
    
    cocos2d::Sprite* _pSprite = nullptr;
    std::function<void()> _callback;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    
public:
    void registerCB(std::function<void()> callback);
    void move(const cocos2d::Vec2& endPos, float moveSpeed = 100.0f);
};

#endif /* Ant_hpp */
