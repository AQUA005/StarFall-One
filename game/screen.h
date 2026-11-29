/*
 * screen.h  -  the bridge between C++ and the web page
 * Owner: Md Asif
 *
 * The browser can't show C++ graphics by itself, so these small
 * functions are written in JavaScript (inside EM_JS) and our C++
 * code just CALLS them like normal functions.
 *
 *   C++ (game.cpp)  = the brain: rules, data structures, movement
 *   this file       = the paint brush + speaker + storage
 *
 * EM_JS(return type, name, (parameters), { JavaScript code })
 */
#ifndef SCREEN_H
#define SCREEN_H

#include <emscripten.h>
#include <string>

// ---------------- drawing ----------------
EM_JS(void, clearScreen, (const char* color), {
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.fillStyle = UTF8ToString(color);
    ctx.fillRect(0, 0, ctx.canvas.width, ctx.canvas.height);
    ctx.setTransform(window.DPR, 0, 0, window.DPR, 0, 0);
});

// move everything drawn after this by (x, y) - used for the play area and screen shake
EM_JS(void, beginView, (float x, float y), {
    ctx.save();
    ctx.translate(x, y);
});

EM_JS(void, endView, (), {
    ctx.restore();
});

EM_JS(void, drawCircle, (float x, float y, float r, const char* color), {
    ctx.fillStyle = UTF8ToString(color);
    ctx.beginPath();
    ctx.arc(x, y, r, 0, Math.PI * 2);
    ctx.fill();
});

EM_JS(void, drawRing, (float x, float y, float r, float lineWidth, const char* color), {
    ctx.strokeStyle = UTF8ToString(color);
    ctx.lineWidth = lineWidth;
    ctx.beginPath();
    ctx.arc(x, y, r, 0, Math.PI * 2);
    ctx.stroke();
});

EM_JS(void, drawRect, (float x, float y, float w, float h, const char* color), {
    ctx.fillStyle = UTF8ToString(color);
    ctx.fillRect(x, y, w, h);
});

// rounded rectangle. filled = 1 -> solid, filled = 0 -> outline only
EM_JS(void, drawRoundRect, (float x, float y, float w, float h, float r, float lineWidth, const char* color, int filled), {
    ctx.beginPath();
    if (ctx.roundRect) ctx.roundRect(x, y, w, h, r); else ctx.rect(x, y, w, h);
    if (filled) { ctx.fillStyle = UTF8ToString(color); ctx.fill(); }
    else { ctx.strokeStyle = UTF8ToString(color); ctx.lineWidth = lineWidth; ctx.stroke(); }
});

EM_JS(void, drawLine, (float x1, float y1, float x2, float y2, float lineWidth, const char* color), {
    ctx.strokeStyle = UTF8ToString(color);
    ctx.lineWidth = lineWidth;
    ctx.lineCap = "round";
    ctx.beginPath();
    ctx.moveTo(x1, y1);
    ctx.lineTo(x2, y2);
    ctx.stroke();
});

EM_JS(void, drawTriangle, (float x1, float y1, float x2, float y2, float x3, float y3, const char* color), {
    ctx.fillStyle = UTF8ToString(color);
    ctx.beginPath();
    ctx.moveTo(x1, y1);
    ctx.lineTo(x2, y2);
    ctx.lineTo(x3, y3);
    ctx.closePath();
    ctx.fill();
});

// align: 0 left, 1 center, 2 right.  weight: 400 normal ... 700 bold
EM_JS(void, drawTextRaw, (const char* text, float x, float y, float size, const char* color, int align, int weight, float spacing), {
    ctx.font = weight + " " + size + "px -apple-system, BlinkMacSystemFont, 'SF Pro Display', 'Helvetica Neue', system-ui, sans-serif";
    ctx.textAlign = align == 0 ? "left" : (align == 1 ? "center" : "right");
    ctx.textBaseline = "middle";
    if ("letterSpacing" in ctx) ctx.letterSpacing = spacing + "px";
    ctx.fillStyle = UTF8ToString(color);
    ctx.fillText(UTF8ToString(text), x, y);
    if ("letterSpacing" in ctx) ctx.letterSpacing = "0px";
});

EM_JS(void, setAlpha, (float alpha), {
    ctx.globalAlpha = alpha;
});

