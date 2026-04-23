#include "GameScene.h"

Scene* GameScene::createScene() {
	auto s = Scene::create();
	s->addChild(GameScene::create());
	return s;
}

bool GameScene::init()
{
	if (!Layer::init()) return false;
	auto sz = Director::getInstance()->getVisibleSize();
	auto winSize = Director::getInstance()->getWinSize();
	auto designSize = Director::getInstance()->getOpenGLView()->getDesignResolutionSize();
	CCLOG("VisibleSize: %f x %f", sz.width, sz.height);
	CCLOG("WinSize: %f x %f", winSize.width, winSize.height);
	CCLOG("DesignSize: %f x %f", designSize.width, designSize.height);

	// 上方棕色背景（参考图颜色）
	auto bgTop = LayerColor::create(Color4B(140, 100, 60, 255));
	bgTop->setContentSize(Size(1080, 1456)); // 1080x2080的70%
	bgTop->setPosition(Vec2(0, 624)); // 2080的30%
	addChild(bgTop);

	// 下方紫色手牌区（参考图底部紫色）
	auto bgBottom = LayerColor::create(Color4B(110, 30, 170, 255));
	bgBottom->setContentSize(Size(1080, 624)); // 1080x2080的30%
	bgBottom->setPosition(Vec2(0, 0));
	addChild(bgBottom);

	_tipLabel = Label::createWithSystemFont("点击手牌匹配消除", "Arial", 48);
	_tipLabel->setPosition(Vec2(540, 2040)); // 1080/2, 2080-40
	addChild(_tipLabel);

	// 上方牌位置（棕色区域，分成两列）
	_topNode = Node::create();
	_topNode->setPosition(Vec2(440, 1556)); // 1080/2, 2080*0.7
	addChild(_topNode);

	// 手牌位置（底部紫色区域中间）
	_handNode = Node::create();
	_handNode->setPosition(Vec2(540, 312)); // 1080/2, 2080*0.15
	addChild(_handNode);

	// 回退按钮（下方手牌区右侧）
	auto undoButton = MenuItemLabel::create(
		Label::createWithSystemFont("回退", "Arial", 48),
		[this](Ref* sender) {
			if (GAME->canUndo()) {
				undoWithAnimation();
			}
		}
	);
	undoButton->setPosition(Vec2(900, 312)); // 下方紫色区域右侧
	auto menu = Menu::create(undoButton, nullptr);
	menu->setPosition(Vec2::ZERO);
	addChild(menu);

	refreshUI();
	return true;
}

