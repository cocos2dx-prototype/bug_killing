//
//  Bug.hpp
//  BugKilling
//
//  Created by hoangbui-fe on 7/6/26.
//
//

#ifndef Bug_hpp
#define Bug_hpp

#include "cocos2d.h"
#include "StyleGuide.h"

class Bug : public cocos2d::Node {
public:
	Bug();
	~Bug();

public:
	enum ChildTag {

	};

public:
	static Bug* createBug(BugID bugID);

private:
	virtual bool init(BugID bugID);
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();
    
    void enableTouch();
    bool onTouchBegan(cocos2d::Touch *touch, cocos2d::Event *unused_event);

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
    
    cocos2d::Sprite* _pSprite = nullptr;
    std::string _deadFrame = "";
    std::function<void()> _callback;
    cocos2d::EventListenerTouchOneByOne* _touchListener = nullptr;
public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects(BugID bugID);
    void _dead();
    
public:
    void registerCB(std::function<void()> callback);
    void move(const cocos2d::Vec2& endPos, float moveSpeed = 100.0f);
};

#endif /* Bug_hpp */
