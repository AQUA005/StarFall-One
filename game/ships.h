/*
 * ships.h  -  how the 6 ships and the 9 skins LOOK
 * Owner: Snigdha Chakma
 *
 * Every ship is built from a few "parts". A part is an array of points
 * for the RIGHT half only; drawShape() mirrors it to make the left half,
 * so both sides always match.
 *
 *   drawCenter(part) -> a part on the middle line (hull, cockpit)
 *   drawPair(part)   -> a part that comes in two (wings, fins)
 *
 * The right half is drawn a bit darker, so the light seems to come from the left.
 * Skins bolt extra parts onto the ship (fins, crystals, blades, a sun crown ...)
 */
#ifndef SHIPS_H
#define SHIPS_H

#include "game_state.h"

// number of points in a part array (each point = 2 floats)
#define POINTS(a) a, (int)(sizeof(a) / sizeof(float) / 2)

// ---------------- the ship parts (x, y pairs, right half) ----------------
const float ARROW_WING[]  = {2, -4, 14, 6, 26, 15, 26, 19, 17, 19, 8, 15, 2, 15};
const float ARROW_POD[]   = {4, 8, 11, 8, 11.5f, 20, 4, 21};
const float ARROW_HULL[]  = {0, -31, 3, -24, 6, -12, 8, 2, 8, 14, 6, 21, 0, 19};
const float ARROW_GLASS[] = {0, -21, 2.6f, -15, 2.6f, -8, 0, -6};
const float ARROW_TRIM[]  = {20, 13, 26, 16, 26, 18.5f, 20, 15.5f};

const float SWIFT_TAIL[]  = {3, 8, 11, 17, 12, 22, 3, 18};
const float SWIFT_WING[]  = {3, 0, 20, -9, 23, -7, 10, 10, 3, 11};
const float SWIFT_HULL[]  = {0, -33, 3, -23, 5, -8, 5.5f, 12, 4, 22, 0, 22};
const float SWIFT_GLASS[] = {0, -23, 2.2f, -17, 2.2f, -10, 0, -8};
const float SWIFT_TRIM[]  = {17, -6, 22, -8, 23, -6.5f, 18, -4};

const float NOVA_WING[]   = {5, -12, 15, -17, 24, -12, 28, 0, 25, 14, 20, 17, 18, 8, 14, 0, 6, 4};
const float NOVA_HULL[]   = {0, -25, 5, -17, 10, -8, 12, 3, 9, 14, 5, 20, 0, 20};
const float NOVA_GLASS[]  = {0, -22, 2.4f, -17, 0, -13};
const float NOVA_TRIM[]   = {24, -11, 27.5f, 0, 26, 0, 22.5f, -10};

const float AEGIS_ARMOR[] = {9, -10, 24, -5, 29, 6, 28, 16, 21, 21, 11, 19};
const float AEGIS_HULL[]  = {0, -25, 6, -21, 12, -9, 14, 8, 12, 21, 0, 23};
const float AEGIS_PROW[]  = {0, -19, 6, -15, 8, -7, 0, -10};
const float AEGIS_GLASS[] = {0, -8, 4, -5, 3.5f, 2, 0, 4};
const float AEGIS_TRIM[]  = {15, -2, 25, 1, 26, 4, 15, 1};

const float LANCE_FIN[]    = {3, 6, 15, 19, 16, 25, 4, 19};
const float LANCE_CANARD[] = {2.5f, -9, 10, -3, 10, 0, 3, -1};
const float LANCE_HULL[]   = {0, -42, 2, -28, 4, -12, 6, 6, 6, 16, 4, 23, 0, 23};
const float LANCE_GLASS[]  = {0, -12, 2.4f, -6, 2.4f, 1, 0, 3};
const float LANCE_TRIM[]   = {4.5f, -8, 6, -8, 7.5f, 12, 6, 12};

const float SERAPH_WING1[] = {4, -8, 16, -22, 33, -28, 25, -15, 11, -2};
const float SERAPH_WING2[] = {5, -1, 30, -5, 35, 1, 13, 8};
const float SERAPH_WING3[] = {5, 7, 24, 17, 22, 22, 6, 15};
const float SERAPH_HULL[]  = {0, -31, 4, -23, 7, -9, 8, 10, 6, 22, 0, 20};
const float SERAPH_GLASS[] = {0, -23, 2.4f, -16, 0, -11};