void GameScene::refreshUI()
{
	_topNode->removeAllChildren();
	_handNode->removeAllChildren();

	// 上方6张牌，分成两列，每列3张
	auto& topCards = GAME->getTopCards();
	CCLOG("Top cards count: %d", topCards.size());
	float columnOffset = 200;  // 两列之间的距离
	float cardOffsetX = 70;    // 每张牌的水平偏移
	float cardOffsetY = -50;   // 每张牌的垂直偏移（形成堆叠效果）
	float scale = 0.7f;        // 上方牌的缩放比例

	// 左侧列（3张牌）
	for (int i = 0; i < 3; i++) {
		if (i < topCards.size()) {
			auto c = topCards.at(i);
			auto s = CardSprite::create(c);
			s->setPosition(Vec2(-columnOffset + i * cardOffsetX, i * cardOffsetY));
			s->setScale(scale);
			_topNode->addChild(s);

			// 点击事件
			auto touch = EventListenerTouchOneByOne::create();
			touch->setSwallowTouches(true); // 确保触摸事件被当前节点处理后不传递给其他节点
			touch->onTouchBegan = [=](Touch* t, Event* e) {
				auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
				auto box = s->getBoundingBox();
				if (box.containsPoint(touchPos)) {
					onCardClick(s);
					return true;
				}
				return false;
				};
			_eventDispatcher->removeEventListenersForTarget(s);
			_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
		}
	}

	// 右侧列（3张牌）
	for (int i = 3; i < 6; i++) {
		if (i < topCards.size()) {
			auto c = topCards.at(i);
			auto s = CardSprite::create(c);
			s->setPosition(Vec2(columnOffset + (i - 3) * cardOffsetX, (i - 3) * cardOffsetY));
			s->setScale(scale);
			_topNode->addChild(s);

			// 点击事件
			auto touch = EventListenerTouchOneByOne::create();
			touch->setSwallowTouches(true); // 确保触摸事件被当前节点处理后不传递给其他节点
			touch->onTouchBegan = [=](Touch* t, Event* e) {
				auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
				auto box = s->getBoundingBox();
				if (box.containsPoint(touchPos)) {
					onCardClick(s);
					return true;
				}
				return false;
				};
			_eventDispatcher->removeEventListenersForTarget(s);
			_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
		}
	}

	// 下方3张手牌
	auto& handCards = GAME->getPlayerCards();
	GAME->setNewBottomCard(handCards.back());
	// 阶梯堆叠错落布局（和参考图下方紫色手牌完全一致）
	float startX = -120;
	float offsetX = 100;   // 每张右移
	float offsetY = -20;  // 每张下移，形成堆叠效果

	for (int i = 0; i < handCards.size(); i++) {
		auto c = handCards.at(i);
		auto s = CardSprite::create(c);
		s->setPosition(Vec2(startX + i * offsetX, i * offsetY));
		s->setScale(0.8f);
		_handNode->addChild(s);

		// 点击事件
		auto touch = EventListenerTouchOneByOne::create();
		touch->setSwallowTouches(true); // 确保触摸事件被当前节点处理后不传递给其他节点
		touch->onTouchBegan = [=](Touch* t, Event* e) {
			auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
			auto box = s->getBoundingBox();
			if (box.containsPoint(touchPos)) {
				onCardClick(s);
				return true;
			}
			return false;
			};
		_eventDispatcher->removeEventListenersForTarget(s);
		_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
	}
}

void GameScene::onCardClick(CardSprite* card)
{
	auto data = card->getCardData();

	// 检查卡牌是来自上方还是下方
	auto& topCards = GAME->getTopCards();
	bool isTopCard = false;
	for (auto c : topCards) {
		if (c == data) {
			isTopCard = true;
			break;
		}
	}

	if (isTopCard) {
		// 上方牌：检查与手牌的匹配
		auto& handCards = GAME->getPlayerCards();
		if (!handCards.empty()) {
			auto lastHandCard = GAME->getBottomCard();
			// 检查点数差1
			if (GAME->isMatch(data)) {
				// 保存当前状态到回退栈
				GAME->pushState(topCards, handCards);

				// 保存需要操作的卡牌
				auto topCard = data;
				auto handCardToRemove = lastHandCard;

				// 计算目标位置（最右侧牌的位置）- 相对于_handNode
				float targetX = -120 + (handCards.size() - 1) * 80;
				float targetY = (handCards.size() - 1) * -15;

				// 将目标位置转换为世界坐标
				auto handNodeWorldPos = _handNode->convertToWorldSpace(Vec2(targetX, targetY));
				// 将世界坐标转换为_topNode的本地坐标
				auto topNodeLocalPos = _topNode->convertToNodeSpace(handNodeWorldPos);

				// 创建移动动画
				auto moveTo = MoveTo::create(0.5f, topNodeLocalPos);
				auto scaleTo = ScaleTo::create(0.5f, 0.8f);
				auto spawn = Spawn::create(moveTo, scaleTo, nullptr);
				auto callback = CallFunc::create([this, topCard, handCardToRemove]() {
					// 动画结束后修改游戏逻辑
					// 匹配：移除手牌，将上方牌添加到手牌区末尾
					GAME->removeTopCard(topCard);
					GAME->removePlayerCard(handCardToRemove);
					GAME->getPlayerCards().pushBack(topCard);

					// 更新底牌为匹配的牌
					GAME->setNewBottomCard(topCard);

					if (GAME->isWin()) {
						showWin();
						return;
					}
					_tipLabel->setString("消除成功");
					if (GAME->isWin()) {
						showWin();
						return;
					}
					refreshUI();
					});
				auto sequence = Sequence::create(spawn, callback, nullptr);

				card->runAction(sequence);
			}
			else {
				_tipLabel->setString("不匹配！无法消除");
			}
		}
	}
	else {
		// 检查是否是手牌
		auto& handCards = GAME->getPlayerCards();
		bool isHandCard = false;
		for (auto c : handCards) {
			if (c == data) {
				isHandCard = true;
				break;
			}
		}

		if (isHandCard) {
			// 保存当前状态到回退栈
			GAME->pushState(topCards, handCards);

			// 执行手牌交换操作
			GAME->swapPlayerCardToTop(data);

			// 计算目标位置（最右侧牌的位置）
			float targetX = -120 + (handCards.size() - 1) * 80;
			float targetY = (handCards.size() - 1) * -15;

			// 创建移动动画
			auto moveTo = MoveTo::create(0.5f, Vec2(targetX, targetY));
			auto scaleTo = ScaleTo::create(0.5f, 0.8f);
			auto spawn = Spawn::create(moveTo, scaleTo, nullptr);
			auto callback = CallFunc::create([this]() {
				// 动画结束后刷新UI
				refreshUI();
				});
			auto sequence = Sequence::create(spawn, callback, nullptr);

			card->runAction(sequence);
		}
		else {
			_tipLabel->setString("不匹配！同数字同花色才能消除");
		}
	}
}

