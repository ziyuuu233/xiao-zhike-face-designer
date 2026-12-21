/*
 * 小纸壳机器人 · 表情数据（由 face-designer 自动生成）
 * 屏幕：ST7735S 160x128 横屏；设计网格 40x32，每格放大 4x4 像素
 * 接入：在 xiao_zhike_phase1.ino 里 #include "faces_generated.h"（放在 tft 定义之后）
 *      并在 loop() 中用 drawRobotFace(tft, (uint8_t)face, gazeX, now);
 *      替换原来的 syncEyes(); 和 eyes.update(); 两行即可。
 */
#pragma once
#include <Adafruit_GFX.h>

#define ROBOT_FACE_CELL 4
#define C_BG 0x0884
#define C_WHITE 0xFFFF
#define C_DARK 0x320A
#define C_BLUSH 0xFB71
#define C_PINK 0xFA6D
#define C_BLUE 0x7E9F
#define C_YELLOW 0xFE8C

// 场景索引：与绘制器里的场景一一对应
#define DRAW_IDLE 0  // 待机
#define DRAW_BLINK 1  // 眨眼
#define DRAW_HAPPY 2  // 开心
#define DRAW_SURPRISED 3  // 惊讶
#define DRAW_SURPRISED_L 4  // 惊讶·看左
#define DRAW_SURPRISED_R 5  // 惊讶·看右
#define DRAW_SLEEPY 6  // 困了
#define DRAW_SLEEP 7  // 睡着
#define DRAW_LOVE 8  // 爱心

struct RobotFaceSpan { uint8_t x, y, w; uint16_t color; };

// 待机 —— 触发：开机惊讶 800ms 结束后；临时表情到期；无互动的默认状态
static const RobotFaceSpan DRAW_IDLE_SPANS[] = {
  {12,7,1,C_WHITE},
  {28,7,1,C_WHITE},
  {10,8,5,C_WHITE},
  {26,8,5,C_WHITE},
  {9,9,7,C_WHITE},
  {25,9,7,C_WHITE},
  {8,10,9,C_WHITE},
  {24,10,9,C_WHITE},
  {7,11,11,C_WHITE},
  {23,11,11,C_WHITE},
  {7,12,6,C_WHITE},
  {13,12,1,C_DARK},
  {14,12,4,C_WHITE},
  {23,12,4,C_WHITE},
  {27,12,1,C_DARK},
  {28,12,6,C_WHITE},
  {7,13,5,C_WHITE},
  {12,13,2,C_DARK},
  {14,13,4,C_WHITE},
  {23,13,4,C_WHITE},
  {27,13,2,C_DARK},
  {29,13,5,C_WHITE},
  {7,14,4,C_WHITE},
  {11,14,5,C_DARK},
  {16,14,2,C_WHITE},
  {23,14,2,C_WHITE},
  {25,14,5,C_DARK},
  {30,14,4,C_WHITE},
  {7,15,4,C_WHITE},
  {11,15,5,C_DARK},
  {16,15,2,C_WHITE},
  {23,15,2,C_WHITE},
  {25,15,5,C_DARK},
  {30,15,4,C_WHITE},
  {7,16,4,C_WHITE},
  {11,16,5,C_DARK},
  {16,16,2,C_WHITE},
  {23,16,2,C_WHITE},
  {25,16,5,C_DARK},
  {30,16,4,C_WHITE},
  {7,17,4,C_WHITE},
  {11,17,5,C_DARK},
  {16,17,2,C_WHITE},
  {23,17,2,C_WHITE},
  {25,17,5,C_DARK},
  {30,17,4,C_WHITE},
  {8,18,4,C_WHITE},
  {12,18,3,C_DARK},
  {15,18,2,C_WHITE},
  {24,18,2,C_WHITE},
  {26,18,3,C_DARK},
  {29,18,4,C_WHITE},
  {9,19,4,C_WHITE},
  {13,19,1,C_DARK},
  {14,19,2,C_WHITE},
  {25,19,2,C_WHITE},
  {27,19,1,C_DARK},
  {28,19,4,C_WHITE},
  {10,20,5,C_WHITE},
  {26,20,5,C_WHITE},
  {12,21,1,C_WHITE},
  {28,21,1,C_WHITE},
  {3,22,5,C_BLUSH},
  {33,22,5,C_BLUSH},
  {3,23,5,C_BLUSH},
  {33,23,5,C_BLUSH},
  {3,24,5,C_BLUSH},
  {17,24,1,C_DARK},
  {23,24,1,C_DARK},
  {33,24,5,C_BLUSH},
  {18,25,1,C_DARK},
  {21,25,2,C_DARK},
  {19,26,2,C_DARK},
};

