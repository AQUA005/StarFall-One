/*
 * level.h  -  the level plan (QUEUE) and the buff gates
 * Owner: Sushanto
 *
 *  At the start of every sector, generateSector() ENQUEUES every step:
 *  groups of enemies, two buff gates, and finally the boss.
 *  updateLevelPlan() DEQUEUES the steps one by one as time passes.
 */
#ifndef LEVEL_H
#define LEVEL_H

#include "game_state.h"
#include "enemies.h"
#include "player.h"

void addEvent(int kind, int enemyType, float x, float delay) {
    Event e;
    e.kind = kind;
    e.enemyType = enemyType;
    e.x = x;
    e.delay = delay;
    enqueue(levelPlan, e);                     // QUEUE: add at the rear
}

// one group of enemies, picked from the patterns unlocked so far
void addFormation() {
    int patterns = 4;                          // sector 1: line, V, divers, wasps
    if (sector >= 2) patterns = 7;             // + gunners, splitters, spinner
    if (sector >= 3) patterns = 10;            // + tank, laser, sniper
    if (sector >= 4) patterns = 12;            // + bomber, mine layer
    if (sector >= 3 && rand() % 100 < 22 + sector * 3) {      // enemies that STAY and fight
        int kinds = sector >= 5 ? 3 : (sector >= 4 ? 2 : 1);
        int pick = rand() % kinds;
        int type = pick == 0 ? HUNTER : (pick == 1 ? ORBITER : STALKER);
        int count = 1 + (sector >= 6 ? 1 : 0);
        for (int i = 0; i < count; i++) addEvent(EV_ENEMY, type, randFloat(0.2f, 0.8f), 0.6f);
    }
    int p = rand() % patterns;
    int n = min(10, 5 + sector / 2);

    if (p == 0) {                              // LINE of drifters
        for (int i = 0; i < n; i++) addEvent(EV_ENEMY, DRIFTER, (i + 0.5f) / n, 0);
        addEvent(EV_WAIT, 0, 0, 0.4f);
    } else if (p == 1) {                       // V of weavers
        for (int i = 0; i < n; i++) {
            float side = (i % 2 == 0) ? 1.0f : -1.0f;
            addEvent(EV_ENEMY, WEAVER, 0.5f + side * ((i + 1) / 2) * 0.12f, 0.14f);
        }
    } else if (p == 2) {                       // divers one after another
        for (int i = 0; i < n; i++) addEvent(EV_ENEMY, DIVER, randFloat(0.1f, 0.9f), 0.32f);
    } else if (p == 3) {                       // a swarm of wasps
        float x = randFloat(0.2f, 0.8f);
        for (int i = 0; i < n + 3; i++) addEvent(EV_ENEMY, WASP, clampf(x + randFloat(-0.12f, 0.12f), 0, 1), 0.09f);
    } else if (p == 4) {                       // two gunners + drifters
        addEvent(EV_ENEMY, GUNNER, 0.25f, 0);
        addEvent(EV_ENEMY, GUNNER, 0.75f, 0.4f);
        for (int i = 0; i < 4; i++) addEvent(EV_ENEMY, DRIFTER, randFloat(0.1f, 0.9f), 0.25f);
    } else if (p == 5) {                       // splitters
        for (int i = 0; i < 3; i++) addEvent(EV_ENEMY, SPLITTER, 0.2f + i * 0.3f, 0.35f);
    } else if (p == 6) {                       // spinner with weavers
        addEvent(EV_ENEMY, SPINNER, 0.5f, 0.3f);
        for (int i = 0; i < 4; i++) addEvent(EV_ENEMY, WEAVER, i < 2 ? 0.15f : 0.85f, 0.2f);
    } else if (p == 7) {                       // tank escort
        addEvent(EV_ENEMY, TANK, 0.5f, 0.4f);
        for (int i = 0; i < 4; i++) addEvent(EV_ENEMY, DIVER, i % 2 ? 0.2f : 0.8f, 0.3f);
    } else if (p == 8) {                       // laser eyes
        addEvent(EV_ENEMY, LASER, 0.3f, 0.5f);
        addEvent(EV_ENEMY, LASER, 0.7f, 0.3f);
        for (int i = 0; i < 4; i++) addEvent(EV_ENEMY, WASP, randFloat(0.1f, 0.9f), 0.15f);
    } else if (p == 9) {                       // snipers behind drifters
        addEvent(EV_ENEMY, SNIPER, 0.2f, 0.2f);
        addEvent(EV_ENEMY, SNIPER, 0.8f, 0.2f);
        for (int i = 0; i < n; i++) addEvent(EV_ENEMY, DRIFTER, (i + 0.5f) / n, 0);
    } else if (p == 10) {                      // bombers
        addEvent(EV_ENEMY, BOMBER, 0.3f, 0.6f);
        addEvent(EV_ENEMY, BOMBER, 0.7f, 0.4f);
    } else {                                   // mine layer + divers
        addEvent(EV_ENEMY, MINELAYER, rand() % 2 ? 0.1f : 0.9f, 0.8f);
        for (int i = 0; i < 3; i++) addEvent(EV_ENEMY, DIVER, randFloat(0.1f, 0.9f), 0.4f);
    }
}

// fill the QUEUE with the whole sector
void generateSector() {
    int formations = min(11, 5 + sector);
    int gate1 = formations / 3;
    int gate2 = (2 * formations) / 3;
    for (int f = 0; f < formations; f++) {
        addFormation();
        addEvent(EV_WAIT, 0, 0, randFloat(0.6f, 1.2f) * fmaxf(0.55f, 1 - sector * 0.04f));
        if (f == gate1 || f == gate2) addEvent(EV_GATE, 0, 0, 2.2f);
    }
    addEvent(EV_WAIT, 0, 0, 2.0f);
    addEvent(EV_BOSS, 0, 0, 0);
}