void GameScene::showWin()
{
	auto sz = Director::getInstance()->getVisibleSize();
	auto win = Label::createWithSystemFont("恭喜你！胜利了！", "Arial", 48);
	win->setPosition(sz / 2);
	win->setColor(Color3B::YELLOW);
	addChild(win, 999);
	_tipLabel->setString("游戏胜利");
}

void GameScene::undoWithAnimation()
{
	if (!GAME->canUndo()) return;

	// 保存当前卡牌的位置
	std::map<CardData*, Vec2> currentTopCardPositions;
	std::map<CardData*, Vec2> currentHandCardPositions;

	// 保存上方牌的位置
	for (auto child : _topNode->getChildren()) {
		auto cardSprite = dynamic_cast<CardSprite*>(child);
		if (cardSprite) {
			Vec2 worldPos = _topNode->convertToWorldSpace(cardSprite->getPosition());
            currentTopCardPositions[cardSprite->getCardData()] = worldPos;
		}
	}

	// 保存手牌的位置
	for (auto child : _handNode->getChildren()) {
		auto cardSprite = dynamic_cast<CardSprite*>(child);
		if (cardSprite) {
			Vec2 worldPos = _handNode->convertToWorldSpace(cardSprite->getPosition());
            currentHandCardPositions[cardSprite->getCardData()] = worldPos;
		}
	}

	// 执行回退操作
	GAME->undo();

	// 清除当前所有卡牌
	_topNode->removeAllChildren();
	_handNode->removeAllChildren();

	// 重新创建卡牌并添加动画
	auto& topCards = GAME->getTopCards();
	auto& handCards = GAME->getPlayerCards();

	// 上方6张牌，分成两列，每列3张
	float columnOffset = 200;  // 两列之间的距离
	float cardOffsetX = 70;    // 每张牌的水平偏移
	float cardOffsetY = -50;   // 每张牌的垂直偏移（形成堆叠效果）
	float scale = 0.7f;        // 上方牌的缩放比例

	// 左侧列（3张牌）
	for (int i = 0; i < 3; i++) {
		if (i < topCards.size()) {
			auto c = topCards.at(i);
			auto s = CardSprite::create(c);

			// 计算目标位置
			Vec2 targetPos = Vec2(-columnOffset + i * cardOffsetX, i * cardOffsetY);

			// 设置初始位置为原来的位置
			// 设置初始位置为原来的位置
            Vec2 initialPos = targetPos;
			if (currentTopCardPositions.find(c) != currentTopCardPositions.end()) {
				Vec2 worldPos = currentTopCardPositions[c];
                initialPos = _topNode->convertToNodeSpace(worldPos);
			}
			else if (currentHandCardPositions.find(c) != currentHandCardPositions.end()) {
                Vec2 worldPos = currentHandCardPositions[c];
				initialPos = _topNode->convertToNodeSpace(worldPos);// 检查手牌位置
			}

            s->setPosition(initialPos);
			s->setScale(scale);
			_topNode->addChild(s);

			// 创建移动动画
			auto moveTo = MoveTo::create(0.5f, targetPos);
			s->runAction(moveTo);

			// 点击事件
			auto touch = EventListenerTouchOneByOne::create();
			touch->setSwallowTouches(true);
			touch->onTouchBegan = [=](Touch* t, Event* e) {
				auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
				auto box = s->getBoundingBox();
				if (box.containsPoint(touchPos)) {
					onCardClick(s);
					return true;
				}
				return false;
				};
			_eventDispatcher->removeEventListenersForTarget(s);
			_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
		}
	}

	// 右侧列（3张牌）
	for (int i = 3; i < 6; i++) {
		if (i < topCards.size()) {
			auto c = topCards.at(i);
			auto s = CardSprite::create(c);

			// 计算目标位置
			Vec2 targetPos = Vec2(columnOffset + (i - 3) * cardOffsetX, (i - 3) * cardOffsetY);

			// 设置初始位置为原来的位置
			// 设置初始位置为原来的位置
            Vec2 initialPos = targetPos;
			if (currentTopCardPositions.find(c) != currentTopCardPositions.end()) {
				Vec2 worldPos = currentTopCardPositions[c];
                initialPos = _topNode->convertToNodeSpace(worldPos);
			}
			else if (currentHandCardPositions.find(c) != currentHandCardPositions.end()) {
                Vec2 worldPos = currentHandCardPositions[c];
				initialPos = _topNode->convertToNodeSpace(worldPos);  // 检查手牌位置
			}

            s->setPosition(initialPos);
			s->setScale(scale);
			_topNode->addChild(s);

			// 创建移动动画
			auto moveTo = MoveTo::create(0.5f, targetPos);
			s->runAction(moveTo);

			// 点击事件
			auto touch = EventListenerTouchOneByOne::create();
			touch->setSwallowTouches(true);
			touch->onTouchBegan = [=](Touch* t, Event* e) {
				auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
				auto box = s->getBoundingBox();
				if (box.containsPoint(touchPos)) {
					onCardClick(s);
					return true;
				}
				return false;
				};
			_eventDispatcher->removeEventListenersForTarget(s);
			_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
		}
	}

	// 下方3张手牌
	// 阶梯堆叠错落布局
	float startX = -120;
	float offsetX = 100;   // 每张右移
	float offsetY = -20;  // 每张下移，形成堆叠效果

	for (int i = 0; i < handCards.size(); i++) {
		auto c = handCards.at(i);
		auto s = CardSprite::create(c);

		// 计算目标位置
		Vec2 targetPos = Vec2(startX + i * offsetX, i * offsetY);

		// 设置初始位置为原来的位置
		// 设置初始位置为原来的位置
        Vec2 initialPos = targetPos;
		if (currentHandCardPositions.find(c) != currentHandCardPositions.end()) {
                Vec2 worldPos = currentHandCardPositions[c];
				initialPos = _handNode->convertToNodeSpace(worldPos);// 检查手牌位置
		}
		else if (currentTopCardPositions.find(c) != currentTopCardPositions.end()) {
                Vec2 worldPos = currentTopCardPositions[c];
                initialPos = _handNode->convertToNodeSpace(worldPos);// 检查上方牌位置
		}

        s->setPosition(initialPos);
		s->setScale(0.8f);
		_handNode->addChild(s);

		// 创建移动动画
		auto moveTo = MoveTo::create(0.5f, targetPos);
		s->runAction(moveTo);

		// 点击事件
		auto touch = EventListenerTouchOneByOne::create();
		touch->setSwallowTouches(true);
		touch->onTouchBegan = [=](Touch* t, Event* e) {
			auto touchPos = s->getParent()->convertTouchToNodeSpace(t);
			auto box = s->getBoundingBox();
			if (box.containsPoint(touchPos)) {
				onCardClick(s);
				return true;
			}
			return false;
			};
		_eventDispatcher->removeEventListenersForTarget(s);
		_eventDispatcher->addEventListenerWithSceneGraphPriority(touch, s);
	}
}
