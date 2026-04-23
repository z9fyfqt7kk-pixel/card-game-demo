#ifndef CARD_SPRITE_H
#define CARD_SPRITE_H

#include "cocos2d.h"
#include "Data/CardData.h"

USING_NS_CC;

class CardSprite : public Node
{
public:
    static CardSprite* create(CardData* data);
    bool init(CardData* data);

    CardData* getCardData() { return _data; }

private:
    void build();        // 构建卡牌UI
    CardData* _data;     // 卡牌数据
};

#endif