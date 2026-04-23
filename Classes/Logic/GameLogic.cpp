#include "GameLogic.h"
#include <ctime>

GameLogic* GameLogic::_inst = nullptr;

GameLogic* GameLogic::getInstance() {
    if (!_inst) _inst = new GameLogic();
    return _inst;
}

GameLogic::GameLogic() {
    // 设置随机数种子
    srand(static_cast<unsigned int>(time(nullptr)));
    initGame();
}

void GameLogic::initGame()
{
    _allCards.clear();
    _playerCards.clear();
    _topCards.clear();

    for (int s = 0; s < 4; s++) {
        for (int r = 1; r <= 13; r++) {
            auto c = CardData::create((CardSuit)s, (CardRank)r);
            _allCards.pushBack(c);
        }
    }

    shuffle();

    _bottomCard = _allCards.back();
    _allCards.erase(_allCards.size() - 1);

    // 生成6张上方牌
    for (int i = 0; i < 6; i++) {
        auto c = _allCards.back();
        _allCards.erase(_allCards.size() - 1);
        _topCards.pushBack(c);
    }

    // 生成3张下方牌
    for (int i = 0; i < 3; i++) {
        auto c = _allCards.back();
        _allCards.erase(_allCards.size() - 1);
        _playerCards.pushBack(c);
    }
}

void GameLogic::shuffle() {
    std::random_shuffle(_allCards.begin(), _allCards.end());
}

void GameLogic::removePlayerCard(CardData* c) {
    _playerCards.eraseObject(c);
}

void GameLogic::removeTopCard(CardData* c) {
    _topCards.eraseObject(c);
}

void GameLogic::swapPlayerCardToTop(CardData* c) {
    if (!c) return;
    
    // 找到卡牌在向量中的位置
    for (int i = 0; i < _playerCards.size(); i++) {
        if (_playerCards.at(i) == c) {
            // 移除卡牌
            _playerCards.erase(i);
            // 添加到末尾（最右侧）
            _playerCards.pushBack(c);
            break;
        }
    }
}

bool GameLogic::isMatch(CardData* playerCard) {
    if (!playerCard || !_bottomCard) return false;
    int rankDiff = static_cast<int>(playerCard->getRank()) - static_cast<int>(_bottomCard->getRank());
    bool sameRank = abs(rankDiff) == 1;
    return sameRank;
}

bool GameLogic::isWin() {
    return _topCards.empty();
}

// 保存当前游戏状态到回退栈
void GameLogic::pushState(const Vector<CardData*>& topPositions,
                          const Vector<CardData*>& handPositions) {
    GameState state;
    state.bottomCard = _bottomCard; 
    
    // 复制手牌
    for (auto card : _playerCards) {
        state.playerCards.pushBack(card);
    }
    
    // 复制上方牌
    for (auto card : _topCards) {
        state.topCards.pushBack(card);
    }
    
    // 复制位置信息
    state.topCardPositions = topPositions;
    state.playerCardPositions = handPositions;
        
    _undoStack.push_back(state);
}

// 检查是否可以回退
bool GameLogic::canUndo() {
    return !_undoStack.empty();
}

// 回退到上一个游戏状态
void GameLogic::undo() {
    if (!canUndo()) return;
    
    GameState state = _undoStack.back();
    _undoStack.pop_back();
    
    _bottomCard = state.bottomCard;
    
    // 恢复手牌
    _playerCards.clear();
    for (auto card : state.playerCards) {
        _playerCards.pushBack(card);
    }
    
    // 恢复上方牌
    _topCards.clear();
    for (auto card : state.topCards) {
        _topCards.pushBack(card);
    }
}