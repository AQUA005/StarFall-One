/*
 * =============================================================
 *   STARFALL ONE  -  game.cpp   (C++ compiled to run in a browser)
 *   Owner: Md Asif
 *   CSE Data Structures Project
 * =============================================================
 *
 *  A vertical space shooter. Your ship flies up through space; you
 *  steer LEFT and RIGHT and it shoots by itself.
 *
 *   SKILL (Q)  -> each ship's own power move, with a cooldown
 *   BURST (E)  -> charges while you deal damage, then summons minions
 *   GATES      -> two buffs float down; fly through the one you want
 *   BOSSES     -> drop glowing ORE: upgrades + spins on the star banner
 *
 *  Files (all included into this one):
 *   data_structures.h -> linked lists, queue, stack, shuffle, insertion sort
 *   progress.h        -> ore, upgrades, ships, spins, settings, saving
 *   game_state.h      -> shared structs and variables
 *   effects.h         -> particles, explosions, moving backgrounds
 *   player.h          -> ships, skills, bursts, minions
 *   enemies.h         -> 12 enemy types and 5 bosses
 *   level.h           -> the level plan (queue) and buff gates
 *   screen.h          -> drawing / sound / storage bridge to the browser
 * =============================================================
 */

#include <ctime>
#include "game_state.h"
#include "effects.h"
#include "player.h"
#include "enemies.h"
#include "level.h"
#include "abilities.h"

// =============================================================
//  BULLETS  (linked list, insert at front)
// =============================================================
void shoot(float x, float y, float angle, float speed, int damage, int pierce, float radius, bool fromEnemy, int kind) {
    Bullet b;
    b.x = x;
    b.y = y;
    b.vx = cosf(angle) * speed;
    b.vy = sinf(angle) * speed;
    b.radius = radius;
    b.damage = damage;
    b.pierce = pierce;
    b.lastHitId = -1;
    b.kind = kind;
    b.timer = (kind == B_BOMB) ? 1.1f : 0;
    b.fromEnemy = fromEnemy;
    b.extra = 0;
    b.dead = false;
    addBullet(bullets, b);
}

void clearEnemyBullets() {
    for (BulletNode* n = bullets; n != NULL; n = n->next)
        if (n->data.fromEnemy && !n->data.dead) {
            n->data.dead = true;
            addParticle(P_DOT, n->data.x, n->data.y, 0, 0, 0.3f, 3, DANGER);
        }
}

void updateBullets(float dt) {
    for (BulletNode* n = bullets; n != NULL; n = n->next) {
        Bullet& b = n->data;
        if (b.dead) continue;
        // enemy bullets slow down with FROST, Stasis Pulse and Time Stop
        float step = b.fromEnemy ? dt * enemyTimeScale() * fmaxf(0.4f, 1 - player.frost) : dt;
        if (b.kind == B_HOMING && !b.fromEnemy) {          // turn towards the closest enemy
            b.timer += dt;
            if (b.timer > 2.5f) {                          // burns out instead of flying around forever
                b.dead = true;
                addParticle(P_DOT, b.x, b.y, 0, 0, 0.25f, 3, skinColor());
                continue;
            }
            Enemy* t = closestEnemy(b.x, b.y);
            float sp = sqrtf(b.vx * b.vx + b.vy * b.vy);
            float tx = 0, ty = -1;                         // nothing to chase: go straight up
            float turn = 4;
            if (t) {
                float dx = t->x - b.x, dy = t->y - b.y, d = sqrtf(dx * dx + dy * dy) + 0.01f;
                tx = dx / d; ty = dy / d;
                turn = 6 + 900 / (d + 30);                 // turns sharper when close, so it never circles
            }
            b.vx += (tx * sp - b.vx) * fminf(1, turn * dt);
            b.vy += (ty * sp - b.vy) * fminf(1, turn * dt);
            if (sp < 900) { b.vx *= 1 + dt; b.vy *= 1 + dt; }   // speeds up a little
        }
        if (b.kind == B_WAVE) {                            // twist left and right while flying up
            b.timer += dt;
            b.vx = b.extra * 190 * cosf(b.timer * 13);
        }
        b.x += b.vx * step;
        b.y += b.vy * step;
        bool fromSky = (b.kind == B_STRIKE);               // meteors start above the screen
        if ((b.y < -40 && !fromSky) || b.y < -1500 || b.y > screenH + 40 || b.x < -40 || b.x > fieldW + 40) { b.dead = true; continue; }

        if (b.kind == B_BOMB) {                         // bombs slow down, then burst
            b.vy *= 0.985f;
            b.timer -= dt;
            if (b.timer <= 0) {
                b.dead = true;
                burstRing(b.x, b.y, 8, 185, randFloat(0, 1));
                spawnExplosion(b.x, b.y, 20, DANGER);
                sound(2);
                continue;
            }
        }

        if (b.fromEnemy) {
            if (!player.alive) continue;
            float d = distance(b.x, b.y, player.x, player.y);
            if (player.shieldTimer > 0 && d < 52) {
                if (selectedShip == SHIP_AEGIS) {          // MIRROR DOME: the bullet flies back as yours
                    b.fromEnemy = false;
                    b.kind = B_MINION;
                    b.vx = (b.x - player.x) * 4;
                    b.vy = -fabsf(b.vy) - 500;
                    b.damage = (int)(player.damage * 2 * player.skillPower);
                    b.radius = 4;
                    b.lastHitId = -1;
                } else b.dead = true;
                spawnSparks(b.x, b.y, 3, 120, skinColor());
            } else if (d < b.radius + player.radius * 0.5f) {  // small, fair hitbox
                b.dead = true;
                damagePlayer(b.damage);
            }
            continue;
        }

        // your bullet: check every enemy in the list
        for (EnemyNode* en = enemies; en != NULL; en = en->next) {
            Enemy& e = en->data;
            if (e.dead || e.id == b.lastHitId) continue;
            if (distance(b.x, b.y, e.x, e.y) < b.radius + e.radius) {
                b.lastHitId = e.id;
                damageEnemy(e, (int)(b.damage * hitBonus(e)));
                addParticle(P_DOT, b.x, b.y, 0, 0, 0.12f, 4, skinColor());
                if (b.kind == B_SHELL || b.kind == B_STRIKE) {       // explodes: hurts enemies around it
                    for (EnemyNode* o = enemies; o != NULL; o = o->next)
                        if (&o->data != &e && distance(b.x, b.y, o->data.x, o->data.y) < 60 + o->data.radius)
                            damageEnemy(o->data, b.damage / 2);
                    spawnExplosion(b.x, b.y, b.kind == B_STRIKE ? 34 : 22, skinColor());
                }
                if (b.extra == 9) {                                   // a critical hit: big white spark
                    addParticle(P_STAR, b.x, b.y, 0, 0, 0.35f, 22, WHITE);
                    spawnSparks(b.x, b.y, 6, 260, WHITE);
                } else if (randFloat(0, 1) < 0.35f) spawnSparks(b.x, b.y, 2, 180, WHITE);
                if (b.pierce > 0) b.pierce--;
                else { b.dead = true; break; }
            }
        }
    }
}

