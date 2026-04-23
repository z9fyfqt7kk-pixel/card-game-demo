# 纸牌游戏 Demo 程序设计文档


## 1. 项目概述

### 1.1 项目背景
本项目是一个基于 Cocos2d-x 3.17 引擎开发的纸牌游戏 Demo，实现了卡牌匹配、交换和回退等核心功能，旨在展示游戏开发中的基础架构设计和交互逻辑。

### 1.2 核心功能
- 随机发牌：上方随机生成 6 张牌，下方随机生成 3 张牌
- 手牌交换：点击手牌区卡牌，该牌会移动到最右侧成为新的顶部牌
- 卡牌匹配：上方牌与手牌区末尾牌点数差 1 即匹配，匹配后上方牌移动到手牌区
- 回退功能：支持撤销操作，卡牌会平滑移动回原位置


## 2. 系统架构

### 2.1 技术栈
- **游戏引擎**：Cocos2d-x 3.17
- **开发语言**：C++
- **构建工具**：Visual Studio 2022


### 2.2 分层设计
采用经典的三层架构，实现视图、逻辑和数据的分离：

| 层级     | 职责                     | 核心类               | 说明                                   |
|---------|--------------------------|---------------------|----------------------------------------|
| 数据层   | 存储卡牌核心数据          | `CardData`          | 封装卡牌的花色、点数等基础数据         |
| 逻辑层   | 实现游戏核心逻辑          | `GameLogic`         | 处理卡牌生成、匹配判断、状态管理       |
| 视图层   | 负责界面渲染和用户交互    | `GameScene`         | 处理卡牌显示、动画效果、触摸事件       |


## 3. 核心模块设计

### 3.1 数据层：CardData
- **职责**：存储卡牌的基础数据
- **核心属性**：
  - `Suit`：卡牌花色（如红桃、黑桃等）
  - `Rank`：卡牌点数（如 A、2-10、J、Q、K）
- **核心方法**：
  - `getSuit()`：获取花色
  - `getRank()`：获取点数


### 3.2 逻辑层：GameLogic
- **职责**：实现游戏的核心逻辑
- **核心属性**：
  - `_bottomCard`：底牌（手牌区末尾的牌）
  - `_playerCards`：玩家手牌
  - `_topCards`：上方桌面牌
  - `_undoStack`：回退栈，存储游戏状态
- **核心方法**：
  - `generateCards()`：随机生成卡牌
  - `isMatch()`：判断卡牌是否匹配（点数差 1）
  - `swapPlayerCardToTop()`：将手牌交换到顶部
  - `pushState()`：保存游戏状态到回退栈
  - `undo()`：执行回退操作
  - `canUndo()`：检查是否可以回退


### 3.3 视图层：GameScene
- **职责**：负责界面渲染和用户交互
- **核心属性**：
  - `_topNode`：上方牌容器
  - `_handNode`：手牌容器
  - `_tipLabel`：提示信息标签
- **核心方法**：
  - `refreshUI()`：刷新界面，重新布局卡牌
  - `onCardClick()`：处理卡牌点击事件
  - `undoWithAnimation()`：执行带动画的回退操作
  - `showWin()`：显示胜利信息


## 4. 核心功能实现

### 4.1 随机发牌
1. **实现逻辑**：
   - 使用 `srand(time(nullptr))` 设置随机数种子
   - 通过 `std::random_shuffle` 对卡牌数组进行洗牌
   - 从洗好的牌堆中抽取 6 张作为上方牌，3 张作为手牌

2. **关键代码**：
   ```cpp
   void GameLogic::generateCards() {
       // 生成所有卡牌
       Vector<CardData*> allCards;
       // ... 生成卡牌逻辑 ...
       
       // 洗牌
       std::random_shuffle(allCards.begin(), allCards.end());
       
       // 分配卡牌
       for (int i = 0; i < 6; i++) {
           _topCards.pushBack(allCards.at(i));
       }
       for (int i = 6; i < 9; i++) {
           _playerCards.pushBack(allCards.at(i));
       }
       
       // 设置底牌
       _bottomCard = _playerCards.back();
   }
   ```


### 4.2 手牌交换
1. **实现逻辑**：
   - 点击手牌区卡牌时，将该卡牌移动到最右侧
   - 调整手牌顺序，使点击的卡牌成为新的顶部牌
   - 添加移动动画，增强视觉效果