// 眨眼 —— 触发：待机状态下每隔约 3.2 秒自动闪一下
static const RobotFaceSpan DRAW_BLINK_SPANS[] = {
  {10,12,4,C_DARK},
  {26,12,4,C_DARK},
  {9,13,1,C_DARK},
  {14,13,2,C_DARK},
  {24,13,2,C_DARK},
  {30,13,1,C_DARK},
  {8,14,1,C_DARK},
  {16,14,1,C_DARK},
  {23,14,1,C_DARK},
  {31,14,1,C_DARK},
  {7,15,1,C_DARK},
  {17,15,1,C_DARK},
  {22,15,1,C_DARK},
  {32,15,1,C_DARK},
  {3,22,5,C_BLUSH},
  {33,22,5,C_BLUSH},
  {3,23,5,C_BLUSH},
  {33,23,5,C_BLUSH},
  {3,24,5,C_BLUSH},
  {17,24,1,C_DARK},
  {23,24,1,C_DARK},
  {33,24,5,C_BLUSH},
  {18,25,1,C_DARK},
  {21,25,2,C_DARK},
  {19,26,2,C_DARK},
};

// 开心 —— 触发：触摸 GPIO4 轻触一下（TTP223）
static const RobotFaceSpan DRAW_HAPPY_SPANS[] = {
  {12,10,1,C_DARK},
  {27,10,1,C_DARK},
  {10,11,2,C_DARK},
  {13,11,2,C_DARK},
  {25,11,2,C_DARK},
  {28,11,2,C_DARK},
  {9,12,1,C_DARK},
  {15,12,1,C_DARK},
  {24,12,1,C_DARK},
  {30,12,1,C_DARK},
  {9,13,1,C_DARK},
  {16,13,1,C_DARK},
  {23,13,1,C_DARK},
  {30,13,1,C_DARK},
  {8,14,1,C_DARK},
  {16,14,1,C_DARK},
  {23,14,1,C_DARK},
  {31,14,1,C_DARK},
  {8,15,1,C_DARK},
  {17,15,1,C_DARK},
  {22,15,1,C_DARK},
  {31,15,1,C_DARK},
  {7,16,1,C_DARK},
  {17,16,1,C_DARK},
  {22,16,1,C_DARK},
  {32,16,1,C_DARK},
  {4,20,1,C_BLUSH},
  {36,20,1,C_BLUSH},
  {2,21,5,C_BLUSH},
  {15,21,10,C_WHITE},
  {34,21,5,C_BLUSH},
  {1,22,7,C_BLUSH},
  {15,22,10,C_WHITE},
  {33,22,7,C_BLUSH},
  {2,23,5,C_BLUSH},
  {15,23,11,C_DARK},
  {34,23,5,C_BLUSH},
  {4,24,1,C_BLUSH},
  {14,24,13,C_DARK},
  {36,24,1,C_BLUSH},
  {14,25,13,C_DARK},
  {14,26,13,C_DARK},
  {15,27,4,C_DARK},
  {19,27,3,C_PINK},
  {22,27,4,C_DARK},
  {16,28,2,C_DARK},
  {18,28,5,C_PINK},
  {23,28,2,C_DARK},
  {17,29,2,C_DARK},
  {19,29,3,C_PINK},
  {22,29,2,C_DARK},
};

