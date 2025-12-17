
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

// 游戏常量
#define SCREEN_WIDTH 80    // 屏幕宽度
#define SCREEN_HEIGHT 25   // 屏幕高度
#define PADDLE_HEIGHT 5    // 球拍高度
#define PADDLE_WIDTH 1     // 球拍宽度
#define BALL_SIZE 1        // 球大小
#define SPEED 50           // 游戏速度（毫秒，值越小越快）
#define WIN_SCORE 5        // 获胜分数

// 结构体定义
typedef struct {
    int x, y;               // 位置
    int height;             // 高度
    int speed;              // 移动速度
} Paddle;

typedef struct {
    int x, y;               // 位置
    int dx, dy;             // 移动方向（速度）
} Ball;

// 全局变量
Paddle leftPaddle, rightPaddle;
Ball ball;
int leftScore = 0, rightScore = 0;
int gameRunning = 1;

// 隐藏控制台光标
void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo = { 1, 0 };
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

// 设置光标位置
void setCursorPos(int x, int y) {
    COORD coord = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 初始化游戏
void initGame() {
    // 初始化左球拍（W/S控制）
    leftPaddle.x = 2;
    leftPaddle.y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    leftPaddle.height = PADDLE_HEIGHT;
    leftPaddle.speed = 1;

    // 初始化右球拍（上下箭头控制）
    rightPaddle.x = SCREEN_WIDTH - 3;
    rightPaddle.y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    rightPaddle.height = PADDLE_HEIGHT;
    rightPaddle.speed = 1;

    // 初始化球（随机方向）
    void resetBall();
    resetBall();
    srand(time(NULL));
    hideCursor();
}

// 重置球的位置和方向
void resetBall() {
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    // 随机初始方向（左右、上下）
    ball.dx = (rand() % 2 == 0) ? 1 : -1;
    ball.dy = (rand() % 2 == 0) ? 1 : -1;
}

// 绘制游戏元素
void drawGame() {
    setCursorPos(0, 0);  // 回到屏幕左上角覆盖旧画面

    // 绘制上下边界
    for (int x = 0; x < SCREEN_WIDTH; x++) {
        printf("-");
    }
    printf("\n");

    // 绘制游戏区域
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            int drawn = 0;

            // 绘制左球拍
            if (x == leftPaddle.x && y >= leftPaddle.y && y < leftPaddle.y + leftPaddle.height) {
                printf("|");
                drawn = 1;
            }

            // 绘制右球拍
            if (!drawn && x == rightPaddle.x && y >= rightPaddle.y && y < rightPaddle.y + rightPaddle.height) {
                printf("|");
                drawn = 1;
            }

            // 绘制球
            if (!drawn && x == ball.x && y == ball.y) {
                printf("O");
                drawn = 1;
            }

            // 空白区域
            if (!drawn) {
                printf(" ");
            }
        }
        printf("\n");
    }

    // 绘制下边界
    for (int x = 0; x < SCREEN_WIDTH; x++) {
        printf("-");
    }
    printf("\n");

    // 显示分数和操作说明
    printf("左方分数: %d | 右方分数: %d | 操作: 左(W/S) 右(↑/↓) | ESC退出\n", leftScore, rightScore);
    if (!gameRunning) {
        printf("游戏结束! %s获胜!\n", (leftScore >= WIN_SCORE) ? "左方" : "右方");
    }
}

// 处理用户输入


//// 更新游戏状态（球移动、碰撞检测）
//void updateGame() {
//    // 移动球
//    ball.x += ball.dx;
//    ball.y += ball.dy;
//
//    // 球碰到上下边界反弹（y方向反转）
//    if (ball.y <= 0 || ball.y >= SCREEN_HEIGHT - 1) {
//        ball.dy *= -1;
//    }
//
//    // 球碰到左球拍反弹（x方向反转）
//    if (ball.x == leftPaddle.x + 1 &&
//        ball.y >= leftPaddle.y &&
//        ball.y < leftPaddle.y + leftPaddle.height) {
//        ball.dx *= -1;
//    }
//
//    // 球碰到右球拍反弹（x方向反转）
//    if (ball.x == rightPaddle.x - 1 &&
//        ball.y >= rightPaddle.y &&
//        ball.y < rightPaddle.y + rightPaddle.height) {
//        ball.dx *= -1;
//    }
//
//    // 球超出左边界：右方得分
//    if (ball.x < 0) {
//        rightScore++;
//        resetBall();
//    }
//
//    // 球超出右边界：左方得分
//    if (ball.x >= SCREEN_WIDTH) {
//        leftScore++;
//        resetBall();
//    }
//
//    // 检查是否有人获胜
//    if (leftScore >= WIN_SCORE || rightScore >= WIN_SCORE) {
//        gameRunning = 0;
//    }
//}