2. **关键代码**：
   ```cpp
   void GameScene::onCardClick(CardSprite* card) {
       // ... 检查是否是手牌 ...
       if (isHandCard) {
           // 保存当前状态到回退栈
           GAME->pushState();
           
           // 执行手牌交换操作
           GAME->swapPlayerCardToTop(data);
           
           // 计算目标位置并创建动画
           // ... 动画逻辑 ...
       }
   }
   ```


### 4.3 卡牌匹配
1. **实现逻辑**：
   - 点击上方牌时，检查与手牌区末尾牌的点数差
   - 如果点数差为 1，则匹配成功
   - 匹配后，上方牌移动到手牌区，替换原手牌
   - 添加移动动画，增强视觉效果

2. **关键代码**：
   ```cpp
   bool GameLogic::isMatch(CardData* playerCard) {
       int rankDiff = static_cast<int>(playerCard->getRank()) - static_cast<int>(_bottomCard->getRank());
       bool sameRank = abs(rankDiff) == 1;
       return sameRank;
   }
   ```


### 4.4 回退功能
1. **实现逻辑**：
   - 每次修改游戏状态前，保存当前状态到回退栈
   - 点击回退按钮时，从回退栈中弹出最近的状态
   - 恢复游戏状态，并添加平滑的动画效果

2. **关键代码**：
   ```cpp
   void GameLogic::pushState() {
       GameState state;
       state.bottomCard = _bottomCard;
       for (auto card : _playerCards) state.playerCards.pushBack(card);
       for (auto card : _topCards) state.topCards.pushBack(card);
       _undoStack.push_back(state);
   }

   void GameScene::undoWithAnimation() {
       // 保存当前卡牌位置
       // 执行回退操作
       // 重新创建卡牌并添加动画
       // ... 动画逻辑 ...
   }
   ```


## 5. 界面设计

### 5.1 布局结构
- **上方区域**：棕色背景，分为左右两列，每列 3 张牌，形成堆叠效果
- **下方区域**：紫色背景，显示 3 张手牌，采用阶梯式布局
- **回退按钮**：位于下方区域右侧，点击可执行回退操作
- **提示信息**：位于顶部，显示游戏状态和操作提示


### 5.2 动画效果
- **手牌交换**：点击手牌时，卡牌平滑移动到最右侧
- **匹配消除**：上方牌移动到手牌区，原手牌消失
- **回退操作**：卡牌从当前位置平滑移动回原位置


## 6. 项目结构

```
interviewpj/
├── Classes/
│   ├── UI/
│   │   ├── GameScene.h     # 游戏场景头文件
│   │   ├── GameScene.cpp   # 游戏场景实现
│   │   ├── CardSprite.h    # 卡牌精灵头文件
│   │   └── CardSprite.cpp  # 卡牌精灵实现
│   ├── Logic/
│   │   ├── GameLogic.h     # 游戏逻辑头文件
│   │   └── GameLogic.cpp   # 游戏逻辑实现
│   └── Data/
│       ├── CardData.h      # 卡牌数据头文件
│       └── CardData.cpp    # 卡牌数据实现
├── proj.win32/             # Windows 项目文件
└── Resources/              # 资源文件
```


## 7. 技术亮点

1. **分层架构**：清晰的三层架构设计，实现了视图、逻辑和数据的分离
2. **状态管理**：使用栈结构实现回退功能，支持多级撤销
3. **动画效果**：流畅的卡牌移动动画，提升用户体验
4. **事件处理**：精确的触摸事件处理，支持卡牌点击和交互
5. **随机算法**：使用 `std::random_shuffle` 实现公平的随机发牌


## 8. 运行环境

- **操作系统**：Windows 10/11
- **开发工具**：Visual Studio 2022
- **游戏引擎**：Cocos2d-x 3.17
- **分辨率**：1080x2080（固定）


## 9. 总结

本纸牌游戏 Demo 实现了核心的卡牌匹配和回退功能，采用了清晰的分层架构设计，代码结构合理，功能完整。通过 Cocos2d-x 引擎的强大功能，实现了流畅的动画效果和良好的用户体验。项目代码可扩展性强，可在此基础上进一步添加新功能，如计分系统、难度等级、音效等。