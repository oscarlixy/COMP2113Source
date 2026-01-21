# Phase 6: Group Project

## 学习目标
将所学知识应用于实际项目，学会团队协作，完成一个完整的C语言项目。

---

## 项目概述

### 项目类型
根据往年资料，Group Project通常是**游戏开发**，使用C++实现。

### 参考项目
课程目录中有两个满分项目版本：
- `ENGG1340_GroupProject/sgniteerG Ver/`
- `ENGG1340_GroupProject/Shark Ver/`

---

## 主题1: 项目规划

### 1.1 需求分析

```
1. 确定项目主题（和团队讨论）
2. 分析功能需求
3. 确定技术路线
4. 制定时间表
```

### 1.2 功能分解

```c
// 例如：一个简单的文字游戏
main.c           // 主程序入口
game_logic.c     // 游戏逻辑
player.c         // 玩家管理
map.c            // 地图系统
ui.c             // 用户界面
save_load.c      // 存档系统
```

### 1.3 模块划分

| 模块 | 文件 | 功能 |
|------|------|------|
| 主控 | main.c | 程序入口，主循环 |
| 数据 | player.h/c | 玩家数据结构 |
| 逻辑 | game.h/c | 游戏核心逻辑 |
| 界面 | ui.h/c | 显示与交互 |
| 存档 | save.h/c | 文件读写 |
| 工具 | utils.h/c | 通用函数 |

---

## 主题2: 从C到C++

### 2.1 C++新特性

```cpp
// 1. 输入输出
#include <iostream>
using namespace std;

int main() {
    int age;
    cin >> age;           // 输入
    cout << "Age: " << age << endl;  // 输出
    return 0;
}

// 2. bool类型
bool flag = true;
if (flag) {
    // ...
}

// 3. 引用
void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// 调用时不需要&
int x = 5, y = 10;
swap(x, y);  // x和y真的交换了！

// 4. string类
#include <string>
string name = "Oscar";
string greeting = "Hello, " + name;
cout << greeting.length() << endl;

// 5. new/delete代替malloc/free
int *p = new int(42);
delete p;

int *arr = new int[100];
delete[] arr;

// 6. 简单的类（面向对象）
class Player {
private:
    string name;
    int health;

public:
    Player(string n, int h) {
        name = n;
        health = h;
    }

    void attack() {
        cout << name << " attacks!" << endl;
    }

    int getHealth() {
        return health;
    }
};
```

### 2.2 项目中的C++

```cpp
// player.h
#ifndef PLAYER_H
#define PLAYER_H

#include <string>
using namespace std;

class Player {
private:
    string name;
    int health;
    int maxHealth;

public:
    Player(string n, int h);
    void takeDamage(int damage);
    void heal(int amount);
    bool isAlive();
    string getName();
    int getHealth();
};

#endif
```

---

## 主题3: 开发流程

### 3.1 版本控制（Git）

```bash
# 初始化仓库
git init

# 添加文件
git add .
git commit -m "Initial commit"

# 创建开发分支
git checkout -b dev

# 合并到主分支
git checkout master
git merge dev

# 处理冲突（如果有）
# 解决冲突后
git add .
git commit -m "Merge dev into master"
```

### 3.2 代码组织

```
project/
├── src/              # 源代码
│   ├── main.cpp
│   ├── player.cpp
│   └── game.cpp
├── include/          # 头文件
│   ├── player.h
│   └── game.h
├── data/             # 数据文件
│   └── save.txt
├── Makefile
└── README.md
```

### 3.3 Makefile示例

```makefile
CXX = g++
CXXFLAGS = -Wall -std=c++11

TARGET = game

SRCDIR = src
INCDIR = include
OBJDIR = obj

SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
INCLUDES = -I$(INCDIR)

$(TARGET): $(OBJECTS)
    $(CXX) $(OBJECTS) -o $(TARGET)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
    mkdir -p $(OBJDIR)
    $(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
    rm -f $(OBJDIR)/*.o $(TARGET)

run: $(TARGET)
    ./$(TARGET)
```

---

## 主题4: 团队协作

### 4.1 任务分配

```
成员A: 游戏逻辑 + 地图系统
成员B: 玩家系统 + 战斗系统
成员C: UI界面 + 存档系统
成员D: 测试 + 文档
```

### 4.2 接口约定