const float HIVE_POD[]   = {9, -4, 20, -9, 28, -1, 28, 14, 21, 21, 10, 16};
const float HIVE_BAY[]   = {17, -2, 24, -2, 24, 11, 17, 11};
const float HIVE_HULL[]  = {0, -28, 5, -22, 10, -10, 11, 8, 8, 20, 0, 22};
const float HIVE_GLASS[] = {0, -20, 2.6f, -14, 2.6f, -8, 0, -6};

const float ECLIPSE_WING[]  = {4, -6, 14, -20, 24, -31, 30, -27, 25, -10, 21, 5, 30, 19, 22, 22, 8, 10};
const float ECLIPSE_HULL[]  = {0, -27, 4, -18, 7, -4, 7, 12, 4, 22, 0, 20};
const float ECLIPSE_GLASS[] = {0, -19, 2.4f, -13, 0, -9};

// where things sit on each ship (used by skins and engines)
//                                  Arrow  Swift  Nova  Aegis  Lance  Seraph  Hive  Eclipse
const float SHIP_TIP_X[SHIP_COUNT]  = {26,    22,    27,   29,    16,    35,     28,   30};    // wing tip
const float SHIP_TIP_Y[SHIP_COUNT]  = {17,    -7,    2,    8,     22,    1,      6,    -27};
const float SHIP_NOSE[SHIP_COUNT]   = {-31,   -33,   -25,  -25,   -42,   -31,    -28,  -27};   // front
const float SHIP_TAIL[SHIP_COUNT]   = {21,    22,    20,   23,    23,    22,     22,   22};    // back
const float SHIP_BODY[SHIP_COUNT]   = {8,     5.5f,  12,   14,    6,     8,      11,   7};     // half width of the hull
const float SHIP_ENGINE_X[SHIP_COUNT] = {7.5f, 0,     0,    7,     0,     5,      6,    4};    // 0 = one engine in the middle
const float SHIP_COCKPIT[SHIP_COUNT]  = {-16,  -18,   -18,  -4,    -7,    -18,    -14,  -15};  // cockpit light

// ---------------- drawing helpers ----------------
float shipAlpha = 1;      // see-through amount for the whole ship
float shipShade = 0.22f;  // how much darker the right side is

void drawCenter(const float* pts, int n, float x, float y, float sx, float sy, const char* color) {
    setAlpha(shipAlpha);
    drawShape(pts, n, x, y, sx, sy, 0, color);
    setAlpha(shipAlpha * shipShade);
    drawShape(pts, n, x, y, sx, sy, 1, "#000000");
    setAlpha(shipAlpha);
}

void drawPair(const float* pts, int n, float x, float y, float sx, float sy, const char* color) {
    setAlpha(shipAlpha);
    drawShape(pts, n, x, y, sx, sy, 2, color);        // left
    drawShape(pts, n, x, y, sx, sy, 1, color);        // right
    setAlpha(shipAlpha * shipShade);
    drawShape(pts, n, x, y, sx, sy, 1, "#000000");    // right side in shadow
    setAlpha(shipAlpha);
}

// a glowing light (additive)
void shipLight(float x, float y, float size, const char* color, float alpha) {
    setBlend(1);
    drawSprite(S_GLOW, x, y, size, size, 0, alpha * shipAlpha, color);
    setBlend(0);
    setAlpha(shipAlpha);
}

// a 4-point shape (diamond) around (x, y)
void drawDiamond(float x, float y, float w, float h, const char* color) {
    drawTriangle(x, y - h, x - w, y, x + w, y, color);
    drawTriangle(x, y + h * 0.6f, x - w, y, x + w, y, color);
}

void drawEngine(float x, float y, float length, float width, const char* color) {
    float flicker = 1 + sinf(gameTime * 47 + x) * 0.12f;
    setBlend(1);
    drawSprite(S_FLAME, x, y + length * flicker * 0.5f, width * 2.2f, length * flicker, 0, 0.9f * shipAlpha, color);
    drawSprite(S_FLAME, x, y + length * 0.3f, width, length * 0.6f, 0, shipAlpha, "#ffffff");
    drawSprite(S_GLOW, x, y, width * 4, width * 4, 0, 0.6f * shipAlpha, color);
    setBlend(0);
}