void drawBullets() {
    string accent = accentColor();
    const char* c = accent.c_str();
    bool oc = player.overclockTimer > 0;
    setBlend(1);
    for (BulletNode* n = bullets; n != NULL; n = n->next) {
        Bullet& b = n->data;
        if (b.fromEnemy) {
            if (b.kind == B_SNIPE) {
                float rot = atan2f(b.vy, b.vx) + PI / 2;
                drawSprite(S_SPARK, b.x, b.y, 8, 46, rot, 1, DANGER);
                drawSprite(S_GLOW, b.x, b.y, 22, 22, 0, 0.8f, DANGER);
            } else if (b.kind == B_BOMB) {
                drawSprite(S_GLOW, b.x, b.y, 44, 44, 0, 0.5f + 0.5f * sinf(b.timer * 25), DANGER);
            } else {
                drawSprite(S_ORB, b.x, b.y, b.radius * 4, b.radius * 4, 0, 1, DANGER);
            }
        } else if (b.kind == B_MINION) {
            drawSprite(S_BULLET, b.x, b.y, 7, 20, atan2f(b.vy, b.vx) + PI / 2, 0.95f, c);
        } else if (b.kind == B_RAIL) {                           // a long thin streak
            float rot = atan2f(b.vy, b.vx) + PI / 2;
            drawSprite(S_SPARK, b.x, b.y, 7 + b.radius, 70, rot, 1, c);
            drawSprite(S_SPARK, b.x, b.y, 3, 60, rot, 1, WHITE);
        } else if (b.kind == B_HOMING) {                         // a missile with a tail
            float rot = atan2f(b.vy, b.vx) + PI / 2;
            drawSprite(S_SPARK, b.x - b.vx * 0.02f, b.y - b.vy * 0.02f, 5, 26, rot, 0.8f, c);
            drawSprite(S_GLOW, b.x, b.y, 18, 18, 0, 1, c);
        } else if (b.kind == B_SHELL) {                          // a heavy glowing shell
            drawSprite(S_GLOW, b.x, b.y, 40, 40, 0, 0.8f, c);
            drawSprite(S_GLOW, b.x, b.y, 16, 16, 0, 1, WHITE);
        } else if (b.kind == B_STRIKE) {                         // a meteor / spear from the sky
            drawSprite(S_SPARK, b.x, b.y - 60, 14, 150, 0, 0.9f, c);
            drawSprite(S_GLOW, b.x, b.y, 50, 50, 0, 1, c);
            drawSprite(S_STAR, b.x, b.y, 26, 34, gameTime * 6, 1, WHITE);
        } else if (b.kind == B_WAVE) {
            drawSprite(S_GLOW, b.x, b.y, 22, 22, 0, 0.9f, c);
            drawSprite(S_GLOW, b.x, b.y, 8, 8, 0, 1, WHITE);
        } else {
            float big = oc ? 1.25f : 1.0f;
            int shot = skins[selectedSkin].shot;                 // the skin decides the bullet shape
            if (shot == SHOT_DIAMOND) {
                drawSprite(S_GLOW, b.x, b.y, 26 * big, 26 * big, 0, 0.6f, c);
                drawSprite(S_STAR, b.x, b.y, 16 * big, 24 * big, 0, 1, c);
            } else if (shot == SHOT_NEEDLE) {
                drawSprite(S_SPARK, b.x, b.y, 6 * big, 44 * big, 0, 1, c);
            } else if (shot == SHOT_ORB) {
                drawSprite(S_GLOW, b.x, b.y, 30 * big, 30 * big, 0, 0.85f, c);
                drawSprite(S_GLOW, b.x, b.y, 11 * big, 11 * big, 0, 1, WHITE);
            } else {
                drawSprite(S_BULLET, b.x, b.y, 10 * big, 30 * big, 0, 1, c);
            }
        }
    }
    setBlend(0);
    for (BulletNode* n = bullets; n != NULL; n = n->next) {     // bomb bodies
        Bullet& b = n->data;
        if (b.kind != B_BOMB) continue;
        drawCircle(b.x, b.y, b.radius, "#26282e");
        drawRing(b.x, b.y, b.radius, 1.5f, "#d0d3da");
        if (fmodf(b.timer, 0.25f) < 0.12f) drawCircle(b.x, b.y, 3, DANGER);
    }
}

