//
//  StyleGuide.h
//  BugKilling
//
//  Created by hoangbui-fe on 6/6/26.
//

#ifndef StyleGuide_h
#define StyleGuide_h

#include <string>
#include "cocos2d.h"

static const std::string MAINSCENE_BACKGROUND = "MainSceneBg.jpg";
static const std::string PLAYSCENE_BACKGROUND = "PlaySceneBg.jpg";
static const std::string BUTTON_PLAY = "main/PlayButton.png";
static const std::string BUTTON_EXIT = "main/ExitButton.png";
static const std::string ANT_MOVE_01 = "main/bug-ant-move-01.png";
static const std::string ANT_MOVE_02 = "main/bug-ant-move-02.png";
static const std::string ANT_DEAD = "main/but-ant-dead.png";
static const std::string SPIDER_MOVE_01 = "main/spider_move_01.png";
static const std::string SPIDER_MOVE_02 = "main/spider_move_02.png";
static const std::string SPIDER_DEAD = "main/spider-dead.png";

enum class BugID {
    NONE = 0,
    ANT = 1,
    SPIDER = 2
};

struct BugType {
    std::string defaultFrame;
    std::vector<std::string> animationFrames;
    std::string deadFrame;
};

static const std::map<BugID, BugType> BUG_TYPES = {
    {
        BugID::ANT,
        {
            ANT_MOVE_01,
            {
                ANT_MOVE_01,
                ANT_MOVE_02
            },
            ANT_DEAD
        }
    },

    {
        BugID::SPIDER,
        {
            SPIDER_MOVE_01,
            {
                SPIDER_MOVE_01,
                SPIDER_MOVE_02
            },
            SPIDER_DEAD
        }
    }
};

#endif /* StyleGuide_h */