// =============================================================
//  SKIN PARTS  (drawn behind the ship, or on top of the wings)
// =============================================================
void drawSkinBehind(int ship, int skin, float x, float y, float sx, float sy, const char* accent) {
    int style = skins[skin].style;
    float tx = SHIP_TIP_X[ship], ty = SHIP_TIP_Y[ship];

    if (style == STYLE_CROWN) {                              // Solar: a turning sun behind the ship
        setBlend(1);
        drawSprite(S_GLOW, x, y - 2 * sy, 100 * sx, 100 * sy, 0, 0.35f * shipAlpha, accent);
        for (int i = 0; i < 12; i++) {
            float a = gameTime * 0.4f + i * PI / 6;
            float r1 = 30 * sy, r2 = (i % 2 ? 38 : 45) * sy;
            float px = cosf(a + PI / 2) * 2.4f * sy, py = sinf(a + PI / 2) * 2.4f * sy;
            setAlpha(0.6f * shipAlpha);
            drawTriangle(x + cosf(a) * r1 + px, y + sinf(a) * r1 + py, x + cosf(a) * r1 - px, y + sinf(a) * r1 - py,
                         x + cosf(a) * r2, y + sinf(a) * r2, accent);
        }
        setAlpha(0.5f * shipAlpha);
        drawEllipseRing(x, y, 30 * sy, 30 * sy, 0, 1 * sy, accent);
        setBlend(0);
    }
    if (style == STYLE_BLADES) {                             // Aurora: long light blades from the wing tips
        setBlend(1);
        for (int side = -1; side <= 1; side += 2) {
            float bx = x + side * tx * sx, by = y + ty * sy;
            float wave = sinf(gameTime * 3 + side) * 3 * sx;
            setAlpha(0.8f * shipAlpha);
            drawTriangle(bx, by - 4 * sy, bx + side * 3 * sx, by, bx + side * 6 * sx + wave, by + 38 * sy, accent);
            drawTriangle(bx, by - 2 * sy, bx + side * 1.5f * sx, by, bx + side * 4 * sx + wave, by + 30 * sy, "#ffffff");
        }
        setAlpha(shipAlpha);
        setBlend(0);
    }
    if (style == STYLE_FINS) {                               // Ember: swept rear fins with hot tips
        float bw = SHIP_BODY[ship], t = SHIP_TAIL[ship];
        const float fin[] = {bw - 1, t - 13, bw + 10, t - 3, bw + 14, t + 7, bw + 2, t + 1};
        drawPair(POINTS(fin), x, y, sx, sy, "#3a3330");
        for (int side = -1; side <= 1; side += 2) {
            drawLine(x + side * (bw + 10) * sx, y + (t - 3) * sy, x + side * (bw + 14) * sx, y + (t + 7) * sy, 1.4f * sy, accent);
            shipLight(x + side * (bw + 14) * sx, y + (t + 7) * sy, 14 * sy, accent, 0.9f + 0.1f * sinf(gameTime * 20));
        }
    }
    if (style == STYLE_ORBS) {                               // Nebula: two energy orbs (the back half of the orbit)
        for (int i = 0; i < 2; i++) {
            float a = gameTime * 2.2f + i * PI;
            if (sinf(a) > 0) continue;                       // in front: drawn later
            shipLight(x + cosf(a) * 34 * sx, y + sinf(a) * 10 * sy, 18 * sy, accent, 0.8f);
        }
    }
}

