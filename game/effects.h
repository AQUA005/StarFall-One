/*
 * effects.h  -  explosions, particles, warp speed and the space backgrounds
 * Owner: Snigdha Chakma
 *
 *   particles[]  -> fixed-size array; free slots are reused
 */
#ifndef EFFECTS_H
#define EFFECTS_H

#include "game_state.h"

// =============================================================
//  PARTICLES
// =============================================================
void addParticle(int kind, float x, float y, float vx, float vy, float life, float size, const char* color) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].active) continue;            // find a free slot in the array
        Particle& p = particles[i];
        p.kind = kind;
        p.x = x;
        p.y = y;
        p.vx = vx;
        p.vy = vy;
        p.life = life;
        p.maxLife = life;
        p.size = size;
        p.rot = randFloat(0, 6.28f);
        p.spin = randFloat(-9, 9);
        p.color = color;
        p.active = true;
        return;
    }
}

void spawnSparks(float x, float y, int count, float speed, const char* color) {
    for (int i = 0; i < count; i++) {
        float a = randFloat(0, 2 * PI);
        float s = randFloat(speed * 0.3f, speed);
        addParticle(P_SPARK, x, y, cosf(a) * s, sinf(a) * s, randFloat(0.25f, 0.6f), randFloat(2, 3.5f), color);
    }
}

// a full explosion: flash, fireball, two shockwaves, flying debris, embers, smoke
void spawnExplosion(float x, float y, float size, const char* color) {
    addParticle(P_DOT, x, y, 0, 0, 0.12f, size * 1.6f, WHITE);                  // flash
    addParticle(P_FIRE, x, y, 0, 0, 0.5f, size * 0.7f, color);                 // fireball
    addParticle(P_RING, x, y, 0, 0, 0.5f, size * 0.35f, color);                // shockwave
    addParticle(P_RING, x, y, 0, 0, 0.28f, size * 0.2f, WHITE);                // fast inner ring
    int debris = 3 + (int)(size * 0.14f);
    for (int i = 0; i < debris; i++) {                                         // tumbling pieces
        float a = randFloat(0, 2 * PI), s = randFloat(120, 260 + size * 4);
        addParticle(P_DEBRIS, x, y, cosf(a) * s, sinf(a) * s, randFloat(0.5f, 0.95f), randFloat(3, 4 + size * 0.08f), i % 3 ? "#d9dce4" : WHITE);
    }
    spawnSparks(x, y, (int)(8 + size * 0.6f), 200 + size * 9, color);         // embers
    for (int i = 0; i < 4 + (int)(size * 0.2f); i++) {                         // glowing bits
        float a = randFloat(0, 2 * PI), s = randFloat(40, 140 + size * 3);
        addParticle(P_DOT, x, y, cosf(a) * s, sinf(a) * s, randFloat(0.3f, 0.7f), randFloat(2, 4), color);
    }
    if (size > 30)                                                              // big ones: sparkles
        for (int i = 0; i < 5; i++) {
            float a = randFloat(0, 2 * PI), s = randFloat(60, 200);
            addParticle(P_STAR, x, y, cosf(a) * s, sinf(a) * s, randFloat(0.5f, 0.9f), randFloat(8, 14), color);
        }
    for (int i = 0; i < 2 + (int)(size * 0.08f); i++)                          // smoke
        addParticle(P_SMOKE, x + randFloat(-6, 6), y + randFloat(-6, 6), randFloat(-25, 25), randFloat(-25, 25),
                    randFloat(0.6f, 1.1f), size * 1.6f, GREY);
}

void spawnOreParticles(float x, float y, int count) {
    for (int i = 0; i < count; i++) {
        float a = randFloat(0, 2 * PI);
        addParticle(P_ORE, x, y, cosf(a) * 280, sinf(a) * 280, 2.5f, 7, ORE_COLOR);
    }
}

void updateParticles(float dt) {
    float hudX = fieldW - 92, hudY = safeTop + 26;
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle& p = particles[i];
        if (!p.active) continue;
        if (p.kind == P_ORE) {                         // fly to the ore counter
            if (p.maxLife - p.life > 0.35f) {
                float dx = hudX - p.x, dy = hudY - p.y;
                float d = sqrtf(dx * dx + dy * dy) + 0.01f;
                p.vx += dx / d * 2600 * dt;
                p.vy += dy / d * 2600 * dt;
                if (d < 16) { p.active = false; sound(10); continue; }
            }
            p.vx *= 0.9f;
            p.vy *= 0.9f;
        } else if (p.kind == P_RING) {
            p.size += 560 * dt;
        } else if (p.kind == P_FIRE) {
            p.size += p.size * 2.2f * dt;
        } else if (p.kind == P_SMOKE) {
            p.size += 30 * dt;
            p.vx *= 0.95f;
            p.vy *= 0.95f;
        } else if (p.kind == P_SPARK) {
            p.vx *= 0.94f;
            p.vy = p.vy * 0.94f + 160 * dt;            // embers fall a little
        } else {
            p.vx *= 0.94f;
            p.vy *= 0.94f;
        }
        p.rot += p.spin * dt;
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        p.life -= dt;
        if (p.life <= 0) p.active = false;
    }
}

void drawParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {          // smoke and debris: normal paint
        Particle& p = particles[i];
        if (!p.active) continue;
        float a = p.life / p.maxLife;
        if (p.kind == P_SMOKE) drawSprite(S_CLOUD, p.x, p.y, p.size, p.size, 0, a * 0.35f, "#6b6b75");
        if (p.kind == P_DEBRIS) {
            setAlpha(fminf(1, a * 1.6f));
            float s = p.size;
            drawTriangle(p.x + cosf(p.rot) * s, p.y + sinf(p.rot) * s,
                         p.x + cosf(p.rot + 2.3f) * s * 0.7f, p.y + sinf(p.rot + 2.3f) * s * 0.7f,
                         p.x + cosf(p.rot + 4.1f) * s * 0.8f, p.y + sinf(p.rot + 4.1f) * s * 0.8f, p.color);
            setAlpha(1);
        }
    }
    setBlend(1);                                       // the rest glows (additive light)
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle& p = particles[i];
        if (!p.active || p.kind == P_SMOKE || p.kind == P_DEBRIS) continue;
        float a = p.life / p.maxLife;
        if (p.kind == P_DOT) {
            drawSprite(S_GLOW, p.x, p.y, p.size * 4, p.size * 4, 0, a, p.color);
        } else if (p.kind == P_FIRE) {
            drawSprite(S_GLOW, p.x, p.y, p.size * 3.2f, p.size * 3.2f, 0, a * 0.9f, p.color);
            drawSprite(S_GLOW, p.x, p.y, p.size * 1.6f * a, p.size * 1.6f * a, 0, a, WHITE);
        } else if (p.kind == P_SPARK) {
            float rot = atan2f(p.vy, p.vx) + PI / 2;
            drawSprite(S_SPARK, p.x, p.y, p.size * 1.4f, p.size * 7, rot, a, p.color);
        } else if (p.kind == P_RING) {
            drawSprite(S_RING, p.x, p.y, p.size * 2, p.size * 2, 0, a * 0.9f, p.color);
        } else if (p.kind == P_STAR) {
            drawSprite(S_STAR, p.x, p.y, p.size * a, p.size * a, p.rot, a, p.color);
        } else if (p.kind == P_ORE) {
            drawSprite(S_ORE, p.x, p.y, 16, 16, gameTime * 4, 1, ORE_COLOR);
        }
    }
    setBlend(0);
}

// =============================================================
//  STARS, CLOUDS, PLANETS, WARP SPEED
// =============================================================
const char* CLOUD_TINTS[3] = {"#8f97a8", "#b4bac6", "#6c7385"};   // soft grey dust (black and white theme)

void initBackground() {
    for (int i = 0; i < STAR_COUNT; i++) {
        stars[i].x = randFloat(0, 1);
        stars[i].y = randFloat(0, 2000);
        stars[i].speed = randFloat(15, 160);        // fast stars look closer (parallax)
        stars[i].size = 0.4f + stars[i].speed / 110;
    }
    for (int i = 0; i < CLOUD_COUNT; i++) {
        clouds[i].x = randFloat(0, 1);
        clouds[i].y = randFloat(-400, 1600);
        clouds[i].size = randFloat(320, 640);
        clouds[i].speed = randFloat(8, 22);
        clouds[i].alpha = randFloat(0.03f, 0.07f);
        clouds[i].tint = rand() % 3;
    }
}

// 0..1, rises and falls during a hyperspace jump
float warpAmount() {
    if (warpTimer <= 0) return 0;
    return sinf(PI * (1 - warpTimer / 2.4f));
}

void updateBackground(float dt) {
    // how fast the stars should fly right now
    float target = 1.0f;
    if (state == ST_MENU) target = 0.35f;
    if (state == ST_PLAYING) {
        if (player.burstTimer > 0) target = 2.2f;
        if (player.ascendTimer > 0 || player.dodgeTimer > 0) target = 3.6f;
        target += warpAmount() * 11;
    }
    if (state == ST_PAUSED) target = 0;
    starBoost += (target - starBoost) * fminf(1, dt * 3);   // smooth speed-up and slow-down
    if (warpTimer > 0) warpTimer -= dt;

    for (int i = 0; i < STAR_COUNT; i++) {
        stars[i].y += stars[i].speed * starBoost * dt;
        while (stars[i].y > screenH) {
            stars[i].y -= screenH + 10;
            stars[i].x = randFloat(0, 1);
        }
    }
    for (int i = 0; i < CLOUD_COUNT; i++) {
        clouds[i].y += clouds[i].speed * (0.4f + starBoost * 0.6f) * dt;
        if (clouds[i].y - clouds[i].size > screenH) {
            clouds[i].y = -clouds[i].size;
            clouds[i].x = randFloat(0, 1);
            clouds[i].tint = rand() % 3;
        }
    }
    meteorTimer -= dt;                                         // shooting stars
    if (meteorTimer <= 0) {
        meteorX = randFloat(screenW * 0.3f, screenW * 1.1f);
        meteorY = randFloat(-40, screenH * 0.35f);
        meteorTimer = randFloat(2.5f, 5.5f);
    }
    meteorX -= 760 * dt;
    meteorY += 400 * dt;
}