// =============================================================
//  START / END A RUN
// =============================================================
void startRunNow() {
    clearEnemies(enemies);
    clearBullets(bullets);
    clearQueue(levelPlan);
    for (int i = 0; i < MAX_GATES; i++) gates[i].active = false;
    for (int i = 0; i < MAX_MINIONS; i++) minions[i].active = false;
    for (int i = 0; i < BUFF_COUNT; i++) buffLevel[i] = 0;

    // the ship's own stats, then each upgrade level adds a percentage on top
    Ship& s = ships[selectedShip];
    player.maxHp = (int)(s.hp * (1 + 0.08f * s.level[TR_HULL]));
    player.hp = player.maxHp;
    player.speed = s.speed;
    player.damage = 10 * s.damageMul * (1 + 0.08f * s.level[TR_WEAPON]);
    player.fireDelay = s.fireDelay / (1 + 0.04f * s.level[TR_WEAPON]);
    player.skillCooldown = s.skillCooldown / (1 + 0.05f * s.level[TR_SKILL]);   // never reaches 0
    player.skillPower = s.skillPower * (1 + 0.10f * s.level[TR_SKILL]);
    player.burstRate = 1 + 0.08f * s.level[TR_BURST];

    player.x = fieldW / 2;
    player.y = screenH - safeBottom - 175;
    player.vx = 0;
    player.radius = 15;
    player.tilt = 0;
    player.fireTimer = 0;
    player.bulletCount = s.bullets;
    player.pierce = 0;
    player.critChance = 0;
    player.dodgeTimer = 0;
    player.shields = 0;
    player.hurtTimer = 0;
    player.skillTimer = 0;
    player.burstCharge = 0;
    player.overclockTimer = 0;
    player.shieldTimer = 0;
    player.beamTimer = 0;
    player.beamCarry = 0;
    player.burstTimer = 0;
    player.muzzleFlash = 0;
    player.trailTimer = 0;
    player.ascendTimer = 0;
    player.plateTimer = 12;
    player.momentumKills = 0;
    player.volley = 0;
    player.homingChance = 0;
    player.sideGuns = 0;
    player.lifesteal = 0;
    player.frost = 0;
    player.alive = true;
    slowTimer = 0;
    holeTimer = 0;
    wallTimer = 0;
    dashTimer = 0;
    if (selectedShip == SHIP_HIVE) addDrone();       // Hive passive: a drone from the start

    sector = devMode ? max(1, devStartSector) : 1;
    score = 0;
    kills = 0;
    runOre = 0;
    runRank = -1;
    bossActive = false;
    tookDamageThisSector = false;
    pulseRadius = -1;
    stickActive = false;
    keyLeft = keyRight = false;
    combo = 0;
    comboTimer = 0;
    starsEarned = 0;
    warpTimer = 2.4f;                       // start with a hyperspace jump
    for (int i = 0; i < MAX_PARTICLES; i++) particles[i].active = false;

    generateSector();
    eventTimer = 1.0f;
    showBanner("SECTOR " + to_string(sector), devMode ? "DEVELOPER MODE" : "");
    state = ST_PLAYING;
    setMusic(2);
}

void endRun() {
    runRank = score > 0 ? addScore(score, sector) : -1;     // empty runs don't go on the board
    clearQueue(levelPlan);
    state = ST_RESULTS;
    setMusic(0);
}

