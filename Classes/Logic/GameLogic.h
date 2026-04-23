#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "cocos2d.h"
#include "Data/CardData.h"

USING_NS_CC;

class GameLogic
{
public:
    static GameLogic* getInstance();
    void initGame();
    void shuffle();

    CardData* getBottomCard() { return _bottomCard; }
    void setNewBottomCard(CardData* c) { _bottomCard = c; }

    Vector<CardData*>& getPlayerCards() { return _playerCards; }
    void removePlayerCard(CardData* c);
    void swapPlayerCardToTop(CardData* c);

    Vector<CardData*>& getTopCards() { return _topCards; }
    void removeTopCard(CardData* c);

    bool isMatch(CardData* playerCard);
    bool isWin();

    // 回退功能
    void pushState(const Vector<CardData*>& topPositions,
                    const Vector<CardData*>& handPositions);
    bool canUndo();
    void undo();

private:
    static GameLogic* _inst;
    GameLogic();

    Vector<CardData*> _allCards;
    CardData* _bottomCard;
    Vector<CardData*> _playerCards;
    Vector<CardData*> _topCards;
    
    // 回退栈
    struct GameState {
        CardData* bottomCard;
        Vector<CardData*> playerCards;
        Vector<CardData*> topCards;
        // 添加位置信息用于动画
        Vector<CardData*> playerCardPositions;
        Vector<CardData*> topCardPositions;
    };
    std::vector<GameState> _undoStack;
};

#define GAME GameLogic::getInstance()

#endif