// 惊讶 —— 触发：开机瞬间；或红外触发但方向不明确
static const RobotFaceSpan DRAW_SURPRISED_SPANS[] = {
  {12,7,1,C_WHITE},
  {28,7,1,C_WHITE},
  {9,8,7,C_WHITE},
  {25,8,7,C_WHITE},
  {8,9,9,C_WHITE},
  {24,9,9,C_WHITE},
  {8,10,9,C_WHITE},
  {24,10,9,C_WHITE},
  {7,11,11,C_WHITE},
  {23,11,11,C_WHITE},
  {7,12,11,C_WHITE},
  {23,12,11,C_WHITE},
  {7,13,4,C_WHITE},
  {11,13,3,C_DARK},
  {14,13,4,C_WHITE},
  {23,13,4,C_WHITE},
  {27,13,3,C_DARK},
  {30,13,4,C_WHITE},
  {6,14,4,C_WHITE},
  {10,14,5,C_DARK},
  {15,14,4,C_WHITE},
  {22,14,4,C_WHITE},
  {26,14,5,C_DARK},
  {31,14,4,C_WHITE},
  {7,15,3,C_WHITE},
  {10,15,5,C_DARK},
  {15,15,3,C_WHITE},
  {23,15,3,C_WHITE},
  {26,15,5,C_DARK},
  {31,15,3,C_WHITE},
  {7,16,3,C_WHITE},
  {10,16,5,C_DARK},
  {15,16,3,C_WHITE},
  {23,16,3,C_WHITE},
  {26,16,5,C_DARK},
  {31,16,3,C_WHITE},
  {7,17,4,C_WHITE},
  {11,17,3,C_DARK},
  {14,17,4,C_WHITE},
  {23,17,4,C_WHITE},
  {27,17,3,C_DARK},
  {30,17,4,C_WHITE},
  {8,18,9,C_WHITE},
  {24,18,9,C_WHITE},
  {8,19,9,C_WHITE},
  {24,19,9,C_WHITE},
  {9,20,7,C_WHITE},
  {25,20,7,C_WHITE},
  {12,21,1,C_WHITE},
  {28,21,1,C_WHITE},
  {4,22,3,C_BLUSH},
  {19,22,3,C_DARK},
  {34,22,3,C_BLUSH},
  {3,23,5,C_BLUSH},
  {18,23,2,C_DARK},
  {21,23,2,C_DARK},
  {33,23,5,C_BLUSH},
  {4,24,3,C_BLUSH},
  {18,24,1,C_DARK},
  {22,24,1,C_DARK},
  {34,24,3,C_BLUSH},
  {17,25,2,C_DARK},
  {22,25,2,C_DARK},
  {18,26,1,C_DARK},
  {22,26,1,C_DARK},
  {18,27,2,C_DARK},
  {21,27,2,C_DARK},
  {19,28,3,C_DARK},
};

// 惊讶·看左 —— 触发：机器人左侧红外 GPIO5 检测到物体（你面对机器人时看到的右边）
static const RobotFaceSpan DRAW_SURPRISED_L_SPANS[] = {
  {12,7,1,C_WHITE},
  {28,7,1,C_WHITE},
  {9,8,7,C_WHITE},
  {25,8,7,C_WHITE},
  {8,9,9,C_WHITE},
  {24,9,9,C_WHITE},
  {8,10,9,C_WHITE},
  {24,10,9,C_WHITE},
  {7,11,11,C_WHITE},
  {23,11,11,C_WHITE},
  {7,12,11,C_WHITE},
  {23,12,11,C_WHITE},
  {7,13,2,C_WHITE},
  {9,13,2,C_DARK},
  {11,13,7,C_WHITE},
  {23,13,2,C_WHITE},
  {25,13,2,C_DARK},
  {27,13,7,C_WHITE},
  {6,14,2,C_WHITE},
  {8,14,4,C_DARK},
  {12,14,7,C_WHITE},
  {22,14,2,C_WHITE},
  {24,14,4,C_DARK},
  {28,14,7,C_WHITE},
  {7,15,1,C_WHITE},
  {8,15,4,C_DARK},
  {12,15,6,C_WHITE},
  {23,15,1,C_WHITE},
  {24,15,4,C_DARK},
  {28,15,6,C_WHITE},
  {7,16,1,C_WHITE},
  {8,16,4,C_DARK},
  {12,16,6,C_WHITE},
  {23,16,1,C_WHITE},
  {24,16,4,C_DARK},
  {28,16,6,C_WHITE},
  {7,17,2,C_WHITE},
  {9,17,2,C_DARK},
  {11,17,7,C_WHITE},
  {23,17,2,C_WHITE},
  {25,17,2,C_DARK},
  {27,17,7,C_WHITE},
  {8,18,9,C_WHITE},
  {24,18,9,C_WHITE},
  {8,19,9,C_WHITE},
  {24,19,9,C_WHITE},
  {9,20,7,C_WHITE},
  {25,20,7,C_WHITE},
  {12,21,1,C_WHITE},
  {28,21,1,C_WHITE},
  {4,22,3,C_BLUSH},
  {16,22,4,C_DARK},
  {34,22,3,C_BLUSH},
  {3,23,5,C_BLUSH},
  {15,23,6,C_DARK},
  {33,23,5,C_BLUSH},
  {4,24,3,C_BLUSH},
  {15,24,2,C_DARK},
  {19,24,2,C_DARK},
  {34,24,3,C_BLUSH},
  {15,25,2,C_DARK},
  {19,25,2,C_DARK},
  {15,26,2,C_DARK},
  {19,26,2,C_DARK},
  {15,27,6,C_DARK},
  {16,28,4,C_DARK},
};