void nextSector() {
    sector++;
    tookDamageThisSector = false;
    generateSector();
    eventTimer = 2.0f;
    warpTimer = 2.4f;                       // hyperspace jump to the next sector
    sound(17);
    showBanner("SECTOR " + to_string(sector), "HYPERSPACE");
}

// =============================================================
//  UPDATE
// =============================================================
void updatePlaying(float dt) {
    updateLevelPlan(dt);
    updatePlayer(dt);
    updateMinions(dt);
    updateEnemies(dt * enemyTimeScale());     // slower during Stasis Pulse / Time Stop
    updateBullets(dt);
    updateGates(dt);

    // delete everything that died this frame from the linked lists
    removeDeadEnemies(enemies);
    removeDeadBullets(bullets);

    if (pulseRadius >= 0) {
        pulseRadius += 1500 * dt;
        if (pulseRadius > screenH * 1.3f) pulseRadius = -1;
    }
    if (!player.alive) {
        deathTimer -= dt;
        if (deathTimer <= 0) endRun();
    }
}

void update(float dt) {
    gameTime += dt;
    updateBackground(dt);
    if (state == ST_PAUSED) return;
    updateParticles(dt);
    if (bannerTimer > 0) bannerTimer -= dt;
    if (floatTimer > 0) floatTimer -= dt;
    if (floatIconTimer > 0) floatIconTimer -= dt;
    if (shakeTime > 0) shakeTime -= dt;
    if (flashTimer > 0) flashTimer -= dt;
    if (comboTimer > 0) { comboTimer -= dt; if (comboTimer <= 0) combo = 0; }
    if (comboPop > 0) comboPop -= dt * 4;
    // the menu ship glides smoothly to where the page wants it
    float k = fminf(1, dt * 6);
    showcaseX += (showcaseTX - showcaseX) * k;
    showcaseY += (showcaseTY - showcaseY) * k;
    showcaseSize += (showcaseTSize - showcaseSize) * k;
    if (state == ST_PLAYING) updatePlaying(dt);
}

// =============================================================
//  DRAWING
// =============================================================
void drawOreIcon(float x, float y, float size) {
    setBlend(1);
    drawSprite(S_ORE, x, y, size, size, 0, 1, ORE_COLOR);
    setBlend(0);
}

void drawHUD() {
    float top = safeTop + 26;
    int hp = max(0, player.hp);

    drawText(to_string(hp), 16, top - 2, 16, WHITE, 0, 800);
    drawText("HP", 16 + 9.5f * to_string(hp).length() + 6, top - 1, 10, GREY, 0, 700, 1);
    drawRoundRect(16, top + 12, 100, 5, 2.5f, 0, DARK, 1);
    float hpFrac = (float)hp / player.maxHp;
    drawRoundRect(16, top + 12, 100 * hpFrac, 5, 2.5f, 0, hpFrac < 0.3f ? DANGER : WHITE, 1);
    for (int i = 0; i < player.shields; i++) drawCircle(124 + i * 9, top + 14.5f, 3, skinColor());

    // power-ups you have this run: a row of small icons (with x2, x3 ...)
    int shown = 0;
    for (int b = 0; b < BUFF_COUNT; b++) {
        if (buffLevel[b] == 0) continue;
        float bx = 16 + (shown % 5) * 26, by = top + 34 + (shown / 5) * 26;   // rows of 5
        setAlpha(0.14f);
        drawCircle(bx + 10, by, 11, WHITE);
        setAlpha(1);
        drawIcon(b, bx + 10, by, 13, WHITE, 0.95f);
        if (buffLevel[b] > 1) drawText(to_string(buffLevel[b]), bx + 20, by + 8, 9, WHITE, 1, 800);
        shown++;
    }

    drawText(to_string(score), fieldW / 2, top, 24, WHITE, 1, 800);
    drawText("SECTOR " + to_string(sector), fieldW / 2, top + 23, 9, GREY, 1, 700, 2.5f);
    if (combo >= 3) {                                                // combo counter
        float pop = 1 + fmaxf(0, comboPop) * 0.35f;
        setAlpha(fminf(1, comboTimer * 1.5f));
        drawText("x" + to_string(combo), fieldW / 2, top + 76, 22 * pop, skinColor(), 1, 800);
        drawText("COMBO", fieldW / 2, top + 94, 9, WHITE, 1, 800, 3);
        setAlpha(1);
    }

    string s = to_string(ore);
    drawText(s, fieldW - 68, top, 16, WHITE, 2, 800);
    drawOreIcon(fieldW - 80 - 9.5f * s.length(), top, 20);

    for (EnemyNode* n = enemies; n != NULL; n = n->next) {          // boss health
        if (!n->data.isBoss || n->data.dead) continue;
        float w = fieldW * 0.56f;
        drawText(BOSS_NAMES[n->data.bossKind], fieldW / 2, top + 46, 10, WHITE, 1, 800, 4);
        drawRoundRect(fieldW / 2 - w / 2, top + 57, w, 4, 2, 0, DARK, 1);
        drawRoundRect(fieldW / 2 - w / 2, top + 57, w * n->data.hp / n->data.maxHp, 4, 2, 0, DANGER, 1);
    }

    if (bannerTimer > 0) {                                           // fades, never pauses
        float a = bannerTimer > 2.0f ? (2.4f - bannerTimer) / 0.4f : fminf(1, bannerTimer / 0.6f);
        setAlpha(a);
        if (bannerSub != "") drawText(bannerSub, fieldW / 2, screenH * 0.34f - 24, 10, bannerSub == "WARNING" ? DANGER : GREY, 1, 700, 5);
        drawText(bannerText, fieldW / 2, screenH * 0.34f, 22, WHITE, 1, 800, 7);
        setAlpha(1);
    }
    if (floatIconTimer > 0) {                                        // the power-up you just took
        float t = 1 - floatIconTimer;
        float size = 34 * (1 + fmaxf(0, 0.3f - t) * 2);
        setBlend(1);
        drawSprite(S_GLOW, floatIconX, floatIconY - t * 50, 90, 90, 0, floatIconTimer * 0.5f, skinColor());
        setBlend(0);
        drawIcon(floatIcon, floatIconX, floatIconY - t * 50, size, WHITE, fminf(1, floatIconTimer * 2));
        setAlpha(fminf(1, floatIconTimer * 2));
        drawText(BUFF_INFO[floatIcon], floatIconX, floatIconY - t * 50 + 30, 12, WHITE, 1, 800, 0.5f);
        setAlpha(1);
    }
    if (floatTimer > 0) {
        setAlpha(fminf(1, floatTimer * 2));
        drawText(floatText, floatX, floatY - (1.2f - floatTimer) * 40, 12, WHITE, 1, 800, 1.5f);
        setAlpha(1);
    }
}