void drawSkinOnWings(int ship, int skin, float x, float y, float sx, float sy, const char* accent) {
    int style = skins[skin].style;
    float tx = SHIP_TIP_X[ship], ty = SHIP_TIP_Y[ship], bw = SHIP_BODY[ship];
    float nose = SHIP_NOSE[ship], tail = SHIP_TAIL[ship];

    if (style == STYLE_ARMOR) {                              // Graphite: heavy plates on the wings
        float mx = (bw + tx) * 0.5f, my = (ty + tail) * 0.5f - 6;
        const float plate[] = {bw, my - 9, mx + 3, my - 6, mx + 5, my + 4, mx, my + 9, bw, my + 8};
        drawPair(POINTS(plate), x, y, sx, sy, "#202227");
        for (int side = -1; side <= 1; side += 2)
            drawLine(x + side * bw * sx, y + (my - 9) * sy, x + side * (mx + 3) * sx, y + (my - 6) * sy, 1.2f * sy, "#9aa0ad");
        const float gun[] = {bw + 1, nose + 14, bw + 3, nose + 14, bw + 3, nose + 30, bw + 1, nose + 30};
        drawPair(POINTS(gun), x, y, sx, sy, "#2c2f36");
    }
    if (style == STYLE_THORNS) {                             // Thorn: spines along the wings
        for (int i = 1; i <= 3; i++) {
            float k = i / 4.0f;
            float px = bw + (tx - bw) * k, py = (tail - 4) + (ty - tail + 4) * k;
            for (int side = -1; side <= 1; side += 2)
                drawTriangle(x + side * (px - 2) * sx, y + py * sy, x + side * (px + 2) * sx, y + py * sy,
                             x + side * (px + 4) * sx, y + (py + 8) * sy, accent);
        }
        for (int side = -1; side <= 1; side += 2)
            drawLine(x + side * bw * sx, y + (tail - 6) * sy, x + side * tx * sx, y + ty * sy, 1.3f * sy, accent);
    }
    if (style == STYLE_PRONGS) {                             // Viper: two fangs beside the nose
        const float fang[] = {bw - 1, nose + 26, bw + 2, nose + 6, bw + 4, nose + 1, bw + 5.5f, nose + 14, bw + 4, nose + 28};
        drawPair(POINTS(fang), x, y, sx, sy, "#2a302d");
        for (int side = -1; side <= 1; side += 2) shipLight(x + side * (bw + 4) * sx, y + (nose + 3) * sy, 10 * sy, accent, 0.9f);
    }
}

void drawSkinOnTop(int ship, int skin, float x, float y, float sx, float sy, const char* accent) {
    int style = skins[skin].style;
    float tx = SHIP_TIP_X[ship], ty = SHIP_TIP_Y[ship], nose = SHIP_NOSE[ship];

    if (style == STYLE_CRYSTAL) {                            // Glacier: ice crystals on the wing tips and nose
        for (int side = -1; side <= 1; side += 2) {
            float cx = x + side * tx * sx, cy = y + ty * sy;
            shipLight(cx, cy, 22 * sy, accent, 0.6f);
            drawDiamond(cx, cy - 2 * sy, 3.6f * sx, 10 * sy, accent);
            drawDiamond(cx, cy - 3 * sy, 1.6f * sx, 6 * sy, "#ffffff");
        }
        shipLight(x, y + (nose + 2) * sy, 18 * sy, accent, 0.7f);
        drawDiamond(x, y + (nose + 4) * sy, 2.6f * sx, 7 * sy, "#ffffff");
    }
    if (style == STYLE_ORBS) {                               // Nebula: orbs passing in front
        for (int i = 0; i < 2; i++) {
            float a = gameTime * 2.2f + i * PI;
            if (sinf(a) <= 0) continue;
            float ox = x + cosf(a) * 34 * sx, oy = y + sinf(a) * 10 * sy;
            shipLight(ox, oy, 24 * sy, accent, 0.9f);
            drawCircle(ox, oy, 2.6f * sy, "#ffffff");
        }
        for (int side = -1; side <= 1; side += 2) {
            drawCircle(x + side * tx * sx, y + ty * sy, 3.2f * sy, "#2a2633");
            shipLight(x + side * tx * sx, y + ty * sy, 12 * sy, accent, 0.9f);
        }
    }
    if (style == STYLE_CROWN) {                              // Solar: crown spikes at the nose
        for (int i = -1; i <= 1; i++)
            drawTriangle(x + (i * 4 - 1.6f) * sx, y + (nose + 9 - (i == 0 ? 0 : 2)) * sy, x + (i * 4 + 1.6f) * sx, y + (nose + 9 - (i == 0 ? 0 : 2)) * sy,
                         x + i * 5 * sx, y + (nose - (i == 0 ? 6 : 1)) * sy, accent);
        shipLight(x, y + (nose - 2) * sy, 20 * sy, accent, 0.8f);
    }
}

