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
  {5,10,11,C_WHITE},
  {24,10,11,C_WHITE},
  {5,11,11,C_WHITE},
  {24,11,11,C_WHITE},
  {8,12,7,C_WHITE},
  {25,12,7,C_WHITE},
  {8,13,7,C_WHITE},
  {25,13,7,C_WHITE},
  {8,14,7,C_WHITE},
  {25,14,7,C_WHITE},
  {8,15,7,C_WHITE},
  {25,15,7,C_WHITE},
  {8,16,7,C_WHITE},
  {25,16,7,C_WHITE},
  {8,17,7,C_WHITE},
  {25,17,7,C_WHITE},
  {19,18,2,C_WHITE},
  {18,19,1,C_WHITE},
  {21,19,1,C_WHITE},
};

// 眨眼 —— 触发：待机状态下每隔约 3.2 秒自动闪一下
static const RobotFaceSpan DRAW_BLINK_SPANS[] = {
  {7,17,8,C_WHITE},
  {25,17,8,C_WHITE},
  {7,18,8,C_WHITE},
  {25,18,8,C_WHITE},
  {19,19,2,C_WHITE},
  {18,20,1,C_WHITE},
  {21,20,1,C_WHITE},
};

// 开心 —— 触发：触摸 GPIO4 轻触一下（TTP223）
static const RobotFaceSpan DRAW_HAPPY_SPANS[] = {
  {6,11,11,C_WHITE},
  {23,11,11,C_WHITE},
  {6,12,11,C_WHITE},
  {23,12,11,C_WHITE},
  {9,13,6,C_WHITE},
  {25,13,6,C_WHITE},
  {9,14,6,C_WHITE},
  {25,14,6,C_WHITE},
  {9,15,6,C_WHITE},
  {25,15,6,C_WHITE},
  {9,16,6,C_WHITE},
  {25,16,6,C_WHITE},
  {9,17,6,C_WHITE},
  {25,17,6,C_WHITE},
  {18,18,1,C_WHITE},
  {21,18,1,C_WHITE},
  {19,19,2,C_WHITE},
};

// 惊讶 —— 触发：开机瞬间；或红外触发但方向不明确
static const RobotFaceSpan DRAW_SURPRISED_SPANS[] = {
  {7,13,8,C_WHITE},
  {25,13,8,C_WHITE},
  {7,14,8,C_WHITE},
  {25,14,8,C_WHITE},
  {19,15,2,C_WHITE},
  {19,16,2,C_WHITE},
};

// 惊讶·看左 —— 触发：机器人左侧红外 GPIO5 检测到物体（你面对机器人时看到的右边）
static const RobotFaceSpan DRAW_SURPRISED_L_SPANS[] = {
  {3,11,12,C_WHITE},
  {23,11,12,C_WHITE},
  {3,12,12,C_WHITE},
  {23,12,12,C_WHITE},
  {6,13,6,C_WHITE},
  {25,13,6,C_WHITE},
  {6,14,6,C_WHITE},
  {25,14,6,C_WHITE},
  {6,15,6,C_WHITE},
  {25,15,6,C_WHITE},
  {6,16,6,C_WHITE},
  {25,16,6,C_WHITE},
  {6,17,6,C_WHITE},
  {25,17,6,C_WHITE},
  {19,20,2,C_WHITE},
  {19,21,2,C_WHITE},
};

// 惊讶·看右 —— 触发：机器人右侧红外 GPIO6 检测到物体（你面对机器人时看到的左边）
static const RobotFaceSpan DRAW_SURPRISED_R_SPANS[] = {
  {5,11,11,C_WHITE},
  {24,11,11,C_WHITE},
  {5,12,11,C_WHITE},
  {24,12,11,C_WHITE},
  {9,13,6,C_WHITE},
  {27,13,6,C_WHITE},
  {9,14,6,C_WHITE},
  {27,14,6,C_WHITE},
  {9,15,6,C_WHITE},
  {27,15,6,C_WHITE},
  {9,16,6,C_WHITE},
  {27,16,6,C_WHITE},
  {9,17,6,C_WHITE},
  {27,17,6,C_WHITE},
  {18,20,2,C_WHITE},
  {18,21,2,C_WHITE},
};

// 困了 —— 触发：连续 40 秒没有任何触摸/红外互动
static const RobotFaceSpan DRAW_SLEEPY_SPANS[] = {
  {6,17,8,C_WHITE},
  {26,17,8,C_WHITE},
  {6,18,8,C_WHITE},
  {26,18,8,C_WHITE},
  {7,19,6,C_WHITE},
  {27,19,6,C_WHITE},
  {18,21,4,C_WHITE},
};

// 睡着 —— 触发：连续 120 秒没有任何触摸/红外互动
static const RobotFaceSpan DRAW_SLEEP_SPANS[] = {
  {7,15,2,C_WHITE},
  {14,15,2,C_WHITE},
  {24,15,2,C_WHITE},
  {31,15,2,C_WHITE},
  {7,16,9,C_WHITE},
  {24,16,9,C_WHITE},
  {8,17,7,C_WHITE},
  {25,17,7,C_WHITE},
  {19,18,2,C_WHITE},
  {18,19,1,C_WHITE},
  {21,19,1,C_WHITE},
};

// 爱心 —— 触发：触摸 GPIO4 按住 2 秒以上
static const RobotFaceSpan DRAW_LOVE_SPANS[] = {
  {9,12,2,C_WHITE},
  {12,12,2,C_WHITE},
  {26,12,2,C_WHITE},
  {29,12,2,C_WHITE},
  {8,13,7,C_WHITE},
  {25,13,7,C_WHITE},
  {8,14,7,C_WHITE},
  {25,14,7,C_WHITE},
  {9,15,5,C_WHITE},
  {26,15,5,C_WHITE},
  {9,16,5,C_WHITE},
  {26,16,5,C_WHITE},
  {10,17,3,C_WHITE},
  {27,17,3,C_WHITE},
  {3,18,1,C_WHITE},
  {7,18,1,C_WHITE},
  {19,18,2,C_WHITE},
  {34,18,1,C_WHITE},
  {38,18,1,C_WHITE},
  {2,19,1,C_WHITE},
  {6,19,1,C_WHITE},
  {33,19,1,C_WHITE},
  {37,19,1,C_WHITE},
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