void drawJoystick() {
    if (!stickActive || state != ST_PLAYING) return;
    float dx = clampf(stickX - stickBaseX, -55, 55);
    setAlpha(0.18f);
    drawRoundRect(stickBaseX - 75, stickBaseY - 26, 150, 52, 26, 0, WHITE, 1);
    setAlpha(0.45f);
    drawRoundRect(stickBaseX - 75, stickBaseY - 26, 150, 52, 26, 1.2f, WHITE, 0);
    drawTriangle(stickBaseX - 62, stickBaseY, stickBaseX - 54, stickBaseY - 6, stickBaseX - 54, stickBaseY + 6, WHITE);
    drawTriangle(stickBaseX + 62, stickBaseY, stickBaseX + 54, stickBaseY - 6, stickBaseX + 54, stickBaseY + 6, WHITE);
    setAlpha(0.9f);
    drawCircle(stickBaseX + dx, stickBaseY, 20, WHITE);
    setAlpha(1);
}


void drawShowcase() {                                              // ship hovering in the menu
    float bob = sinf(gameTime * 2) * 6;
    float s = showcaseSize;
    string accent = accentColor();
    setBlend(1);
    drawSprite(S_GLOW, showcaseX, showcaseY + 40 * s, 160 * s, 50 * s, 0, 0.35f, accent.c_str());
    setBlend(0);
    drawPlayerShip(showcaseX, showcaseY + bob, s, sinf(gameTime * 0.9f) * 0.25f, true);
}

void draw() {
    clearScreen(BLACK);
    if (state == ST_MENU) {
        drawMenuScene();
        if (showcaseSize > 0.05f) drawShowcase();
        drawParticles();
        return;
    }
    drawGameBackground();

    float sx = 0, sy = 0;
    if (shakeTime > 0) {
        sx = randFloat(-shakeAmount, shakeAmount) * fminf(1, shakeTime * 4);
        sy = randFloat(-shakeAmount, shakeAmount) * fminf(1, shakeTime * 4);
    }
    beginView(fieldX + sx, sy);
    if (fieldX > 0) {
        setAlpha(0.6f);
        drawLine(0, 0, 0, screenH, 1, DARKER);
        drawLine(fieldW, 0, fieldW, screenH, 1, DARKER);
        setAlpha(1);
    }
    drawGates();
    drawEnemies();
    drawBullets();
    drawAbilityEffects();
    drawMinions();
    drawPlayer();
    drawParticles();
    endView();

    beginView(fieldX, 0);
    drawHUD();
    endView();
    drawJoystick();

    if (flashTimer > 0) {
        setAlpha(fminf(0.6f, flashTimer * 2));
        drawRect(0, 0, screenW, screenH, WHITE);
        setAlpha(1);
    }
}