```cpp
// 统一的接口规范，方便对接

// player.h - 所有成员都要用这个接口
class Player {
public:
    void attack(Player &target);  // 攻击
    void takeDamage(int dmg);     // 受伤
    bool isAlive();               // 是否存活
    // ...
};

// 遵循接口，具体实现可以不同
```

### 4.3 代码规范

```cpp
// 1. 命名规范
class PlayerManager {          // 类名：大驼峰
private:
    int playerCount;           // 变量：小驼峰
    string fileName;

public:
    void addPlayer();          // 函数：小驼峰
    int getPlayerCount();      // getter: getXxx
};

// 2. 注释规范
/**
 * @brief 玩家受到伤害
 * @param damage 伤害值
 * @return 实际受到的伤害
 */
int Player::takeDamage(int damage) {
    // 实现...
}

// 3. 文件头注释
/*
 * player.cpp
 * Description: 玩家类实现
 * Author: Oscar
 * Date: 2026-01-21
 */
```

---

## 主题5: 测试与调试

### 5.1 单元测试

```cpp
// test_player.cpp
#include <cassert>
#include "player.h"

void test_player() {
    Player p("Test", 100);

    // 测试初始值
    assert(p.getHealth() == 100);
    assert(p.isAlive() == true);

    // 测试受伤
    p.takeDamage(30);
    assert(p.getHealth() == 70);

    // 测试死亡
    p.takeDamage(100);
    assert(p.isAlive() == false);

    cout << "All tests passed!" << endl;
}

int main() {
    test_player();
    return 0;
}
```

### 5.2 调试技巧

```cpp
// 1. 调试输出
#define DEBUG 1

#if DEBUG
    #define DBG_PRINT(x) cout << "[DEBUG] " << x << endl
#else
    #define DBG_PRINT(x)
#endif

// 2. 断言
#include <cassert>
assert(health >= 0 && "Health cannot be negative!");

// 3. 使用GDB调试C++
g++ -g game.cpp -o game
gdb ./game
```

---

## 主题6: 项目示例

### 6.1 简单游戏框架

```cpp
// main.cpp
#include <iostream>
#include "game.h"
#include "player.h"

using namespace std;

int main() {
    cout << "=== Welcome to the Game ===" << endl;

    // 创建游戏
    Game game;

    // 游戏主循环
    while (game.isRunning()) {
        game.displayMenu();
        game.processInput();
        game.update();
    }

    cout << "Thanks for playing!" << endl;
    return 0;
}
```

```cpp
// game.h
#ifndef GAME_H
#define GAME_H

class Game {
private:
    bool running;

public:
    Game();
    void displayMenu();
    void processInput();
    void update();
    bool isRunning();
};

#endif
```

```cpp
// game.cpp
#include "game.h"
#include <iostream>
using namespace std;

Game::Game() {
    running = true;
}

void Game::displayMenu() {
    cout << "\n===== Menu =====" << endl;
    cout << "1. New Game" << endl;
    cout << "2. Load Game" << endl;
    cout << "3. Quit" << endl;
    cout << "Choice: ";
}

void Game::processInput() {
    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "Starting new game..." << endl;
            break;
        case 2:
            cout << "Loading game..." << endl;
            break;
        case 3:
            running = false;
            break;
        default:
            cout << "Invalid choice!" << endl;
    }
}

void Game::update() {
    // 游戏逻辑更新
}

bool Game::isRunning() {
    return running;
}
```

---

## 主题7: 项目检查清单

### 开发阶段

- [ ] 需求分析完成
- [ ] 功能模块划分完成
- [ ] 接口定义完成
- [ ] 每个成员分配任务
- [ ] 版本控制设置完成

### 实现阶段

- [ ] 核心功能实现
- [ ] 各模块独立测试
- [ ] 模块集成
- [ ] 整体测试
- [ ] Bug修复

### 完成阶段

- [ ] 代码注释完整
- [ ] README文档
- [ ] 用户手册
- [ ] 演示准备

---

## 学习检查清单

完成Phase 6前，确保你能：
- [ ] 理解C++基础语法
- [ ] 会使用类和对象
- [ ] 掌握string容器
- [ ] 会使用new/delete
- [ ] 掌握Git基础
- [ ] 能独立编写模块
- [ ] 能与他人代码集成
- [ ] 完成Group Project

## 下一步
完成Phase 6后，进入Phase 7：考试准备。