// 惊讶·看右 —— 触发：机器人右侧红外 GPIO6 检测到物体（你面对机器人时看到的左边）
static const RobotFaceSpan DRAW_SURPRISED_R_SPANS[] = {
  {12,7,1,C_WHITE},
  {28,7,1,C_WHITE},
  {9,8,7,C_WHITE},
  {25,8,7,C_WHITE},
  {8,9,9,C_WHITE},
  {24,9,9,C_WHITE},
  {8,10,9,C_WHITE},
  {24,10,9,C_WHITE},
  {7,11,11,C_WHITE},
  {23,11,11,C_WHITE},
  {7,12,11,C_WHITE},
  {23,12,11,C_WHITE},
  {7,13,7,C_WHITE},
  {14,13,2,C_DARK},
  {16,13,2,C_WHITE},
  {23,13,7,C_WHITE},
  {30,13,2,C_DARK},
  {32,13,2,C_WHITE},
  {6,14,7,C_WHITE},
  {13,14,4,C_DARK},
  {17,14,2,C_WHITE},
  {22,14,7,C_WHITE},
  {29,14,4,C_DARK},
  {33,14,2,C_WHITE},
  {7,15,6,C_WHITE},
  {13,15,4,C_DARK},
  {17,15,1,C_WHITE},
  {23,15,6,C_WHITE},
  {29,15,4,C_DARK},
  {33,15,1,C_WHITE},
  {7,16,6,C_WHITE},
  {13,16,4,C_DARK},
  {17,16,1,C_WHITE},
  {23,16,6,C_WHITE},
  {29,16,4,C_DARK},
  {33,16,1,C_WHITE},
  {7,17,7,C_WHITE},
  {14,17,2,C_DARK},
  {16,17,2,C_WHITE},
  {23,17,7,C_WHITE},
  {30,17,2,C_DARK},
  {32,17,2,C_WHITE},
  {8,18,9,C_WHITE},
  {24,18,9,C_WHITE},
  {8,19,9,C_WHITE},
  {24,19,9,C_WHITE},
  {9,20,7,C_WHITE},
  {25,20,7,C_WHITE},
  {12,21,1,C_WHITE},
  {28,21,1,C_WHITE},
  {4,22,3,C_BLUSH},
  {21,22,4,C_DARK},
  {34,22,3,C_BLUSH},
  {3,23,5,C_BLUSH},
  {20,23,6,C_DARK},
  {33,23,5,C_BLUSH},
  {4,24,3,C_BLUSH},
  {20,24,2,C_DARK},
  {24,24,2,C_DARK},
  {34,24,3,C_BLUSH},
  {20,25,2,C_DARK},
  {24,25,2,C_DARK},
  {20,26,2,C_DARK},
  {24,26,2,C_DARK},
  {20,27,6,C_DARK},
  {21,28,4,C_DARK},
};