// =============================================================
//  FUNCTIONS THE WEB PAGE CALLS
// =============================================================
extern "C" {

// ---- screen + input ----
EMSCRIPTEN_KEEPALIVE void setSize(float w, float h) {
    float old = fieldW;
    screenW = w;
    screenH = h;
    fieldW = fminf(w, fmaxf(360, h * 0.62f));
    fieldX = (w - fieldW) / 2;
    if (old > 0) player.x = player.x * fieldW / old;
}
EMSCRIPTEN_KEEPALIVE void setInsets(float top, float bottom) { safeTop = top; safeBottom = bottom; }
EMSCRIPTEN_KEEPALIVE float getFieldX() { return fieldX; }
EMSCRIPTEN_KEEPALIVE float getFieldW() { return fieldW; }
EMSCRIPTEN_KEEPALIVE void setShowcase(float x, float y, float size) { showcaseTX = x; showcaseTY = y; showcaseTSize = size; }
EMSCRIPTEN_KEEPALIVE void jumpShowcase() { showcaseX = showcaseTX; showcaseY = showcaseTY; showcaseSize = showcaseTSize; }

// keys: 1 left, 2 right, 3 skill (Q), 4 burst (E)
EMSCRIPTEN_KEEPALIVE void setKey(int key, int down) {
    if (key == 1) keyLeft = down;
    if (key == 2) keyRight = down;
    if (key == 3 && down) useSkillNow();
    if (key == 4 && down) useBurstNow();
}
// floating joystick: appears where the finger touches
EMSCRIPTEN_KEEPALIVE void setStick(int active, float baseX, float baseY, float x) {
    stickActive = active;
    stickBaseX = baseX;
    stickBaseY = baseY;
    stickX = x;
}

// ---- game ----
EMSCRIPTEN_KEEPALIVE void startRun()  { startRunNow(); }
EMSCRIPTEN_KEEPALIVE void pauseRun()  { if (state == ST_PLAYING) { state = ST_PAUSED; stickActive = false; keyLeft = keyRight = false; setMusic(0); } }
EMSCRIPTEN_KEEPALIVE void resumeRun() { if (state == ST_PAUSED) { state = ST_PLAYING; setMusic(bossActive ? 3 : 2); } }
EMSCRIPTEN_KEEPALIVE void quitRun()   { if (state == ST_PAUSED || state == ST_PLAYING) endRun(); }
EMSCRIPTEN_KEEPALIVE void backToMenu() {
    clearEnemies(enemies);
    clearBullets(bullets);
    clearQueue(levelPlan);
    for (int i = 0; i < MAX_GATES; i++) gates[i].active = false;
    for (int i = 0; i < MAX_MINIONS; i++) minions[i].active = false;
    for (int i = 0; i < MAX_PARTICLES; i++) particles[i].active = false;
    state = ST_MENU;
    setMusic(1);
}
EMSCRIPTEN_KEEPALIVE int getState() { return state; }
EMSCRIPTEN_KEEPALIVE void useSkill() { useSkillNow(); }
EMSCRIPTEN_KEEPALIVE void useBurst() { useBurstNow(); }
EMSCRIPTEN_KEEPALIVE float getSkillReady() { return player.skillCooldown <= 0 ? 1 : 1 - player.skillTimer / player.skillCooldown; }
EMSCRIPTEN_KEEPALIVE float getBurstCharge() { return player.burstCharge / 100; }
EMSCRIPTEN_KEEPALIVE int isSkillActive() { return player.shieldTimer > 0 || player.beamTimer > 0 || player.dodgeTimer > 0 || slowTimer > 0; }
EMSCRIPTEN_KEEPALIVE int isBurstActive() { return player.burstTimer > 0; }
EMSCRIPTEN_KEEPALIVE void devChargeAll() { if (devMode) { player.burstCharge = 100; player.skillTimer = 0; } }   // developer: ready now

// ---- results + leaderboard ----
EMSCRIPTEN_KEEPALIVE int getRunScore()  { return score; }
EMSCRIPTEN_KEEPALIVE int getRunSector() { return sector; }
EMSCRIPTEN_KEEPALIVE int getRunOre()    { return runOre; }
EMSCRIPTEN_KEEPALIVE int getRunKills()  { return kills; }
EMSCRIPTEN_KEEPALIVE int getRunRank()   { return runRank; }
EMSCRIPTEN_KEEPALIVE int getScoreCount() { return scoreCount; }
EMSCRIPTEN_KEEPALIVE int getScoreAt(int i)  { return leaderboard[i].score; }
EMSCRIPTEN_KEEPALIVE int getSectorAt(int i) { return leaderboard[i].sector; }

// ---- menu navigation (STACK) ----
EMSCRIPTEN_KEEPALIVE void pushScreen(int id) { if (peek(screens) != id) push(screens, id); }
EMSCRIPTEN_KEEPALIVE void popScreen() { if (screens.top > 0) pop(screens); }
EMSCRIPTEN_KEEPALIVE int currentScreen() { return peek(screens); }
EMSCRIPTEN_KEEPALIVE int getScreenDepth() { return screens.top + 1; }
EMSCRIPTEN_KEEPALIVE int getScreenAt(int i) { return screens.items[i]; }

// ---- currencies ----
EMSCRIPTEN_KEEPALIVE int getOre() { return ore; }
EMSCRIPTEN_KEEPALIVE int getWishStars() { return wishStars; }
EMSCRIPTEN_KEEPALIVE int getRunStars() { return starsEarned; }

// ---- ships + their upgrade tracks ----
EMSCRIPTEN_KEEPALIVE int getShipCount() { return SHIP_COUNT; }
EMSCRIPTEN_KEEPALIVE const char* getShipName(int i) { return ships[i].name; }
EMSCRIPTEN_KEEPALIVE const char* getShipTagline(int i) { return ships[i].tagline; }
EMSCRIPTEN_KEEPALIVE int getShipRarity(int i) { return ships[i].rarity; }
EMSCRIPTEN_KEEPALIVE const char* getShipSkill(int i) { return ships[i].skillName; }
EMSCRIPTEN_KEEPALIVE const char* getShipSkillDesc(int i) { return ships[i].skillDesc; }
EMSCRIPTEN_KEEPALIVE const char* getShipWeapon(int i) { return ships[i].weaponName; }
// damage per second of the ship's weapon, with its upgrades
EMSCRIPTEN_KEEPALIVE int getShipDps(int i) {
    Ship& s = ships[i];
    float damage = 10 * s.damageMul * (1 + 0.08f * s.level[TR_WEAPON]);
    float perSecond = (1 + 0.04f * s.level[TR_WEAPON]) / s.fireDelay;
    return (int)(damage * volleyPower(i) * perSecond + 0.5f);
}
EMSCRIPTEN_KEEPALIVE const char* getShipWeaponDesc(int i) { return ships[i].weaponDesc; }
EMSCRIPTEN_KEEPALIVE const char* getShipPassive(int i) { return ships[i].passiveName; }
EMSCRIPTEN_KEEPALIVE const char* getShipPassiveDesc(int i) { return ships[i].passiveDesc; }
EMSCRIPTEN_KEEPALIVE const char* getShipBurst(int i) { return ships[i].burstName; }
EMSCRIPTEN_KEEPALIVE const char* getShipBurstDesc(int i) { return ships[i].burstDesc; }
EMSCRIPTEN_KEEPALIVE int isShipOwned(int i) { return ships[i].owned ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE int getSelectedShip() { return selectedShip; }
EMSCRIPTEN_KEEPALIVE void selectShip(int i) { if (i >= 0 && i < SHIP_COUNT && ships[i].owned) { selectedShip = i; saveProgress(); } }
// raw stats: 0 hp, 1 speed, 2 damage x, 3 shots per second, 4 skill cooldown, 5 skill power x, 6 burst power x, 7 bullets
EMSCRIPTEN_KEEPALIVE float getShipStat(int i, int stat) {
    Ship& s = ships[i];
    float v[8] = {(float)s.hp, s.speed, s.damageMul, 1.0f / s.fireDelay, s.skillCooldown, s.skillPower, s.burstPower, (float)s.bullets};
    return v[stat];
}
EMSCRIPTEN_KEEPALIVE int getTrackCount() { return TRACK_COUNT; }
EMSCRIPTEN_KEEPALIVE const char* getTrackName(int t) { return TRACK_NAMES[t]; }
EMSCRIPTEN_KEEPALIVE const char* getTrackInfo(int t) { return TRACK_INFO[t]; }
EMSCRIPTEN_KEEPALIVE int getTrackLevel(int ship, int t) { return ships[ship].level[t]; }
EMSCRIPTEN_KEEPALIVE int getTrackCost(int ship, int t) { return trackCost(ship, t); }
EMSCRIPTEN_KEEPALIVE int buyTrackLevel(int ship, int t) { return buyTrack(ship, t) ? 1 : 0; }

// ---- skins ----
EMSCRIPTEN_KEEPALIVE int getSkinCount() { return SKIN_COUNT; }
EMSCRIPTEN_KEEPALIVE const char* getSkinName(int i) { return skins[i].name; }
EMSCRIPTEN_KEEPALIVE int getSkinRarity(int i) { return skins[i].rarity; }
EMSCRIPTEN_KEEPALIVE const char* getSkinAccent(int i) { return skins[i].accent; }
EMSCRIPTEN_KEEPALIVE const char* getSkinHull(int i) { return skins[i].hull; }
EMSCRIPTEN_KEEPALIVE const char* getSkinWing(int i) { return skins[i].wing; }
EMSCRIPTEN_KEEPALIVE int getSkinTrail(int i) { return skins[i].trail; }
EMSCRIPTEN_KEEPALIVE int getSkinShot(int i) { return skins[i].shot; }
EMSCRIPTEN_KEEPALIVE int getSkinStyle(int i) { return skins[i].style; }
// the page uses this to paint ship pictures for the Hangar and Wish screens
EMSCRIPTEN_KEEPALIVE void drawShipIcon(int ship, int skin, float x, float y, float size) { drawShip(ship, skin, x, y, size, 0, true, 1); }
EMSCRIPTEN_KEEPALIVE int isSkinOwned(int i) { return skins[i].owned ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE int getSelectedSkin() { return selectedSkin; }
EMSCRIPTEN_KEEPALIVE void selectSkin(int i) { if (i >= 0 && i < SKIN_COUNT && skins[i].owned) { selectedSkin = i; saveProgress(); } }

// ---- wishing ----
EMSCRIPTEN_KEEPALIVE int wish(int times) { return makeWish(times); }
EMSCRIPTEN_KEEPALIVE int getWishType(int i) { return wishResults[i].type; }
EMSCRIPTEN_KEEPALIVE int getWishIndex(int i) { return wishResults[i].index; }
EMSCRIPTEN_KEEPALIVE int getWishAmount(int i) { return wishResults[i].amount; }
EMSCRIPTEN_KEEPALIVE int getWishRarity(int i) { return wishResults[i].rarity; }
EMSCRIPTEN_KEEPALIVE int getWishDuplicate(int i) { return wishResults[i].duplicate ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE int getPity() { return pity5; }
EMSCRIPTEN_KEEPALIVE int getPityMax() { return PITY_5; }
EMSCRIPTEN_KEEPALIVE int getChance(int rarity) { return rarity == 5 ? CHANCE_5 : (rarity == 4 ? CHANCE_4 : 100 - CHANCE_5 - CHANCE_4); }

// ---- settings ----
EMSCRIPTEN_KEEPALIVE int getSetting(int i) { return settings[i] ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE void setSetting(int i, int value) { settings[i] = value == 1; saveProgress(); }
EMSCRIPTEN_KEEPALIVE void resetAllProgress() { resetProgress(); }

// ---- developer mode ----
EMSCRIPTEN_KEEPALIVE int getDevMode() { return devMode ? 1 : 0; }
// password: the page sends the typed characters one by one, then asks if they match
EMSCRIPTEN_KEEPALIVE void devPasswordClear() { devPassClear(); }
EMSCRIPTEN_KEEPALIVE void devPasswordChar(int c) { devPassAdd(c); }
EMSCRIPTEN_KEEPALIVE int devPasswordCheck() { return devPassCheck() ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE int isDevUnlocked() { return devUnlocked ? 1 : 0; }
// every developer tool does nothing unless the password was entered
EMSCRIPTEN_KEEPALIVE void setDevMode(int on) { if (!devUnlocked) return; devMode = on == 1; if (!devMode) devGodMode = false; saveProgress(); }
EMSCRIPTEN_KEEPALIVE int getDevGod() { return devGodMode ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE void setDevGod(int on) { if (!devUnlocked) return; devGodMode = on == 1; }
EMSCRIPTEN_KEEPALIVE int getDevSector() { return devStartSector; }
EMSCRIPTEN_KEEPALIVE void setDevSector(int s) { if (!devUnlocked) return; devStartSector = max(1, min(99, s)); saveProgress(); }
EMSCRIPTEN_KEEPALIVE void devAddOre(int amount) { if (!devUnlocked) return; ore += amount; saveProgress(); }
EMSCRIPTEN_KEEPALIVE void devAddStars(int amount) { if (!devUnlocked) return; wishStars += amount; saveProgress(); }
EMSCRIPTEN_KEEPALIVE void devMaxAll() { if (!devUnlocked) return; devMaxAllShips(); }
EMSCRIPTEN_KEEPALIVE void devUnlockEverything() { if (!devUnlocked) return; devUnlockAll(); }

}  // extern "C"

// =============================================================
//  MAIN LOOP
// =============================================================
double lastTime = 0;

void frame() {
    double now = emscripten_get_now() / 1000.0;
    float dt = (float)(now - lastTime);
    lastTime = now;
    if (dt > 0.05f) dt = 0.05f;
    if (hitStop > 0) { hitStop -= dt; dt *= 0.15f; }      // a tiny slow-motion on big kills
    update(dt);
    draw();
}

int main() {
    srand(time(0));
    initQueue(levelPlan);
    initStack(screens);
    push(screens, 0);                       // the main menu is always at the bottom of the stack
    loadProgress();
    initBackground();
    for (int i = 0; i < MAX_PARTICLES; i++) particles[i].active = false;
    for (int i = 0; i < MAX_GATES; i++) gates[i].active = false;
    for (int i = 0; i < MAX_MINIONS; i++) minions[i].active = false;
    player.alive = false;
    player.hp = 0;
    player.maxHp = 1;
    player.skillCooldown = 1;
    player.overclockTimer = player.burstTimer = player.shieldTimer = player.beamTimer = player.dodgeTimer = player.ascendTimer = 0;
    showcaseX = showcaseTX; showcaseY = showcaseTY; showcaseSize = 0;

    lastTime = emscripten_get_now() / 1000.0;
    emscripten_set_main_loop(frame, 0, 0);
    return 0;
}
