#include "CardData.h"
#include "base/ccUtils.h"

USING_NS_CC;

CardData* CardData::create(CardSuit suit, CardRank rank)
{
    CardData* card = new (std::nothrow) CardData();
    if (card && card->init(suit, rank))
    {
        card->autorelease();
        return card;
    }
    CC_SAFE_DELETE(card);
    return nullptr;
}

bool CardData::init(CardSuit suit, CardRank rank)
{
    _suit = suit;
    _rank = rank;
    return true;
}

// 红：红桃、方块
bool CardData::isRedColor() const
{
    return _suit == CardSuit::HEART || _suit == CardSuit::DIAMOND;
}

// 黑：黑桃、梅花
bool CardData::isBlackColor() const
{
    return _suit == CardSuit::SPADE || _suit == CardSuit::CLUB;
}

std::string CardData::getRankString() const
{
    switch (_rank)
    {
        case CardRank::RANK_1:  return "A";
        case CardRank::RANK_11: return "J";
        case CardRank::RANK_12: return "Q";
        case CardRank::RANK_13: return "K";
        default:                return StringUtils::format("%d", (int)_rank);
    }
}

std::string CardData::getCardBgPath() const
{
    return "cardres/card_general.png";
}

std::string CardData::getBigNumberPath() const
{
    std::string color = isRedColor() ? "red" : "black";
    std::string rankStr = getRankString();
    return StringUtils::format("cardres/number/big_%s_%s.png", color.c_str(), rankStr.c_str());
}

std::string CardData::getSmallNumberPath() const
{
    std::string color = isRedColor() ? "red" : "black";
    std::string rankStr = getRankString();
    return StringUtils::format("cardres/number/small_%s_%s.png", color.c_str(), rankStr.c_str());
}

std::string CardData::getSuitIconPath() const
{
    switch (_suit)
    {
        case CardSuit::CLUB:     return "cardres/suits/club.png";
        case CardSuit::DIAMOND:  return "cardres/suits/diamond.png";
        case CardSuit::HEART:    return "cardres/suits/heart.png";
        case CardSuit::SPADE:    return "cardres/suits/spade.png";
        default: return "";
    }
}