void drawStars() {
    float stretch = clampf((starBoost - 1) * 10, 0, 120);
    if (stretch > 1) setBlend(1);
    for (int i = 0; i < STAR_COUNT; i++) {
        float x = stars[i].x * screenW;
        float s = stars[i].size;
        float twinkle = 0.75f + 0.25f * sinf(gameTime * 2 + i);
        setAlpha(fminf(1, (0.2f + s * 0.35f) * twinkle * (1 + stretch * 0.01f)));
        if (stretch > 1) drawLine(x, stars[i].y, x, stars[i].y - stretch * s, s * (1 + stretch * 0.006f), WHITE);
        else drawCircle(x, stars[i].y, s * 0.8f, WHITE);
    }
    setAlpha(1);
    setBlend(0);
}

void drawClouds(float strength) {
    setBlend(1);
    for (int i = 0; i < CLOUD_COUNT; i++) {
        Cloud& c = clouds[i];
        drawSprite(S_CLOUD, c.x * screenW, c.y, c.size * 1.6f, c.size, 0, c.alpha * strength, CLOUD_TINTS[c.tint]);
    }
    setBlend(0);
}

void drawMeteor() {
    if (meteorX < -300 || meteorY > screenH + 200) return;
    setBlend(1);
    float rot = atan2f(400, -760) + PI / 2;
    drawSprite(S_SPARK, meteorX + 60, meteorY - 32, 4, 150, rot, 0.7f, "#ffffff");
    drawSprite(S_GLOW, meteorX, meteorY, 26, 26, 0, 0.9f, "#ffffff");
    setBlend(0);
}

void drawPlanet(float x, float y, float r, float rimAlpha) {
    setBlend(1);
    drawSprite(S_GLOW, x, y - r * 0.15f, r * 2.9f, r * 2.9f, 0, rimAlpha, "#dfe6f2");
    setBlend(0);
    drawCircle(x, y, r, "#030304");
    setAlpha(fminf(1, rimAlpha * 1.8f));
    drawRing(x, y, r, 1.5f, "#f2f5fa");
    setAlpha(1);
}

// ---------------- the menu: HORIZON (black and white, animated) ----------------
void drawMenuScene() {
    drawClouds(1.4f);
    drawStars();
    float t = gameTime;
    float R = fmaxf(screenW, screenH) * 0.95f;
    float px = screenW * 0.5f, py = screenH + R * 0.62f + sinf(t * 0.4f) * 4;   // the planet breathes up and down

    // the planet: a black disc with a soft white glow around its edge
    float rim = 0.32f + 0.06f * sinf(t * 0.8f);
    drawPlanet(px, py, R, rim);

    // a slow light sweeping along the edge
    setBlend(1);
    float sweep = -PI / 2 + sinf(t * 0.25f) * 0.5f;
    drawSprite(S_GLOW, px + cosf(sweep) * R, py + sinf(sweep) * R, 380, 60, sweep + PI / 2, 0.35f, "#ffffff");
    setBlend(0);

    // two thin rings with dust moving along them
    setAlpha(0.35f);
    drawEllipseRing(px, py, R * 1.45f, R * 0.16f, -0.1f, 1.2f, "#e6ebf5");
    drawEllipseRing(px, py, R * 1.6f, R * 0.18f, -0.1f, 0.6f, "#e6ebf5");
    setAlpha(1);
    setBlend(1);
    for (int i = 0; i < 46; i++) {
        float a = t * (0.05f + (i % 4) * 0.012f) + i * 0.41f;
        float rx = R * (1.45f + (i % 3) * 0.06f), ry = R * (0.16f + (i % 3) * 0.008f);
        float ex = cosf(a) * rx, ey = sinf(a) * ry;
        float x = px + ex * cosf(-0.1f) - ey * sinf(-0.1f);
        float y = py + ex * sinf(-0.1f) + ey * cosf(-0.1f);
        if (y > screenH + 10 || x < -10 || x > screenW + 10) continue;
        drawSprite(S_GLOW, x, y, 8, 8, 0, sinf(a) > 0 ? 0.85f : 0.3f, "#ffffff");
    }
    // a few bright twinkling stars
    for (int i = 0; i < 6; i++) {
        float x = stars[i * 7].x * screenW, y = stars[i * 7].y * 0.6f;
        float tw = 0.5f + 0.5f * sinf(t * 1.7f + i * 1.3f);
        drawSprite(S_STAR, x, y, 16 * tw + 5, 16 * tw + 5, 0, 0.8f, "#ffffff");
    }
    setBlend(0);
    drawMeteor();
}

// ---------------- the in-game moving background ----------------
// (no planets, no tunnel: just stars that stretch into lines when you go fast)
void drawGameBackground() {
    drawClouds(1.0f);
    drawStars();
    drawMeteor();
}

#endif