// a pre-drawn glowing picture (bullet, glow, flame, crystal ...) made once by the page.
// id = which picture, w/h = size, rot = rotation in radians, color = its glow color
EM_JS(void, drawSprite, (int id, float x, float y, float w, float h, float rot, float alpha, const char* color), {
    var img = window.getSprite(id, UTF8ToString(color));
    ctx.globalAlpha = alpha;
    if (rot === 0) {
        ctx.drawImage(img, x - w / 2, y - h / 2, w, h);
    } else {
        ctx.save();
        ctx.translate(x, y);
        ctx.rotate(rot);
        ctx.drawImage(img, -w / 2, -h / 2, w, h);
        ctx.restore();
    }
    ctx.globalAlpha = 1;
});

// fills a shape made of points (x0, y0, x1, y1, ...) stored in a C++ array.
// The points are one HALF of a ship part (the right side). mode:
//   0 = mirror it to make the whole part, 1 = only the right half, 2 = only the left half
// Every point is moved to (cx + x * sx, cy + y * sy).
EM_JS(void, drawShape, (const float* pts, int count, float cx, float cy, float sx, float sy, int mode, const char* color), {
    var p = pts >> 2;                     // where the floats start in C++ memory
    ctx.fillStyle = UTF8ToString(color);
    ctx.beginPath();
    var side = mode == 2 ? -1 : 1;
    for (var i = 0; i < count; i++) {
        var x = cx + HEAPF32[p + i * 2] * sx * side, y = cy + HEAPF32[p + i * 2 + 1] * sy;
        if (i == 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    }
    if (mode == 0) {                      // walk back along the mirrored (left) side
        for (var j = count - 1; j >= 0; j--) ctx.lineTo(cx - HEAPF32[p + j * 2] * sx, cy + HEAPF32[p + j * 2 + 1] * sy);
    }
    ctx.closePath();
    ctx.fill();
});

// draws a small picture icon (power-ups). id = which icon, size = width in pixels
EM_JS(void, drawIcon, (int id, float x, float y, float size, const char* color, float alpha), {
    if (!window.iconPath) return;
    var path = window.iconPath(id);
    ctx.save();
    ctx.globalAlpha = alpha;
    ctx.translate(x - size / 2, y - size / 2);
    ctx.scale(size / 24, size / 24);      // icons are drawn on a 24 x 24 grid
    ctx.fillStyle = UTF8ToString(color);
    ctx.fill(path, "evenodd");           // "evenodd" lets icons have holes (rings)
    ctx.restore();
});

// additive = 1 -> colors ADD together and glow like light. 0 -> normal painting
EM_JS(void, setBlend, (int additive), {
    ctx.globalCompositeOperation = additive ? "lighter" : "source-over";
});

EM_JS(void, drawEllipseRing, (float x, float y, float rx, float ry, float rot, float lineWidth, const char* color), {
    ctx.strokeStyle = UTF8ToString(color);
    ctx.lineWidth = lineWidth;
    ctx.beginPath();
    ctx.ellipse(x, y, rx, ry, rot, 0, Math.PI * 2);
    ctx.stroke();
});

// ---------------- music ----------------
// 0 = off, 1 = menu, 2 = game, 3 = boss
EM_JS(void, setMusic, (int mode), {
    if (window.music) window.music(mode);
});

// ---------------- sound + vibration ----------------
EM_JS(void, playSound, (int id), {
    if (window.sfx) window.sfx(id);
});

EM_JS(void, vibrate, (int ms), {
    var ready = !navigator.userActivation || navigator.userActivation.hasBeenActive;   // only after the first tap
    try { if (navigator.vibrate && ready) navigator.vibrate(ms); } catch (e) {}
});

// ---------------- saving (browser storage) ----------------
EM_JS(void, saveNumber, (const char* key, int value), {
    try { localStorage.setItem("starfall5_" + UTF8ToString(key), String(value)); } catch (e) {}
});

EM_JS(int, loadNumber, (const char* key, int defaultValue), {
    try {
        var v = localStorage.getItem("starfall5_" + UTF8ToString(key));
        return v === null ? defaultValue : (parseInt(v) || 0);
    } catch (e) { return defaultValue; }
});

// C++-friendly helpers that take std::string
inline void drawText(std::string text, float x, float y, float size, const char* color,
                     int align, int weight = 600, float spacing = 0) {
    drawTextRaw(text.c_str(), x, y, size, color, align, weight, spacing);
}
inline void saveValue(std::string key, int value) { saveNumber(key.c_str(), value); }
inline int loadValue(std::string key, int defaultValue) { return loadNumber(key.c_str(), defaultValue); }

#endif