// =============================================================
//  BUFF GATES  (array + shuffle so the two buffs are different)
// =============================================================
bool canTakeBuff(int b) {
    if (b == BUFF_TWIN && player.bulletCount >= 5) return false;
    if (b == BUFF_SHIELD && player.shields >= 3) return false;
    if (b == BUFF_CRIT && player.critChance >= 60) return false;
    if (b == BUFF_HOMING && player.homingChance >= 100) return false;
    if (b == BUFF_DRONE && buffLevel[BUFF_DRONE] >= 3) return false;
    if (b == BUFF_SIDE && player.sideGuns >= 2) return false;
    if (b == BUFF_FROST && player.frost >= 0.45f) return false;
    if (b == BUFF_LIFESTEAL && player.lifesteal >= 6) return false;
    return true;
}

void spawnGatePair() {
    int available[BUFF_COUNT];
    int n = 0;
    for (int b = 0; b < BUFF_COUNT; b++)
        if (canTakeBuff(b)) { available[n] = b; n++; }
    shuffle(available, n);

    int group = nextGateGroup++;
    int placed = 0;
    for (int i = 0; i < MAX_GATES && placed < 2; i++) {
        if (gates[i].active) continue;
        gates[i].x = fieldW * (placed == 0 ? 0.27f : 0.73f);
        gates[i].y = -40;
        gates[i].buff = available[placed];
        gates[i].group = group;
        gates[i].fade = 1;
        gates[i].active = true;
        gates[i].taken = false;
        gates[i].closing = false;
        placed++;
    }
}

bool anyGateActive() {
    for (int i = 0; i < MAX_GATES; i++)
        if (gates[i].active) return true;
    return false;
}

void updateGates(float dt) {
    float halfW = fieldW * 0.18f;
    for (int i = 0; i < MAX_GATES; i++) {
        Gate& g = gates[i];
        if (!g.active) continue;
        g.y += 110 * dt;
        if (g.taken || g.closing) {
            g.fade -= dt * 3;
            if (g.fade <= 0) g.active = false;
            continue;
        }
        if (g.y > screenH + 40) { g.active = false; continue; }
        if (player.alive && fabsf(player.x - g.x) < halfW && fabsf(player.y - g.y) < 30) {
            g.taken = true;
            applyBuff(g.buff);
            for (int j = 0; j < MAX_GATES; j++)
                if (j != i && gates[j].active && gates[j].group == g.group) gates[j].closing = true;
            showFloatIcon(g.buff, player.x, player.y - 50);
            spawnSparks(g.x, g.y, 22, 260, skinColor());
            addParticle(P_RING, g.x, g.y, 0, 0, 0.4f, 30, skinColor());
            sound(4);
            buzz(20);
        }
    }
}

// each gate is a glowing orb with the power-up's icon inside (no text)
void drawGates() {
    string accent = accentColor();
    const char* c = accent.c_str();
    for (int i = 0; i < MAX_GATES; i++) {
        Gate& g = gates[i];
        if (!g.active) continue;
        float a = g.fade;
        float r = 27 + (g.taken ? (1 - g.fade) * 22 : 0);
        float pulse = 1 + 0.05f * sinf(gameTime * 5 + i);
        setBlend(1);
        drawSprite(S_GLOW, g.x, g.y, r * 4.2f * pulse, r * 4.2f * pulse, 0, 0.3f * a, c);
        setBlend(0);
        setAlpha(0.55f * a);
        drawCircle(g.x, g.y, r, "#0b0c10");
        setAlpha(0.9f * a);
        drawRing(g.x, g.y, r, 1.6f, WHITE);
        for (int k = 0; k < 8; k++) {                      // little dashes turning around the orb
            float ang = gameTime * 1.5f + k * PI / 4;
            drawLine(g.x + cosf(ang) * (r + 5), g.y + sinf(ang) * (r + 5),
                     g.x + cosf(ang + 0.25f) * (r + 5), g.y + sinf(ang + 0.25f) * (r + 5), 1.4f, WHITE);
        }
        drawIcon(g.buff, g.x, g.y, 26 * pulse, WHITE, a);
        setAlpha(a);                                       // what it does, in a few words
        drawText(BUFF_NAMES[g.buff], g.x, g.y + r + 18, 11, WHITE, 1, 800, 1.2f);
        setAlpha(0.7f * a);
        drawText(BUFF_INFO[g.buff], g.x, g.y + r + 32, 10, WHITE, 1, 600, 0);
        setAlpha(1);
    }
}

// =============================================================
//  PLAYING THE PLAN (dequeue)
// =============================================================
void nextSector();

void updateLevelPlan(float dt) {
    if (bossActive) return;
    eventTimer -= dt;
    while (eventTimer <= 0 && !isQueueEmpty(levelPlan)) {
        Event ev = dequeue(levelPlan);          // QUEUE: take from the front
        if (ev.kind == EV_ENEMY) spawnEnemy(ev.enemyType, ev.x);
        if (ev.kind == EV_GATE)  spawnGatePair();
        if (ev.kind == EV_BOSS)  spawnBoss();
        eventTimer += ev.delay;
        if (ev.kind == EV_BOSS) break;
    }
    if (isQueueEmpty(levelPlan) && !bossActive && enemies == NULL && !anyGateActive())
        nextSector();
}

#endif
