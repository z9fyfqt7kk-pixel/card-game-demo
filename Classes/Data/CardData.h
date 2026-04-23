#ifndef CARD_DATA_H
#define CARD_DATA_H

#include "cocos2d.h"
USING_NS_CC;

// 卡牌花色（对应suits文件夹）
enum class CardSuit
{
    CLUB,     // 梅花(黑)
    DIAMOND,  // 方块(红)
    HEART,    // 红桃(红)
    SPADE     // 黑桃(黑)
};

// 卡牌点数 1~13
enum class CardRank
{
    RANK_1 = 1,
    RANK_2,
    RANK_3,
    RANK_4,
    RANK_5,
    RANK_6,
    RANK_7,
    RANK_8,
    RANK_9,
    RANK_10,
    RANK_11,
    RANK_12,
    RANK_13
};

class CardData : public cocos2d::Ref
{
public:
    static CardData* create(CardSuit suit, CardRank rank);
    bool init(CardSuit suit, CardRank rank);

    // 获取属性
    CardSuit getSuit() const { return _suit; }
    CardRank getRank() const { return _rank; }
    
    // 获取颜色：红/黑
    bool isRedColor() const;
    bool isBlackColor() const;

    std::string getRankString() const;

    //返回四张拼接图的路径
    std::string getCardBgPath() const;        // 背景
    std::string getBigNumberPath() const;     // 中心大号数字
    std::string getSmallNumberPath() const;   // 左上角小号数字
    std::string getSuitIconPath() const;      // 右上角花色图标

private:
    CardSuit _suit;    // 花色
    CardRank _rank;    // 点数
};

#endif