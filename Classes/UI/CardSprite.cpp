#include "CardSprite.h"

CardSprite* CardSprite::create(CardData* data)
{
    auto node = new (std::nothrow) CardSprite();
    if (node && node->init(data)) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool CardSprite::init(CardData* data)
{
    if (!Node::init()) return false;
    _data = data;
    CC_SAFE_RETAIN(_data);
    this->setAnchorPoint(Vec2(0.5, 0.5)); // 确保锚点在中心
    build();
    return true;
}

void CardSprite::build()
{
    // 1. 卡牌背景
    auto bg = Sprite::create(_data->getCardBgPath());
    this->setContentSize(bg->getContentSize());
    bg->setPosition(getContentSize() / 2);
    addChild(bg, 0);

    auto size = getContentSize();

    // 2. 中心大号数字
    auto bigNum = Sprite::create(_data->getBigNumberPath());
    bigNum->setPosition(size / 2);
    addChild(bigNum, 1);

    // 3. 左上角：小号数字
    auto smallNum = Sprite::create(_data->getSmallNumberPath());

    smallNum->setAnchorPoint(Vec2(0, 1));
    smallNum->setPosition(Vec2(10, size.height - 10));

    addChild(smallNum, 2);

    // 4. 右上角：花色（你要求保留的）
    auto suitR = Sprite::create(_data->getSuitIconPath());
    suitR->setAnchorPoint(Vec2(1, 1));
    suitR->setPosition(Vec2(size.width - 10, size.height - 10));
    addChild(suitR, 2);
}