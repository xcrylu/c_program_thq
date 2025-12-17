#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

// 游戏常量
#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20
#define ENEMY_SPEED 300
#define BULLET_SPEED 100
#define ENEMY_SPAWN 1500
#define BUFFER_SIZE (SCREEN_HEIGHT + 4) * (SCREEN_WIDTH + 3)  // 缓冲区大小

// 结构体定义
typedef struct { int x, y; } Player;
typedef struct { int x, y, active; } Bullet;
typedef struct { int x, y, active; } Enemy;

// 全局变量
Player player;
Bullet bullets[10];
Enemy enemies[5];
int score = 0;
int gameOver = 0;
clock_t lastEnemySpawn = 0, lastEnemyMove = 0, lastBulletMove = 0;
char buffer[BUFFER_SIZE];  // 双缓冲缓冲区

// 隐藏控制台光标（减少闪烁）
void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo = { 1, 0 };  // 第二个参数为0表示隐藏
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

// 定位光标到指定位置（避免全屏刷新）
void setCursorPosition(int x, int y) {
    COORD coord = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 初始化游戏
void initGame() {
    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT - 1;
    for (int i = 0; i < 10; i++) bullets[i].active = 0;
    for (int i = 0; i < 5; i++) enemies[i].active = 0;
    srand(time(NULL));
    hideCursor();  // 隐藏光标
}

// 向缓冲区写入内容
void writeBuffer(int x, int y, char c) {
    if (x >= 0 && x < SCREEN_WIDTH + 2 && y >= 0 && y < SCREEN_HEIGHT + 2) {
        buffer[y * (SCREEN_WIDTH + 2) + x] = c;
    }
}

// 清空缓冲区
void clearBuffer() {
    for (int y = 0; y < SCREEN_HEIGHT + 2; y++) {
        for (int x = 0; x < SCREEN_WIDTH + 2; x++) {
            buffer[y * (SCREEN_WIDTH + 2) + x] = ' ';
        }
    }
}

// 绘制游戏到缓冲区
void drawToBuffer() {
    clearBuffer();  // 清空缓冲区

    // 绘制边框
    for (int x = 0; x < SCREEN_WIDTH + 2; x++) {
        writeBuffer(x, 0, '-');                  // 上边框
        writeBuffer(x, SCREEN_HEIGHT + 1, '-');  // 下边框
    }
    for (int y = 0; y < SCREEN_HEIGHT + 2; y++) {
        writeBuffer(0, y, '|');                  // 左边框
        writeBuffer(SCREEN_WIDTH + 1, y, '|');   // 右边框
    }

    // 绘制玩家
    writeBuffer(player.x + 1, player.y + 1, '^');  // +1是因为边框占了1格

    // 绘制子弹
    for (int i = 0; i < 10; i++) {
        if (bullets[i].active) {
            writeBuffer(bullets[i].x + 1, bullets[i].y + 1, '|');
        }
    }

    // 绘制敌人
    for (int i = 0; i < 5; i++) {
        if (enemies[i].active) {
            writeBuffer(enemies[i].x + 1, enemies[i].y + 1, 'O');
        }
    }
}

// 将缓冲区内容输出到屏幕（双缓冲核心）
void flushBuffer() {
    setCursorPosition(0, 0);  // 光标定位到左上角
    for (int y = 0; y < SCREEN_HEIGHT + 2; y++) {
        for (int x = 0; x < SCREEN_WIDTH + 2; x++) {
            putchar(buffer[y * (SCREEN_WIDTH + 2) + x]);
        }
        putchar('\n');
    }
    // 输出分数（在边框下方，不占用游戏区）
    printf("得分: %d | 操作: 左右箭头移动, 空格发射, ESC退出\n", score);
    if (gameOver) {
        printf("游戏结束! 最终得分: %d\n", score);
    }
}

// 处理输入
void handleInput() {
    if (_kbhit()) {
        int key = _getch();
        switch (key) {
        case 75:  // 左箭头
            if (player.x > 0) player.x--;
            break;
        case 77:  // 右箭头
            if (player.x < SCREEN_WIDTH - 1) player.x++;
            break;
        case 32:  // 空格发射
            for (int i = 0; i < 10; i++) {
                if (!bullets[i].active) {
                    bullets[i].x = player.x;
                    bullets[i].y = player.y - 1;
                    bullets[i].active = 1;
                    break;
                }
            }
            break;
        case 27:  // ESC退出
            gameOver = 1;
            break;
        }
    }
}

// 更新子弹
void updateBullets() {
    clock_t now = clock();
    if (now - lastBulletMove < BULLET_SPEED) return;
    lastBulletMove = now;

    for (int i = 0; i < 10; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) bullets[i].active = 0;
        }
    }
}

// 生成敌人
void spawnEnemy() {
    clock_t now = clock();
    if (now - lastEnemySpawn < ENEMY_SPAWN) return;
    lastEnemySpawn = now;

    for (int i = 0; i < 5; i++) {
        if (!enemies[i].active) {
            enemies[i].x = rand() % SCREEN_WIDTH;
            enemies[i].y = 0;
            enemies[i].active = 1;
            break;
        }
    }
}

// 更新敌人
void updateEnemies() {
    clock_t now = clock();
    if (now - lastEnemyMove < ENEMY_SPEED) return;
    lastEnemyMove = now;

    for (int i = 0; i < 5; i++) {
        if (enemies[i].active) {
            enemies[i].y++;
            if (enemies[i].y >= SCREEN_HEIGHT) {
                enemies[i].active = 0;
                gameOver = 1;
            }
        }
    }
}

// 碰撞检测
void checkCollisions() {
    for (int i = 0; i < 10; i++) {
        if (bullets[i].active) {
            for (int j = 0; j < 5; j++) {
                if (enemies[j].active && bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                    bullets[i].active = 0;
                    enemies[j].active = 0;
                    score += 10;
                    break;
                }
            }
        }
    }
}

// 主游戏循环
void gameLoop() {
    while (!gameOver) {
        drawToBuffer();    // 先绘制到内存缓冲区
        flushBuffer();     // 一次性输出到屏幕（无闪烁）
        handleInput();
        spawnEnemy();
        updateBullets();
        updateEnemies();
        checkCollisions();
        Sleep(30);  // 控制帧率，避免CPU占用过高
    }
    drawToBuffer();
    flushBuffer();
    printf("按任意键退出...");
    _getch();
}

int main() {
    initGame();
    printf("简单控制台射击游戏（无闪烁版）\n");
    printf("操作说明: 左右箭头移动炮台, 空格发射子弹, ESC退出\n");
    printf("击中敌人得分, 敌人到达底部游戏结束\n");
    printf("按任意键开始游戏...");
    _getch();
    setCursorPosition(0, 0);  // 覆盖开始提示
    gameLoop();
    return 0;
}