// =============================================================
//  THE SHIPS
// =============================================================
// x, y = center, s = size (1 = in-game), tilt = leaning while steering (-1 .. 1)
void drawShip(int ship, int skin, float x, float y, float s, float tilt, bool engines, float alpha) {
    shipAlpha = alpha;
    shipShade = clampf(0.22f + tilt * 0.14f, 0.05f, 0.4f);
    float sx = s * (1 - fabsf(tilt) * 0.18f), sy = s;
    string accentStr = accentFor(skin);
    const char* accent = accentStr.c_str();
    const char* hull = skins[skin].hull;
    const char* wing = skins[skin].wing;
    const char* dark = "#1c1f25";
    const char* glass = "#0a0c10";
    const char* gold = "#ffd36a";
    if (ship == SHIP_SERAPH && skin == SKIN_CLASSIC) { hull = "#fbf3df"; wing = "#d9b25a"; }   // golden by default
    if (ship == SHIP_ECLIPSE && skin == SKIN_CLASSIC) { hull = "#4a4460"; wing = "#26222f"; }  // dark violet by default

    // 1) engine fire (under everything)
    if (engines) {
        float ex = SHIP_ENGINE_X[ship], ey = SHIP_TAIL[ship] * sy + 1;
        float len = (ship == SHIP_SWIFT ? 32 : 24) * s, wid = (ship == SHIP_AEGIS ? 7 : 6) * s;
        if (ex == 0) drawEngine(x, y + ey, len * 1.15f, wid * 1.2f, accent);
        else { drawEngine(x - ex * sx, y + ey, len, wid, accent); drawEngine(x + ex * sx, y + ey, len, wid, accent); }
    }
    setAlpha(alpha);

    // 2) skin parts that sit behind the ship
    drawSkinBehind(ship, skin, x, y, sx, sy, accent);

    // 3) wings, skin parts on the wings, then the hull and cockpit
    if (ship == SHIP_ARROW) {
        drawPair(POINTS(ARROW_WING), x, y, sx, sy, wing);
        drawPair(POINTS(ARROW_POD), x, y, sx, sy, dark);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(ARROW_HULL), x, y, sx, sy, hull);
        drawPair(POINTS(ARROW_TRIM), x, y, sx, sy, accent);
        drawCenter(POINTS(ARROW_GLASS), x, y, sx, sy, glass);
        drawLine(x, y - 2 * sy, x, y + 14 * sy, 1 * s, "#8d939e");
    } else if (ship == SHIP_SWIFT) {
        drawPair(POINTS(SWIFT_TAIL), x, y, sx, sy, wing);
        drawPair(POINTS(SWIFT_WING), x, y, sx, sy, wing);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(SWIFT_HULL), x, y, sx, sy, hull);
        drawPair(POINTS(SWIFT_TRIM), x, y, sx, sy, accent);
        drawCenter(POINTS(SWIFT_GLASS), x, y, sx, sy, glass);
        drawLine(x - 3 * sx, y + 4 * sy, x - 3 * sx, y + 16 * sy, 1 * s, accent);
        drawLine(x + 3 * sx, y + 4 * sy, x + 3 * sx, y + 16 * sy, 1 * s, accent);
    } else if (ship == SHIP_NOVA) {
        drawPair(POINTS(NOVA_WING), x, y, sx, sy, wing);
        drawPair(POINTS(NOVA_TRIM), x, y, sx, sy, accent);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(NOVA_HULL), x, y, sx, sy, hull);
        drawCenter(POINTS(NOVA_GLASS), x, y, sx, sy, glass);
        float pulse = 0.85f + 0.15f * sinf(gameTime * 6);       // the reactor core
        drawCircle(x, y + 2 * sy, 7.5f * sy, dark);
        drawEllipseRing(x, y + 2 * sy, 7.5f * sy, 7.5f * sy, 0, 1.2f * sy, accent);
        shipLight(x, y + 2 * sy, 26 * sy * pulse, accent, 0.95f);
        drawCircle(x, y + 2 * sy, 3 * sy, "#ffffff");
    } else if (ship == SHIP_AEGIS) {
        drawPair(POINTS(AEGIS_ARMOR), x, y, sx, sy, wing);
        drawPair(POINTS(AEGIS_TRIM), x, y, sx, sy, accent);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(AEGIS_HULL), x, y, sx, sy, hull);
        drawCenter(POINTS(AEGIS_PROW), x, y, sx, sy, dark);
        drawCenter(POINTS(AEGIS_GLASS), x, y, sx, sy, glass);
        drawLine(x - 9 * sx, y + 8 * sy, x + 9 * sx, y + 8 * sy, 1 * s, "#8d939e");
        drawLine(x - 8 * sx, y + 14 * sy, x + 8 * sx, y + 14 * sy, 1 * s, "#8d939e");
    } else if (ship == SHIP_LANCE) {
        drawPair(POINTS(LANCE_FIN), x, y, sx, sy, wing);
        drawPair(POINTS(LANCE_CANARD), x, y, sx, sy, wing);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(LANCE_HULL), x, y, sx, sy, hull);
        drawPair(POINTS(LANCE_TRIM), x, y, sx, sy, accent);
        drawCenter(POINTS(LANCE_GLASS), x, y, sx, sy, glass);
        shipLight(x, y - 40 * sy, 12 * sy, accent, 0.8f);             // the beam lens at the tip
    } else if (ship == SHIP_HIVE) {
        // HIVE: a small carrier with two drone bays
        drawPair(POINTS(HIVE_POD), x, y, sx, sy, wing);
        drawPair(POINTS(HIVE_BAY), x, y, sx, sy, dark);
        for (int side = -1; side <= 1; side += 2)
            for (int k = 0; k < 3; k++) shipLight(x + side * 20.5f * sx, y + (1 + k * 4) * sy, 6 * sy, accent, 0.9f);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(HIVE_HULL), x, y, sx, sy, hull);
        drawCenter(POINTS(HIVE_GLASS), x, y, sx, sy, glass);
        drawLine(x - 6 * sx, y + 4 * sy, x + 6 * sx, y + 4 * sy, 1 * s, "#8d939e");
        drawLine(x - 6 * sx, y + 10 * sy, x + 6 * sx, y + 10 * sy, 1 * s, "#8d939e");
    } else if (ship == SHIP_ECLIPSE) {
        // ECLIPSE: forward-swept dark wings around a black sun
        setBlend(1);
        drawSprite(S_GLOW, x, y + 2 * sy, 70 * sy, 70 * sy, 0, 0.7f * alpha, accent);
        setBlend(0);
        setAlpha(alpha);
        drawPair(POINTS(ECLIPSE_WING), x, y, sx, sy, wing);
        for (int side = -1; side <= 1; side += 2)
            drawLine(x + side * 14 * sx, y - 20 * sy, x + side * 30 * sx, y - 27 * sy, 1.3f * s, accent);
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(ECLIPSE_HULL), x, y, sx, sy, hull);
        drawCenter(POINTS(ECLIPSE_GLASS), x, y, sx, sy, glass);
        drawCircle(x, y + 2 * sy, 8 * sy, "#030304");                   // the black sun
        drawEllipseRing(x, y + 2 * sy, 8 * sy, 8 * sy, 0, 1.6f * sy, "#ffffff");
    } else {
        // SERAPH: three pairs of blade wings, gold trim and a halo
        float flap = sinf(gameTime * 2.5f) * 1.5f * sy;
        drawPair(POINTS(SERAPH_WING1), x, y + flap, sx, sy, wing);
        drawPair(POINTS(SERAPH_WING2), x, y, sx, sy, wing);
        drawPair(POINTS(SERAPH_WING3), x, y - flap, sx, sy, wing);
        for (int side = -1; side <= 1; side += 2) {
            drawLine(x + side * 4 * sx, y - 8 * sy + flap, x + side * 33 * sx, y - 28 * sy + flap, 1.4f * s, gold);
            drawLine(x + side * 5 * sx, y - 1 * sy, x + side * 35 * sx, y + 1 * sy, 1.2f * s, gold);
        }
        drawSkinOnWings(ship, skin, x, y, sx, sy, accent);
        drawCenter(POINTS(SERAPH_HULL), x, y, sx, sy, hull);
        drawCenter(POINTS(SERAPH_GLASS), x, y, sx, sy, glass);
        drawTriangle(x, y - 8 * sy, x - 3 * sx, y + 2 * sy, x + 3 * sx, y + 2 * sy, gold);
        setBlend(1);                                                   // the halo
        drawEllipseRing(x, y - 39 * sy, 11 * sx, 3.2f * sy, 0, 2 * s, gold);
        drawSprite(S_GLOW, x, y - 39 * sy, 36 * sx, 16 * sy, 0, 0.6f * alpha, gold);
        setBlend(0);
        setAlpha(alpha);
    }

    // 4) a light in the cockpit, then skin parts on top
    shipLight(x, y + SHIP_COCKPIT[ship] * sy, 9 * sy, accent, 0.9f);
    drawSkinOnTop(ship, skin, x, y, sx, sy, accent);
    setAlpha(1);
}

#endif