// 困了 —— 触发：连续 40 秒没有任何触摸/红外互动
static const RobotFaceSpan DRAW_SLEEPY_SPANS[] = {
  {32,5,4,C_BLUE},
  {34,6,1,C_BLUE},
  {33,7,1,C_BLUE},
  {32,8,4,C_BLUE},
  {7,15,11,C_DARK},
  {23,15,11,C_DARK},
  {7,16,5,C_WHITE},
  {12,16,1,C_DARK},
  {13,16,5,C_WHITE},
  {23,16,5,C_WHITE},
  {28,16,1,C_DARK},
  {29,16,5,C_WHITE},
  {7,17,4,C_WHITE},
  {11,17,3,C_DARK},
  {14,17,4,C_WHITE},
  {23,17,4,C_WHITE},
  {27,17,3,C_DARK},
  {30,17,4,C_WHITE},
  {7,18,3,C_WHITE},
  {10,18,5,C_DARK},
  {15,18,3,C_WHITE},
  {23,18,3,C_WHITE},
  {26,18,5,C_DARK},
  {31,18,3,C_WHITE},
  {8,19,3,C_WHITE},
  {11,19,3,C_DARK},
  {14,19,3,C_WHITE},
  {24,19,3,C_WHITE},
  {27,19,3,C_DARK},
  {30,19,3,C_WHITE},
  {9,20,3,C_WHITE},
  {12,20,1,C_DARK},
  {13,20,3,C_WHITE},
  {25,20,3,C_WHITE},
  {28,20,1,C_DARK},
  {29,20,3,C_WHITE},
  {12,21,1,C_WHITE},
  {28,21,1,C_WHITE},
  {18,24,5,C_DARK},
};

// 睡着 —— 触发：连续 120 秒没有任何触摸/红外互动
static const RobotFaceSpan DRAW_SLEEP_SPANS[] = {
  {34,4,4,C_BLUE},
  {36,5,1,C_BLUE},
  {35,6,1,C_BLUE},
  {30,7,8,C_BLUE},
  {32,8,1,C_BLUE},
  {31,9,1,C_BLUE},
  {30,10,4,C_BLUE},
  {7,14,1,C_DARK},
  {17,14,1,C_DARK},
  {22,14,1,C_DARK},
  {32,14,1,C_DARK},
  {8,15,1,C_DARK},
  {16,15,1,C_DARK},
  {23,15,1,C_DARK},
  {31,15,1,C_DARK},
  {9,16,2,C_DARK},
  {14,16,2,C_DARK},
  {24,16,2,C_DARK},
  {29,16,2,C_DARK},
  {11,17,3,C_DARK},
  {26,17,3,C_DARK},
  {20,23,1,C_DARK},
  {19,24,3,C_DARK},
  {18,25,5,C_DARK},
  {19,26,3,C_DARK},
  {20,27,1,C_DARK},
};

// 爱心 —— 触发：触摸 GPIO4 按住 2 秒以上
static const RobotFaceSpan DRAW_LOVE_SPANS[] = {
  {8,9,4,C_PINK},
  {13,9,4,C_PINK},
  {24,9,4,C_PINK},
  {29,9,4,C_PINK},
  {7,10,11,C_PINK},
  {23,10,11,C_PINK},
  {7,11,3,C_PINK},
  {10,11,1,C_WHITE},
  {11,11,7,C_PINK},
  {23,11,3,C_PINK},
  {26,11,1,C_WHITE},
  {27,11,7,C_PINK},
  {7,12,11,C_PINK},
  {23,12,11,C_PINK},
  {8,13,9,C_PINK},
  {24,13,9,C_PINK},
  {8,14,9,C_PINK},
  {24,14,9,C_PINK},
  {8,15,9,C_PINK},
  {24,15,9,C_PINK},
  {9,16,7,C_PINK},
  {25,16,7,C_PINK},
  {9,17,7,C_PINK},
  {25,17,7,C_PINK},
  {11,18,3,C_PINK},
  {27,18,3,C_PINK},
  {4,20,1,C_BLUSH},
  {36,20,1,C_BLUSH},
  {2,21,5,C_BLUSH},
  {34,21,5,C_BLUSH},
  {1,22,7,C_BLUSH},
  {33,22,7,C_BLUSH},
  {2,23,5,C_BLUSH},
  {13,23,1,C_DARK},
  {27,23,1,C_DARK},
  {34,23,5,C_BLUSH},
  {4,24,1,C_BLUSH},
  {14,24,1,C_DARK},
  {26,24,1,C_DARK},
  {36,24,1,C_BLUSH},
  {14,25,1,C_DARK},
  {26,25,1,C_DARK},
  {15,26,1,C_DARK},
  {25,26,1,C_DARK},
  {16,27,2,C_DARK},
  {19,27,3,C_PINK},
  {23,27,2,C_DARK},
  {18,28,5,C_PINK},
  {19,29,3,C_PINK},
};

