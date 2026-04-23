#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include "cocos2d.h"
#include "UI/CardSprite.h"
#include "Logic/GameLogic.h"

USING_NS_CC;

class GameScene : public Layer
{
public:
    static Scene* createScene();
    bool init() override;
    CREATE_FUNC(GameScene);

private:
    Node* _bottomNode;
    Node* _topNode;
    Node* _handNode;
    Label* _tipLabel;

    void refreshUI();
    void onCardClick(CardSprite* card);
    void undoWithAnimation();
    void showWin();
};

#endif