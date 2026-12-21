/*
 * 小纸壳机器人 · 表情绘制器核心逻辑
 * 纯 JS，无依赖。浏览器里挂到 window.FaceCore，Node 里走 module.exports。
 * 网格 40x32，每格对应屏幕上 4x4 像素（160x128 横屏）。
 */
(function (global) {
  'use strict';

  var COLS = 40;
  var ROWS = 32;
  var SCALE = 4;
  var CELLS = COLS * ROWS;

  // ---------- 颜色 ----------
  function hexToRgb565(hex) {
    var s = String(hex).replace('#', '');
    if (s.length === 3) s = s[0] + s[0] + s[1] + s[1] + s[2] + s[2];
    var r = parseInt(s.slice(0, 2), 16);
    var g = parseInt(s.slice(2, 4), 16);
    var b = parseInt(s.slice(4, 6), 16);
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
  }

  function rgb565ToHex(v) {
    var r = ((v >> 11) & 0x1f) << 3;
    var g = ((v >> 5) & 0x3f) << 2;
    var b = (v & 0x1f) << 3;
    return '#' + [r, g, b].map(function (n) {
      return ('0' + n.toString(16)).slice(-2);
    }).join('').toUpperCase();
  }

  function defaultPalette() {
    return [
      { name: 'C_BG', hex: '#081020', note: '屏幕底色（与固件 C_BG 一致）' },
      { name: 'C_WHITE', hex: '#FFFFFF', note: '眼白 / 高光' },
      { name: 'C_DARK', hex: '#334155', note: '瞳孔 / 线条' },
      { name: 'C_BLUSH', hex: '#FB6E8A', note: '腮红' },
      { name: 'C_PINK', hex: '#FF4D6D', note: '爱心 / 舌头' },
      { name: 'C_BLUE', hex: '#7DD3FC', note: '装饰 / 哈气' },
      { name: 'C_YELLOW', hex: '#FFD166', note: '自定义备用色' }
    ];
  }

  // ---------- 场景角色与触发说明 ----------
  var SCENE_DEFS = [
    {
      id: 'idle', name: '待机', role: 'idle',
      trigger: '开机惊讶 800ms 结束后；临时表情到期；无互动的默认状态',
      duration: '持续', head: '舵机不动'
    },
    {
      id: 'blink', name: '眨眼', role: 'blink',
      trigger: '待机状态下每隔约 3.2 秒自动闪一下',
      duration: '180ms', head: '舵机不动'
    },
    {
      id: 'happy', name: '开心', role: 'happy',
      trigger: '触摸 GPIO4 轻触一下（TTP223）',
      duration: '1.2 秒', head: '抬头 110° + 左右晃 ±14°'
    },
    {
      id: 'surprised', name: '惊讶', role: 'surprised',
      trigger: '开机瞬间；或红外触发但方向不明确',
      duration: '1.6 秒', head: '抬头 110°'
    },
    {
      id: 'surprised_l', name: '惊讶·看左', role: 'surprised_l',
      trigger: '机器人左侧红外 GPIO5 检测到物体（你面对机器人时看到的右边）',
      duration: '1.6 秒', head: '抬头 + 向左转 35°'
    },
    {
      id: 'surprised_r', name: '惊讶·看右', role: 'surprised_r',
      trigger: '机器人右侧红外 GPIO6 检测到物体（你面对机器人时看到的左边）',
      duration: '1.6 秒', head: '抬头 + 向右转 35°'
    },
    {
      id: 'sleepy', name: '困了', role: 'sleepy',
      trigger: '连续 40 秒没有任何触摸/红外互动',
      duration: '持续直到互动', head: '舵机不动'
    },
    {
      id: 'sleep', name: '睡着', role: 'sleep',
      trigger: '连续 120 秒没有任何触摸/红外互动',
      duration: '持续直到互动', head: '舵机不动'
    },
    {
      id: 'love', name: '爱心', role: 'love',
      trigger: '触摸 GPIO4 按住 2 秒以上',
      duration: '3 秒', head: '抬头 110° + 左右晃 ±14°'
    }
  ];

  var ROLE_INDEX = {
    idle: 0, blink: 1, happy: 2, surprised: 3,
    surprised_l: 4, surprised_r: 5, sleepy: 6, sleep: 7, love: 8
  };

  // ---------- 绘图辅助 ----------
  function blankGrid() { return new Uint8Array(CELLS); }

  function put(g, x, y, c) {
    x = Math.round(x); y = Math.round(y);
    if (x >= 0 && x < COLS && y >= 0 && y < ROWS) g[y * COLS + x] = c;
  }

  function rect(g, x, y, w, h, c) {
    for (var j = y; j < y + h; j++) {
      for (var i = x; i < x + w; i++) put(g, i, j, c);
    }
  }

  function ellipse(g, cx, cy, rx, ry, c) {
    for (var y = Math.floor(cy - ry); y <= Math.ceil(cy + ry); y++) {
      for (var x = Math.floor(cx - rx); x <= Math.ceil(cx + rx); x++) {
        var dx = (x - cx) / rx, dy = (y - cy) / ry;
        if (dx * dx + dy * dy <= 1.02) put(g, x, y, c);
      }
    }
  }

  function line(g, x0, y0, x1, y1, c, thick) {
    thick = thick || 1;
    x0 = Math.round(x0); y0 = Math.round(y0);
    x1 = Math.round(x1); y1 = Math.round(y1);
    var dx = Math.abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    var dy = -Math.abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    var err = dx + dy, e2;
    while (true) {
      put(g, x0, y0, c);
      if (thick > 1) put(g, x0, y0 + 1, c);
      if (x0 === x1 && y0 === y1) break;
      e2 = 2 * err;
      if (e2 >= dy) { err += dy; x0 += sx; }
      if (e2 <= dx) { err += dx; y0 += sy; }
    }
  }

  function poly(g, pts, c, thick) {
    for (var i = 0; i < pts.length - 1; i++) {
      line(g, pts[i][0], pts[i][1], pts[i + 1][0], pts[i + 1][1], c, thick);
    }
  }

  function mirrorPoints(pts) {
    return pts.map(function (p) { return [COLS - 1 - p[0], p[1]]; });
  }

  function heart(g, cx, cy, c) {
    ellipse(g, cx - 2.6, cy - 2.2, 2.8, 2.6, c);
    ellipse(g, cx + 2.6, cy - 2.2, 2.8, 2.6, c);
    ellipse(g, cx, cy + 1.6, 4.2, 3.6, c);
    put(g, cx, cy + 5, c);
  }

  function zzz(g, x, y, c) {
    line(g, x, y, x + 3, y, c);
    line(g, x + 3, y, x, y + 3, c);
    line(g, x, y + 3, x + 3, y + 3, c);
  }

  // ---------- 默认表情（索引对应 defaultPalette） ----------
  var P = { BG: 0, W: 1, D: 2, BLUSH: 3, PINK: 4, BLUE: 5, Y: 6 };

  function drawIdle(g, blink) {
    g.fill(P.BG);
    if (blink) {
      var l = [[7, 15], [8, 14], [9, 13], [11, 12], [13, 12], [15, 13], [16, 14], [17, 15]];
      poly(g, l, P.D);
      poly(g, mirrorPoints(l), P.D);
    } else {
      ellipse(g, 12, 14, 5.5, 7, P.W);
      ellipse(g, 28, 14, 5.5, 7, P.W);
      ellipse(g, 13, 15.5, 2.5, 3.5, P.D);
      ellipse(g, 27, 15.5, 2.5, 3.5, P.D);
      put(g, 14, 12, P.W); put(g, 14, 13, P.W);
      put(g, 26, 12, P.W); put(g, 26, 13, P.W);
    }
    ellipse(g, 5, 23, 2.8, 1.7, P.BLUSH);
    ellipse(g, 35, 23, 2.8, 1.7, P.BLUSH);
    var m = [[17, 24], [18, 25], [20, 26], [22, 25], [23, 24]];
    poly(g, m, P.D);
  }

  function drawHappy(g) {
    g.fill(P.BG);
    var l = [[7, 16], [9, 12], [12, 10], [15, 12], [17, 16]];
    poly(g, l, P.D); poly(g, mirrorPoints(l), P.D);
    ellipse(g, 4, 22, 3.2, 2, P.BLUSH);
    ellipse(g, 36, 22, 3.2, 2, P.BLUSH);
    ellipse(g, 20, 25, 6.5, 4.5, P.D);
    rect(g, 15, 21, 10, 2, P.W);
    ellipse(g, 20, 28, 2.5, 1.5, P.PINK);
  }

  function drawSurprised(g, dx) {
    dx = dx || 0;
    g.fill(P.BG);
    ellipse(g, 12, 14, 6, 7, P.W);
    ellipse(g, 28, 14, 6, 7, P.W);
    ellipse(g, 12 + dx, 15, 2.2, 2.4, P.D);
    ellipse(g, 28 + dx, 15, 2.2, 2.4, P.D);
    put(g, 13 + dx, 12, P.W);
    put(g, 29 + dx, 12, P.W);
    ellipse(g, 20 + dx, 25, 3, 3.6, P.D);
    ellipse(g, 20 + dx, 25, 1.4, 2.1, P.BG);
    ellipse(g, 5, 23, 2, 1.4, P.BLUSH);
    ellipse(g, 35, 23, 2, 1.4, P.BLUSH);
  }

  function drawSleepy(g) {
    g.fill(P.BG);
    ellipse(g, 12, 16, 5.5, 5, P.W);
    ellipse(g, 28, 16, 5.5, 5, P.W);
    rect(g, 6, 9, 13, 6, P.BG);
    rect(g, 22, 9, 13, 6, P.BG);
    line(g, 7, 15, 17, 15, P.D);
    line(g, 23, 15, 33, 15, P.D);
    ellipse(g, 12, 18, 2, 2, P.D);
    ellipse(g, 28, 18, 2, 2, P.D);
    line(g, 18, 24, 22, 24, P.D);
    zzz(g, 32, 5, P.BLUE);
  }

  function drawSleep(g) {
    g.fill(P.BG);
    var l = [[7, 14], [9, 16], [12, 17], [15, 16], [17, 14]];
    poly(g, l, P.D); poly(g, mirrorPoints(l), P.D);
    ellipse(g, 20, 25, 2, 2, P.D);
    zzz(g, 30, 7, P.BLUE);
    zzz(g, 34, 4, P.BLUE);
  }

  function drawLove(g) {
    g.fill(P.BG);
    heart(g, 12, 13, P.PINK);
    heart(g, 28, 13, P.PINK);
    put(g, 10, 11, P.W); put(g, 26, 11, P.W);
    ellipse(g, 4, 22, 3, 2, P.BLUSH);
    ellipse(g, 36, 22, 3, 2, P.BLUSH);
    poly(g, [[13, 23], [15, 26], [20, 29], [25, 26], [27, 23]], P.D);
    ellipse(g, 20, 28, 2.5, 1.4, P.PINK);
  }

  function defaultScenes() {
    return SCENE_DEFS.map(function (def) {
      var g = blankGrid();
      switch (def.role) {
        case 'idle': drawIdle(g, false); break;
        case 'blink': drawIdle(g, true); break;
        case 'happy': drawHappy(g); break;
        case 'surprised': drawSurprised(g, 0); break;
        case 'surprised_l': drawSurprised(g, -2.5); break;
        case 'surprised_r': drawSurprised(g, 2.5); break;
        case 'sleepy': drawSleepy(g); break;
        case 'sleep': drawSleep(g); break;
        case 'love': drawLove(g); break;
      }
      return {
        id: def.id, name: def.name, role: def.role,
        trigger: def.trigger, duration: def.duration, head: def.head,
        cells: Array.prototype.slice.call(g)
      };
    });
  }

  function defaultState() {
    return { version: 1, palette: defaultPalette(), scenes: defaultScenes() };
  }

  // ---------- 行程编码：每一行相同颜色的连续段 ----------
  function spansFor(grid, palette) {
    var out = [];
    for (var y = 0; y < ROWS; y++) {
      var x = 0;
      while (x < COLS) {
        var c = grid[y * COLS + x];
        var w = 1;
        while (x + w < COLS && grid[y * COLS + x + w] === c) w++;
        if (palette[c]) {
          out.push({ x: x, y: y, w: w, idx: c, name: palette[c].name });
        }
        x += w;
      }
    }
    return out;
  }

  function safeName(name) {
    return 'DRAW_' + String(name || 'CUSTOM').toUpperCase().replace(/[^A-Z0-9]+/g, '_');
  }

  function sceneConst(scene, i) {
    if (scene.role && ROLE_INDEX[scene.role] !== undefined) {
      return 'DRAW_' + scene.role.toUpperCase();
    }
    return safeName('CUSTOM_' + (i + 1));
  }

  function generateHeader(state) {
    var palette = state.palette || defaultPalette();
    var scenes = state.scenes || [];
    var lines = [];
    var L = function (s) { lines.push(s === undefined ? '' : s); };

    L('/*');
    L(' * 小纸壳机器人 · 表情数据（由 face-designer 自动生成）');
    L(' * 屏幕：ST7735S 160x128 横屏；设计网格 40x32，每格放大 4x4 像素');
    L(' * 接入：在 xiao_zhike_phase1.ino 里 #include "faces_generated.h"（放在 tft 定义之后）');
    L(' *      并在 loop() 中用 drawRobotFace(tft, (uint8_t)face, gazeX, now);');
    L(' *      替换原来的 syncEyes(); 和 eyes.update(); 两行即可。');
    L(' */');
    L('#pragma once');
    L('#include <Adafruit_GFX.h>');
    L('');
    L('#define ROBOT_FACE_CELL 4');
    palette.forEach(function (p) {
      L('#define ' + p.name + ' 0x' + ('0000' + hexToRgb565(p.hex).toString(16).toUpperCase()).slice(-4));
    });
    L('');
    L('// 场景索引：与绘制器里的场景一一对应');
    scenes.forEach(function (s, i) {
      L('#define ' + sceneConst(s, i) + ' ' + i + '  // ' + s.name);
    });
    // 若导入的设计里缺了某个核心场景，给个别名，保证编译不报错
    if (!scenes.some(function (s) { return s.role === 'idle'; })) L('#define DRAW_IDLE 0');
    Object.keys(ROLE_INDEX).forEach(function (role) {
      var exists = scenes.some(function (s) { return s.role === role; });
      if (!exists) L('#ifndef DRAW_' + role.toUpperCase());
      if (!exists) L('#define DRAW_' + role.toUpperCase() + ' DRAW_IDLE');
      if (!exists) L('#endif');
    });
    L('');
    L('struct RobotFaceSpan { uint8_t x, y, w; uint16_t color; };');
    L('');

    scenes.forEach(function (s, i) {
      var grid = s.cells;
      if (!grid || grid.length !== CELLS) grid = new Uint8Array(CELLS);
      var spans = spansFor(grid, palette).filter(function (sp) { return sp.idx !== 0; });
      L('// ' + s.name + ' —— 触发：' + (s.trigger || '自定义'));
      L('static const RobotFaceSpan ' + sceneConst(s, i) + '_SPANS[] = {');
      spans.forEach(function (sp) {
        L('  {' + sp.x + ',' + sp.y + ',' + sp.w + ',' + sp.name + '},');
      });
      L('};');
      L('');
    });

    L('static void drawRobotFaceBitmap(Adafruit_GFX &g, uint8_t idx) {');
    L('  const RobotFaceSpan *spans;');
    L('  uint16_t count;');
    L('  switch (idx) {');
    scenes.forEach(function (s, i) {
      var c = sceneConst(s, i);
      L('    case ' + i + ': spans = ' + c + '_SPANS; count = sizeof(' + c + '_SPANS) / sizeof(' + c + '_SPANS[0]); break;');
    });
    L('    default: spans = ' + (scenes.length ? sceneConst(scenes[0], 0) : 'DRAW_IDLE') + '_SPANS;');
    L('             count = sizeof(' + (scenes.length ? sceneConst(scenes[0], 0) : 'DRAW_IDLE') + '_SPANS) / sizeof(' + (scenes.length ? sceneConst(scenes[0], 0) : 'DRAW_IDLE') + '_SPANS[0]);');
    L('  }');
    L('  g.fillScreen(' + (palette[0] ? palette[0].name : 'C_BG') + ');');
    L('  for (uint16_t i = 0; i < count; i++) {');
    L('    const RobotFaceSpan &s = spans[i];');
    L('    g.fillRect(s.x * ROBOT_FACE_CELL, s.y * ROBOT_FACE_CELL,');
    L('               s.w * ROBOT_FACE_CELL, ROBOT_FACE_CELL, s.color);');
    L('  }');
    L('}');
    L('');
    L('// face: 0=待机 1=开心 2=惊讶 3=困 4=睡 5=爱心（与现有固件 enum Face 一致）');
    L('// gaze: -1 看左 / 0 正视 / +1 看右；now: millis()');
    L('static void drawRobotFace(Adafruit_GFX &g, uint8_t face, int8_t gaze, uint32_t now) {');
    L('  static uint8_t lastArt = 255;');
    L('  static uint32_t blinkClock = 0;');
    L('  static uint8_t blinkOn = 0;');
    L('  uint8_t art;');
    L('  switch (face) {');
    L('    case 0: {');
    L('      uint32_t t = now - blinkClock;');
    L('      if (t > 3200UL) { blinkClock = now; blinkOn = 1; }');
    L('      else if (t > 3380UL) { blinkOn = 0; }');
    L('      art = blinkOn ? DRAW_BLINK : DRAW_IDLE;');
    L('      break;');
    L('    }');
    L('    case 1: art = DRAW_HAPPY; break;');
    L('    case 2: art = gaze < 0 ? DRAW_SURPRISED_L : (gaze > 0 ? DRAW_SURPRISED_R : DRAW_SURPRISED); break;');
    L('    case 3: art = DRAW_SLEEPY; break;');
    L('    case 4: art = DRAW_SLEEP; break;');
    L('    case 5: art = DRAW_LOVE; break;');
    L('    default: art = DRAW_IDLE;');
    L('  }');
    L('  if (art != lastArt) {');
    L('    drawRobotFaceBitmap(g, art);');
    L('    lastArt = art;');
    L('  }');
    L('}');
    L('');
    return lines.join('\n');
  }

  function stateToJSON(state) {
    return JSON.stringify({
      version: 1,
      palette: state.palette,
      scenes: state.scenes
    });
  }

  function stateFromJSON(text) {
    var o = JSON.parse(text);
    if (!o || !Array.isArray(o.scenes) || !Array.isArray(o.palette)) {
      throw new Error('文件格式不对：缺少 palette 或 scenes');
    }
    o.scenes.forEach(function (s) {
      if (!Array.isArray(s.cells) || s.cells.length !== CELLS) {
        throw new Error('场景「' + (s.name || '?') + '」的格子数据不是 40x32');
      }
    });
    return {
      version: 1,
      palette: o.palette,
      scenes: o.scenes
    };
  }

  var API = {
    COLS: COLS, ROWS: ROWS, SCALE: SCALE, CELLS: CELLS,
    SCENE_DEFS: SCENE_DEFS, ROLE_INDEX: ROLE_INDEX,
    hexToRgb565: hexToRgb565, rgb565ToHex: rgb565ToHex,
    defaultPalette: defaultPalette, defaultState: defaultState,
    blankGrid: blankGrid, spansFor: spansFor,
    generateHeader: generateHeader,
    stateToJSON: stateToJSON, stateFromJSON: stateFromJSON
  };

  if (typeof module !== 'undefined' && module.exports) {
    module.exports = API;
  } else {
    global.FaceCore = API;
  }
})(typeof window !== 'undefined' ? window : globalThis);