static void drawRobotFaceBitmap(Adafruit_GFX &g, uint8_t idx) {
  const RobotFaceSpan *spans;
  uint16_t count;
  switch (idx) {
    case 0: spans = DRAW_IDLE_SPANS; count = sizeof(DRAW_IDLE_SPANS) / sizeof(DRAW_IDLE_SPANS[0]); break;
    case 1: spans = DRAW_BLINK_SPANS; count = sizeof(DRAW_BLINK_SPANS) / sizeof(DRAW_BLINK_SPANS[0]); break;
    case 2: spans = DRAW_HAPPY_SPANS; count = sizeof(DRAW_HAPPY_SPANS) / sizeof(DRAW_HAPPY_SPANS[0]); break;
    case 3: spans = DRAW_SURPRISED_SPANS; count = sizeof(DRAW_SURPRISED_SPANS) / sizeof(DRAW_SURPRISED_SPANS[0]); break;
    case 4: spans = DRAW_SURPRISED_L_SPANS; count = sizeof(DRAW_SURPRISED_L_SPANS) / sizeof(DRAW_SURPRISED_L_SPANS[0]); break;
    case 5: spans = DRAW_SURPRISED_R_SPANS; count = sizeof(DRAW_SURPRISED_R_SPANS) / sizeof(DRAW_SURPRISED_R_SPANS[0]); break;
    case 6: spans = DRAW_SLEEPY_SPANS; count = sizeof(DRAW_SLEEPY_SPANS) / sizeof(DRAW_SLEEPY_SPANS[0]); break;
    case 7: spans = DRAW_SLEEP_SPANS; count = sizeof(DRAW_SLEEP_SPANS) / sizeof(DRAW_SLEEP_SPANS[0]); break;
    case 8: spans = DRAW_LOVE_SPANS; count = sizeof(DRAW_LOVE_SPANS) / sizeof(DRAW_LOVE_SPANS[0]); break;
    default: spans = DRAW_IDLE_SPANS;
             count = sizeof(DRAW_IDLE_SPANS) / sizeof(DRAW_IDLE_SPANS[0]);
  }
  g.fillScreen(C_BG);
  for (uint16_t i = 0; i < count; i++) {
    const RobotFaceSpan &s = spans[i];
    g.fillRect(s.x * ROBOT_FACE_CELL, s.y * ROBOT_FACE_CELL,
               s.w * ROBOT_FACE_CELL, ROBOT_FACE_CELL, s.color);
  }
}

// face: 0=待机 1=开心 2=惊讶 3=困 4=睡 5=爱心（与现有固件 enum Face 一致）
// gaze: -1 看左 / 0 正视 / +1 看右；now: millis()
static void drawRobotFace(Adafruit_GFX &g, uint8_t face, int8_t gaze, uint32_t now) {
  static uint8_t lastArt = 255;
  static uint32_t blinkClock = 0;
  static uint8_t blinkOn = 0;
  uint8_t art;
  switch (face) {
    case 0: {
      uint32_t t = now - blinkClock;
      if (t > 3200UL) { blinkClock = now; blinkOn = 1; }
      else if (t > 3380UL) { blinkOn = 0; }
      art = blinkOn ? DRAW_BLINK : DRAW_IDLE;
      break;
    }
    case 1: art = DRAW_HAPPY; break;
    case 2: art = gaze < 0 ? DRAW_SURPRISED_L : (gaze > 0 ? DRAW_SURPRISED_R : DRAW_SURPRISED); break;
    case 3: art = DRAW_SLEEPY; break;
    case 4: art = DRAW_SLEEP; break;
    case 5: art = DRAW_LOVE; break;
    default: art = DRAW_IDLE;
  }
  if (art != lastArt) {
    drawRobotFaceBitmap(g, art);
    lastArt = art;
  }
}