// 主游戏循环
// 修改游戏循环
void gameLoop() {
    void handleInput();
    void updateGame();
    clock_t lastUpdate = clock();
    while (gameRunning) {
        // 控制游戏更新频率（独立于输入处理）
        if (clock() - lastUpdate >= 10) {  // 每10ms更新一次游戏状态
            updateGame();
            lastUpdate = clock();
        }

        // 立即处理键盘输入（不等待游戏更新）
        handleInput();

        // 双缓冲优化：先绘制到内存，再一次性输出
        static char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
        memset(screen, ' ', sizeof(screen));

        // 绘制游戏元素到内存缓冲区
        for (int y = 0; y < PADDLE_HEIGHT; y++) {
            screen[leftPaddle.y + y][leftPaddle.x] = '|';
            screen[rightPaddle.y + y][rightPaddle.x] = '|';
        }
        screen[ball.y][ball.x] = 'O';

        // 一次性刷新屏幕（减少闪烁和延迟）
        setCursorPos(0, 0);
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            for (int x = 0; x < SCREEN_WIDTH; x++) {
                putchar(screen[y][x]);
            }
            putchar('\n');
        }

        // 显示分数和操作提示（非关键信息，可低频更新）
        if ((clock() - lastUpdate) % 100 == 0) {  // 每100ms更新一次文字信息
            printf("\x1b[24;0H左方分数: %d | 右方分数: %d | 操作: 左(W/S) 右(↑/↓) | ESC退出",
                leftScore, rightScore);
        }
    }
    // 游戏结束处理...
}

// 修改键盘处理函数（加速响应）
// 处理用户输入
void handleInput() {
    if (_kbhit()) {
        int key = _getch();
        switch (key) {
            // 左球拍控制（W上移，S下移）
        case 'w':
        case 'W':
            if (leftPaddle.y > 0) {
                leftPaddle.y -= leftPaddle.speed;
            }
            break;
        case 's':
        case 'S':
            if (leftPaddle.y + leftPaddle.height < SCREEN_HEIGHT) {
                leftPaddle.y += leftPaddle.speed;
            }
            break;

            // 右球拍控制（上箭头，下箭头）
        case 72:  // 上箭头
            if (rightPaddle.y > 0) {
                rightPaddle.y -= rightPaddle.speed;
            }
            break;
        case 80:  // 下箭头
            if (rightPaddle.y + rightPaddle.height < SCREEN_HEIGHT) {
                rightPaddle.y += rightPaddle.speed;
            }
            break;

            // ESC退出游戏
        case 27:
            gameRunning = 0;
            break;
        }
    }
}

// 更新游戏状态（球移动、碰撞检测）
void updateGame() {
    // 移动球
    ball.x += ball.dx;
    ball.y += ball.dy;

    // 球碰到上下边界反弹（y方向反转）
    if (ball.y <= 0 || ball.y >= SCREEN_HEIGHT - 1) {
        ball.dy *= -1;
    }

    // 球碰到左球拍反弹（x方向反转）
    if (ball.x == leftPaddle.x + 1 &&
        ball.y >= leftPaddle.y &&
        ball.y < leftPaddle.y + leftPaddle.height) {
        ball.dx *= -1;
    }

    // 球碰到右球拍反弹（x方向反转）
    if (ball.x == rightPaddle.x - 1 &&
        ball.y >= rightPaddle.y &&
        ball.y < rightPaddle.y + rightPaddle.height) {
        ball.dx *= -1;
    }

    // 球超出左边界：右方得分
    if (ball.x < 0) {
        rightScore++;
        resetBall();
    }

    // 球超出右边界：左方得分
    if (ball.x >= SCREEN_WIDTH) {
        leftScore++;
        resetBall();
    }

    // 检查是否有人获胜
    if (leftScore >= WIN_SCORE || rightScore >= WIN_SCORE) {
        gameRunning = 0;
    }
}

int main() {
    initGame();
    printf("Pong 游戏\n");
    printf("规则：先得到%d分者获胜\n", WIN_SCORE);
    printf("左方控制：W(上) / S(下)\n");
    printf("右方控制：↑(上) / ↓(下)\n");
    printf("按任意键开始游戏...");
    _getch();
    gameLoop();
    return 0;
}