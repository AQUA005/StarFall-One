/*
 * enemies.h  -  12 enemy types + 5 bosses
 * Owner: Md Asif
 *
 *  Every enemy lives in the ENEMY LINKED LIST (data_structures.h).
 *  Each type has its own movement, its own attack and its own look:
 *
 *   DRIFTER   falls and rams         LASER      warning line -> laser beam
 *   WEAVER    swings, shoots         BOMBER     drops bombs that burst
 *   DIVER     dives at you           SPLITTER   splits into two minis
 *   GUNNER    parks, aimed shots     SNIPER     red aim line -> very fast shot
 *   TANK      heavy, spread shots    MINELAYER  crosses the screen laying mines
 *   SPINNER   spins, 4-way spray     WASP       tiny, fast, in swarms
 *
 *   Bosses: MONOLITH (fans), HALO (spiral), HYDRA (aimed + wasps),
 *           PRISM (lasers), CARRIER (bombs + mines)
 */
#ifndef ENEMIES_H
#define ENEMIES_H

#include "game_state.h"
#include "effects.h"

// =============================================================
//  CREATING ENEMIES
// =============================================================
Enemy blankEnemy() {
    Enemy e;
    e.id = nextEnemyId++;
    e.type = DRIFTER;
    e.x = fieldW / 2;
    e.y = -30;
    e.vx = 0;
    e.vy = 0;
    e.radius = 12;
    e.hp = 10;
    e.maxHp = 10;
    e.speed = 100;
    e.damage = 10;
    e.age = 0;
    e.shootTimer = randFloat(0.5f, 1.4f);
    e.baseX = e.x;
    e.targetY = screenH * randFloat(0.14f, 0.3f);
    e.angle = 0;
    e.phase = 0;
    e.bossKind = 0;
    e.timer2 = 0;
    e.aimX = 0;
    e.aimY = 0;
    e.laserState = 0;
    e.scoreValue = 10;
    e.flash = 0;
    e.isBoss = false;
    e.dead = false;
    return e;
}

// base stats of every type (before the sector / power scaling)
void setEnemyStats(Enemy& e) {
    int t = e.type;
    //                       radius     hp          speed        damage       score
    if (t == DRIFTER)   { e.radius = 13; e.hp = 24;  e.speed = 150; e.damage = 14; e.scoreValue = 10; }
    if (t == WEAVER)    { e.radius = 12; e.hp = 18;  e.speed = 160; e.damage = 12; e.scoreValue = 12; }
    if (t == DIVER)     { e.radius = 12; e.hp = 16;  e.speed = 170; e.damage = 16; e.scoreValue = 14; }
    if (t == GUNNER)    { e.radius = 15; e.hp = 50;  e.speed = 190; e.damage = 14; e.scoreValue = 25; }
    if (t == TANK)      { e.radius = 25; e.hp = 170; e.speed = 70;  e.damage = 26; e.scoreValue = 40; }
    if (t == LASER)     { e.radius = 16; e.hp = 60;  e.speed = 180; e.damage = 20; e.scoreValue = 35; }
    if (t == BOMBER)    { e.radius = 18; e.hp = 70;  e.speed = 85;  e.damage = 18; e.scoreValue = 30; }
    if (t == SPLITTER)  { e.radius = 16; e.hp = 55;  e.speed = 120; e.damage = 16; e.scoreValue = 20; }
    if (t == SNIPER)    { e.radius = 13; e.hp = 35;  e.speed = 200; e.damage = 22; e.scoreValue = 30; }
    if (t == MINELAYER) { e.radius = 15; e.hp = 45;  e.speed = 150; e.damage = 14; e.scoreValue = 25; }
    if (t == SPINNER)   { e.radius = 16; e.hp = 65;  e.speed = 140; e.damage = 14; e.scoreValue = 30; }
    if (t == WASP)      { e.radius = 8;  e.hp = 8;   e.speed = 270; e.damage = 10; e.scoreValue = 6; }
    if (t == MINI)      { e.radius = 8;  e.hp = 10;  e.speed = 220; e.damage = 10; e.scoreValue = 5; }
    if (t == MINE)      { e.radius = 9;  e.hp = 8;   e.speed = 55;  e.damage = 18; e.scoreValue = 3; }
    if (t == HUNTER)    { e.radius = 15; e.hp = 90;  e.speed = 170; e.damage = 16; e.scoreValue = 45; }
    if (t == ORBITER)   { e.radius = 16; e.hp = 85;  e.speed = 150; e.damage = 14; e.scoreValue = 45; }
    if (t == STALKER)   { e.radius = 14; e.hp = 75;  e.speed = 160; e.damage = 22; e.scoreValue = 40; }
}

// creates an enemy and returns a pointer to it (it is the LAST node of the list)
Enemy* spawnEnemyAt(int type, float x, float y) {
    Enemy e = blankEnemy();
    e.type = type;
    e.x = x;
    e.y = y;
    e.baseX = x;
    setEnemyStats(e);
    e.hp = (int)(e.hp * hpScale());
    e.maxHp = e.hp;
    e.speed *= speedScale();
    e.damage = (int)(e.damage * damageScale());

    if (type == MINELAYER) {                       // comes in from the left or right side
        bool fromLeft = x < fieldW / 2;
        e.x = fromLeft ? -20 : fieldW + 20;
        e.y = screenH * randFloat(0.16f, 0.32f);
        e.vx = fromLeft ? e.speed : -e.speed;
    }
    if (type == SNIPER)  e.targetY = screenH * randFloat(0.1f, 0.16f);
    if (type == HUNTER)  e.targetY = screenH * randFloat(0.16f, 0.24f);
    if (type == ORBITER) e.targetY = screenH * randFloat(0.24f, 0.34f);
    if (type == STALKER) e.targetY = screenH * randFloat(0.34f, 0.42f);
    addEnemy(enemies, e);                          // LINKED LIST: insert at end
    EnemyNode* last = enemies;
    while (last->next != NULL) last = last->next;
    return &last->data;
}

void spawnEnemy(int type, float xFraction) {
    spawnEnemyAt(type, 28 + xFraction * (fieldW - 56), -30);
}

void spawnBoss() {
    Enemy e = blankEnemy();
    e.type = BOSS;
    e.isBoss = true;
    e.bossKind = (sector - 1) % BOSS_KINDS;
    e.x = fieldW / 2;
    e.y = -90;
    e.radius = 52;
    int w = sector - 1;                       // bosses grow with the sector, and a little with your power
    e.hp = (int)(700 * (1 + 0.5f * w + 0.05f * w * w) * (1 + 0.6f * (playerPower() - 1)));
    e.maxHp = e.hp;
    e.speed = 90;
    e.damage = (int)(30 * damageScale());
    e.targetY = clampf(screenH * 0.2f, 130, 200) + safeTop;
    e.shootTimer = 1.6f;
    e.timer2 = 2.5f;
    e.scoreValue = 400 * sector;
    addEnemy(enemies, e);

    bossActive = true;
    showBanner(BOSS_NAMES[e.bossKind], "WARNING");
    sound(7);
    buzz(90);
    setMusic(3);
}

// =============================================================
//  ENEMY ATTACKS
// =============================================================
float angleToPlayer(Enemy& e) {
    return atan2f(player.y - e.y, player.x - e.x);
}

void enemyShoot(Enemy& e, float angle, float speed) {
    int dmg = (int)(11 * damageScale());
    shoot(e.x, e.y + e.radius * 0.5f, angle, speed, dmg, 0, e.isBoss ? 7 : 5.5f, true, B_NORMAL);
}

void dropBomb(Enemy& e) {
    shoot(e.x, e.y + e.radius, PI / 2, 150, (int)(16 * damageScale()), 0, 8, true, B_BOMB);
}

// ring of bullets (bombs and mines burst like this)
void burstRing(float x, float y, int count, float speed, float offset) {
    for (int i = 0; i < count; i++) {
        float a = offset + i * 2 * PI / count;
        shoot(x, y, a, speed, (int)(11 * damageScale()), 0, 5.5f, true, B_NORMAL);
    }
}

// laser: 1 = charging (warning line only), 2 = firing (hurts)
void laserHitsPlayer(float laserX, float fromY, float halfWidth) {
    if (player.alive && player.y > fromY && fabsf(player.x - laserX) < halfWidth + player.radius * 0.5f)
        damagePlayer((int)(20 * damageScale()));
}

// =============================================================
//  KILLING ENEMIES
// =============================================================
void bossDefeated(Enemy& boss) {
    bossActive = false;
    bool flawless = !tookDamageThisSector;
    int reward = 4 + 2 * sector + (flawless ? 2 + sector : 0);    // tougher boss = more ore
    runOre += reward;
    ore += reward;
    saveProgress();                                                 // ore is safe right away

    // Stars (the wish currency) are rare: flawless bosses and every 3rd sector always give one
    int starGift = (flawless || sector % 3 == 0 || rand() % 100 < 30) ? 1 : 0;
    wishStars += starGift;
    starsEarned += starGift;
    saveProgress();

    clearEnemyBullets();
    for (int i = 0; i < 5; i++)
        spawnExplosion(boss.x + randFloat(-50, 50), boss.y + randFloat(-35, 35), 60, i % 2 ? DANGER : skinColor());
    for (int i = 0; i < 12; i++)
        addParticle(P_STAR, boss.x, boss.y, randFloat(-300, 300), randFloat(-300, 300), 1.2f, 18, "#ffd34d");
    spawnOreParticles(boss.x, boss.y, min(40, reward * 2));
    hitStop = 0.35f;
    showBanner("+" + to_string(reward) + " ORE" + (starGift ? "  +1 STAR" : ""), flawless ? "FLAWLESS" : "BOSS DOWN");
    shake(18, 0.8f);
    flashTimer = 0.35f;
    sound(8);
    buzz(160);
    setMusic(2);
}

void killEnemy(Enemy& e) {
    if (e.dead) return;
    e.dead = true;
    kills++;
    combo++;                                           // quick kills build a combo
    comboTimer = 1.6f;
    comboPop = 1;
    score += (int)(e.scoreValue * (1 + min(combo, 20) * 0.05f));
    onPlayerKill(e);                                   // ship passives (abilities.h)
    if (e.radius >= 20 || e.type == HUNTER || e.type == ORBITER || e.type == STALKER) hitStop = fmaxf(hitStop, 0.05f);
    if (player.burstTimer <= 0)
        player.burstCharge = fminf(100, player.burstCharge + 2.2f * player.burstRate);

    if (e.isBoss) { bossDefeated(e); return; }
    spawnExplosion(e.x, e.y, e.radius * 1.6f, e.type == MINE ? DANGER : skinColor());
    if (e.radius >= 15) shake(3, 0.12f);
    sound(e.radius > 20 ? 2 : 1);

    if (e.type == SPLITTER) {                          // split into two minis
        for (int s = -1; s <= 1; s += 2) {
            Enemy* mini = spawnEnemyAt(MINI, e.x + s * 8, e.y);
            mini->vx = s * 130.0f;                     // the two halves fly apart
        }
    }
    if ((e.type == TANK || e.type == LASER || e.type == BOMBER) && rand() % 100 < 15) {
        ore += 1;                                      // rare ore from big enemies
        runOre += 1;
        spawnOreParticles(e.x, e.y, 2);
    }
}

void damageEnemy(Enemy& e, int amount) {
    if (e.dead || amount <= 0) return;
    e.hp -= amount;
    e.flash = 0.06f;
    if (player.burstTimer <= 0)
        player.burstCharge = fminf(100, player.burstCharge + 0.3f * player.burstRate);
    if (e.hp <= 0) killEnemy(e);
}

// =============================================================
//  MOVING EVERY ENEMY
// =============================================================
void updateBoss(Enemy& e, float dt) {
    if (e.phase == 0) {                                // flying in
        e.y += e.speed * dt;
        if (e.y >= e.targetY) { e.phase = 1; e.age = 0; }
        return;
    }
    bool angry = e.hp < e.maxHp / 2;                  // faster at half HP
    e.x = fieldW / 2 + sinf(e.age * (angry ? 0.85f : 0.6f)) * fieldW * 0.28f;
    e.shootTimer -= dt;
    e.timer2 -= dt;

    if (e.bossKind == 0) {                            // MONOLITH: bullet fans
        if (e.shootTimer <= 0) {
            for (int i = -3; i <= 3; i++) enemyShoot(e, PI / 2 + i * 0.19f, 230);
            if (angry) for (int i = -3; i <= 2; i++) enemyShoot(e, PI / 2 + (i + 0.5f) * 0.19f, 170);
            e.shootTimer = angry ? 0.95f : 1.4f;
        }
    } else if (e.bossKind == 1) {                     // HALO: spiral
        if (e.shootTimer <= 0) {
            enemyShoot(e, e.angle, 170);
            if (angry) enemyShoot(e, e.angle + PI, 170);
            e.angle += 0.37f;
            e.shootTimer = 0.1f;
        }
    } else if (e.bossKind == 2) {                     // HYDRA: aimed triples + wasps
        if (e.shootTimer <= 0) {
            float a = angleToPlayer(e);
            for (int i = -1; i <= 1; i++) enemyShoot(e, a + i * 0.15f, 300);
            e.shootTimer = angry ? 1.0f : 1.5f;
        }
        if (e.timer2 <= 0) {
            for (int i = 0; i < 4; i++) spawnEnemyAt(WASP, e.x + (i - 1.5f) * 30, e.y + 30);
            e.timer2 = angry ? 3.5f : 5.0f;
        }
    } else if (e.bossKind == 3) {                     // PRISM: laser columns
        if (e.laserState == 0 && e.timer2 <= 0) {
            e.laserState = 1;                          // start charging: show warning lines
            e.aimX = player.x;
            e.aimY = angry ? randFloat(30, fieldW - 30) : -999;
            e.timer2 = 1.0f;
            sound(11);
        } else if (e.laserState == 1 && e.timer2 <= 0) {
            e.laserState = 2;                          // fire!
            e.timer2 = 0.9f;
            shake(5, 0.9f);
            sound(12);
        } else if (e.laserState == 2) {
            laserHitsPlayer(e.aimX, e.y, 15);
            if (e.aimY > -999) laserHitsPlayer(e.aimY, e.y, 15);
            if (e.timer2 <= 0) { e.laserState = 0; e.timer2 = angry ? 1.8f : 2.6f; }
        }
        if (e.shootTimer <= 0 && e.laserState == 0) {
            float a = angleToPlayer(e);
            for (int i = -2; i <= 2; i++) enemyShoot(e, a + i * 0.12f, 240);
            e.shootTimer = 1.2f;
        }
    } else {                                          // CARRIER: bombs, mines, divers
        if (e.shootTimer <= 0) {
            dropBomb(e);
            Enemy side = e;
            side.x = e.x - 40; dropBomb(side);
            side.x = e.x + 40; dropBomb(side);
            e.shootTimer = angry ? 1.3f : 1.8f;
        }
        if (e.timer2 <= 0) {
            spawnEnemyAt(MINE, e.x - 50, e.y + 20);
            spawnEnemyAt(MINE, e.x + 50, e.y + 20);
            if (angry) spawnEnemyAt(DIVER, e.x, e.y + 30);
            e.timer2 = 2.6f;
        }
    }
}

void updateEnemy(Enemy& e, float dt) {
    int t = e.type;
    if (t == DRIFTER) {
        e.y += e.speed * dt;
    } else if (t == WEAVER) {
        e.y += e.speed * dt;
        e.x = e.baseX + sinf(e.age * 3.2f) * 52;
        e.shootTimer -= dt;
        if (e.shootTimer <= 0 && e.y > 40) { enemyShoot(e, PI / 2, 210); e.shootTimer = 2.2f; }
    } else if (t == DIVER) {
        if (e.phase == 0) {
            e.y += e.speed * dt;
            if (e.y > screenH * 0.24f) {               // lock on and dive
                float a = angleToPlayer(e);
                e.vx = cosf(a) * 470 * speedScale();
                e.vy = sinf(a) * 470 * speedScale();
                e.phase = 1;
                sound(13);
            }
        } else {
            e.x += e.vx * dt;
            e.y += e.vy * dt;
            if (randFloat(0, 1) < 0.5f) addParticle(P_DOT, e.x, e.y - 8, 0, -60, 0.2f, 2, DANGER);
        }
    } else if (t == GUNNER || t == LASER || t == SPINNER || t == SNIPER) {
        // these four fly to a spot, stay a while, then leave
        if (e.phase == 0) {
            e.y += e.speed * dt;
            if (e.y >= e.targetY) { e.phase = 1; e.age = 0; }
        } else if (e.phase == 2) {
            e.y += 200 * dt;
        } else {
            e.shootTimer -= dt;
            if (t == GUNNER) {
                if (e.shootTimer <= 0) { enemyShoot(e, angleToPlayer(e), 280); e.shootTimer = 1.3f; }
                if (e.age > 6) e.phase = 2;
            } else if (t == SPINNER) {
                e.angle += 2.2f * dt;
                if (e.shootTimer <= 0) {
                    for (int k = 0; k < 4; k++) enemyShoot(e, e.angle + k * PI / 2, 165);
                    e.shootTimer = 0.32f;
                }
                if (e.age > 6) e.phase = 2;
            } else if (t == LASER) {
                e.timer2 -= dt;
                if (e.laserState == 0 && e.timer2 <= 0) {
                    e.laserState = 1; e.timer2 = 1.0f; e.aimX = e.x; sound(11);
                } else if (e.laserState == 1 && e.timer2 <= 0) {
                    e.laserState = 2; e.timer2 = 0.8f; sound(12);
                } else if (e.laserState == 2) {
                    laserHitsPlayer(e.x, e.y, 9);
                    if (e.timer2 <= 0) { e.laserState = 0; e.timer2 = 1.4f; e.phase = (e.age > 7) ? 2 : 1; }
                }
                if (e.laserState == 0) e.x += sinf(e.age * 1.3f) * 40 * dt;      // drift between shots
            } else {                                                           // SNIPER
                e.timer2 += dt;
                if (e.timer2 < 1.1f) { e.aimX = player.x; e.aimY = player.y; }  // tracking you
                if (e.timer2 >= 1.45f) {                                        // fire!
                    float a = atan2f(e.aimY - e.y, e.aimX - e.x);
                    shoot(e.x, e.y + 10, a, 950, (int)(22 * damageScale()), 0, 4, true, B_SNIPE);
                    e.timer2 = 0;
                    e.angle += 1;
                    sound(14);
                    if (e.angle >= 2) e.phase = 2;
                }
            }
        }
    } else if (t == TANK) {
        e.y += e.speed * dt;
        e.shootTimer -= dt;
        if (e.shootTimer <= 0 && e.y > 0) {
            for (int i = -2; i <= 2; i++) enemyShoot(e, PI / 2 + i * 0.22f, 190);
            e.shootTimer = 2.4f;
        }
    } else if (t == BOMBER) {
        e.y += e.speed * dt;
        e.x = e.baseX + sinf(e.age * 1.4f) * 70;
        e.shootTimer -= dt;
        if (e.shootTimer <= 0 && e.y > 20) { dropBomb(e); e.shootTimer = 1.7f; }
    } else if (t == SPLITTER) {
        e.y += e.speed * dt;
        e.x = e.baseX + sinf(e.age * 2) * 24;
    } else if (t == MINI) {
        e.x += e.vx * dt;
        e.vx *= 0.97f;
        e.y += e.speed * dt;
    } else if (t == MINELAYER) {
        e.x += e.vx * dt;
        e.shootTimer -= dt;
        if (e.shootTimer <= 0 && e.x > 10 && e.x < fieldW - 10) {
            spawnEnemyAt(MINE, e.x, e.y + 14);
            e.shootTimer = 0.75f;
        }
        if (e.age > 1 && (e.x < -60 || e.x > fieldW + 60)) e.dead = true;
    } else if (t == MINE) {
        e.y += e.speed * dt;
        float d = distance(e.x, e.y, player.x, player.y);
        if (e.phase == 0 && d < 85 && player.alive) { e.phase = 1; e.timer2 = 0.55f; sound(11); }
        if (e.phase == 1) {
            e.timer2 -= dt;
            if (e.timer2 <= 0) {                       // boom: ring of bullets
                e.dead = true;
                burstRing(e.x, e.y, 8, 190, randFloat(0, 1));
                spawnExplosion(e.x, e.y, 24, DANGER);
                sound(2);
                if (d < 50) damagePlayer(e.damage);
            }
        }
    } else if (t == HUNTER || t == ORBITER || t == STALKER) {
        // these three STAY on screen and keep fighting until you destroy them
        if (e.phase == 0) {
            e.y += e.speed * dt;
            if (e.y >= e.targetY) { e.phase = 1; e.baseX = e.x; e.aimY = e.y; e.age = 0; e.timer2 = 0; }
        } else if (t == HUNTER) {                      // strafe after you, fire 3-shot bursts
            e.x += clampf(player.x - e.x, -1, 1) * fminf(fabsf(player.x - e.x), e.speed * dt);
            e.y = e.aimY + sinf(e.age * 2) * 12;
            e.shootTimer -= dt;
            if (e.shootTimer <= 0) {
                enemyShoot(e, angleToPlayer(e), 330);
                e.angle += 1;
                e.shootTimer = (e.angle >= 3) ? 1.8f : 0.12f;
                if (e.angle >= 3) e.angle = 0;
            }
        } else if (t == ORBITER) {                     // circle a point, fire rings
            e.angle += 1.6f * dt;
            e.x = clampf(e.baseX, 80, fieldW - 80) + cosf(e.angle) * 70;
            e.y = e.aimY + sinf(e.angle) * 40;
            e.shootTimer -= dt;
            if (e.shootTimer <= 0) { burstRing(e.x, e.y, 6, 170, e.angle); e.shootTimer = 2.6f; }
        } else {                                       // STALKER: shadow you, then lunge
            if (e.phase == 1) {
                e.x += clampf(player.x - e.x, -1, 1) * fminf(fabsf(player.x - e.x), 120 * dt);
                e.timer2 += dt;
                e.shootTimer -= dt;
                if (e.shootTimer <= 0) { enemyShoot(e, angleToPlayer(e), 260); e.shootTimer = 2.4f; }
                if (e.timer2 > 3.2f) { e.phase = 2; e.timer2 = 0; sound(13); }
            } else if (e.phase == 2) {                 // lunge down
                e.y += 560 * dt;
                e.timer2 += dt;
                addParticle(P_DOT, e.x, e.y - 10, 0, -80, 0.2f, 2.5f, DANGER);
                if (e.y > player.y - 40 || e.timer2 > 0.8f) e.phase = 3;
            } else {                                   // climb back up
                e.y -= 300 * dt;
                if (e.y <= e.aimY) { e.y = e.aimY; e.phase = 1; e.timer2 = 0; }
            }
        }
    } else if (t == WASP) {
        e.y += e.speed * dt;
        e.x = e.baseX + sinf(e.age * 7 + e.id) * 34;
        e.baseX += clampf(player.x - e.baseX, -1, 1) * 60 * dt;      // drifts toward you
    } else {
        updateBoss(e, dt);
    }
}

void updateEnemies(float dt) {
    for (EnemyNode* n = enemies; n != NULL; n = n->next) {   // traverse the linked list
        Enemy& e = n->data;
        if (e.dead) continue;
        e.age += dt;
        if (e.flash > 0) e.flash -= dt;
        updateEnemy(e, dt);
        if (e.dead) continue;

        if (e.y > screenH + 60 || e.x < -90 || e.x > fieldW + 90) {    // left the screen
            e.dead = true;
            continue;
        }
        // crashed into the player
        if (player.alive && e.type != MINE && distance(e.x, e.y, player.x, player.y) < e.radius + player.radius * 0.8f) {
            if (player.shieldTimer > 0) {
                if (!e.isBoss) killEnemy(e);           // Aegis rams small enemies
            } else {
                damagePlayer(e.damage);
                if (!e.isBoss) killEnemy(e);
            }
        }
    }
}

// =============================================================
//  DRAWING ENEMIES
// =============================================================
void drawLaser(float x, float fromY, int stateOfLaser, float width, float timer) {
    if (stateOfLaser == 1) {                           // warning line
        setAlpha(0.35f + 0.35f * sinf(gameTime * 30));
        drawLine(x, fromY, x, screenH, 1.5f, WARN);
        setAlpha(1);
    } else if (stateOfLaser == 2) {                    // the beam
        float w = width * (0.85f + 0.15f * sinf(gameTime * 60));
        setBlend(1);
        setAlpha(0.45f);
        drawRect(x - w, fromY, w * 2, screenH - fromY, DANGER);
        setAlpha(0.9f);
        drawRect(x - w * 0.3f, fromY, w * 0.6f, screenH - fromY, WHITE);
        setAlpha(1);
        drawSprite(S_GLOW, x, fromY, w * 6, w * 6, 0, 0.9f, DANGER);
        setBlend(0);
    }
}

void drawEnemy(Enemy& e) {
    float r = e.radius;
    bool hit = e.flash > 0;
    const char* body = hit ? WHITE : "#f2f3f7";
    const char* shade = "#a9aebb";

    // red danger glow under every enemy
    setBlend(1);
    drawSprite(S_GLOW, e.x, e.y, r * 3.4f, r * 3.4f, 0, e.isBoss ? 0.5f : 0.3f, DANGER);
    setBlend(0);

    int t = e.type;
    if (t == DRIFTER) {
        drawCircle(e.x, e.y, r, body);
        drawCircle(e.x, e.y, r * 0.5f, BLACK);
        drawCircle(e.x, e.y, r * 0.22f, DANGER);
    } else if (t == WEAVER) {
        drawTriangle(e.x, e.y - r, e.x - r, e.y, e.x + r, e.y, body);
        drawTriangle(e.x, e.y + r, e.x - r, e.y, e.x + r, e.y, shade);
        drawLine(e.x - r * 1.6f, e.y - 2, e.x - r, e.y, 2, body);
        drawLine(e.x + r * 1.6f, e.y - 2, e.x + r, e.y, 2, body);
        drawCircle(e.x, e.y, r * 0.25f, DANGER);
    } else if (t == DIVER) {
        drawTriangle(e.x, e.y + r * 1.3f, e.x - r, e.y - r, e.x + r, e.y - r, body);
        drawTriangle(e.x, e.y + r * 0.2f, e.x - r * 0.45f, e.y - r, e.x + r * 0.45f, e.y - r, BLACK);
    } else if (t == GUNNER) {
        drawRoundRect(e.x - r, e.y - r, r * 2, r * 2, 5, 0, body, 1);
        drawRoundRect(e.x - r * 0.55f, e.y - r * 0.55f, r * 1.1f, r * 1.1f, 3, 0, BLACK, 1);
        float a = angleToPlayer(e);
        drawLine(e.x, e.y, e.x + cosf(a) * r * 1.3f, e.y + sinf(a) * r * 1.3f, 4, body);
        drawCircle(e.x, e.y, 3, DANGER);
    } else if (t == TANK) {
        for (int i = 0; i < 6; i++) {                  // hexagon from 6 triangles
            float a1 = i * PI / 3, a2 = (i + 1) * PI / 3;
            drawTriangle(e.x, e.y, e.x + cosf(a1) * r, e.y + sinf(a1) * r, e.x + cosf(a2) * r, e.y + sinf(a2) * r,
                         i % 2 ? body : shade);
        }
        drawCircle(e.x, e.y, r * 0.5f, BLACK);
        drawRing(e.x, e.y, r * 0.5f, 2, body);
        drawCircle(e.x, e.y, r * 0.18f, DANGER);
    } else if (t == LASER) {
        drawRoundRect(e.x - r * 1.3f, e.y - r * 0.7f, r * 2.6f, r * 1.4f, r * 0.7f, 0, body, 1);   // eye shape
        drawCircle(e.x, e.y, r * 0.55f, BLACK);
        float glow = (e.laserState == 1) ? 0.6f + 0.4f * sinf(gameTime * 30) : (e.laserState == 2 ? 1 : 0.4f);
        setBlend(1);
        drawSprite(S_GLOW, e.x, e.y, r * 2.2f, r * 2.2f, 0, glow, DANGER);
        setBlend(0);
        drawCircle(e.x, e.y, r * 0.25f, DANGER);
    } else if (t == BOMBER) {
        drawRoundRect(e.x - r * 1.4f, e.y - r * 0.6f, r * 2.8f, r * 1.2f, 6, 0, body, 1);
        drawTriangle(e.x - r * 1.4f, e.y, e.x - r * 2, e.y - r * 0.8f, e.x - r, e.y - r * 0.5f, shade);
        drawTriangle(e.x + r * 1.4f, e.y, e.x + r * 2, e.y - r * 0.8f, e.x + r, e.y - r * 0.5f, shade);
        drawCircle(e.x, e.y + r * 0.2f, r * 0.4f, BLACK);
        if (e.shootTimer < 0.4f) drawCircle(e.x, e.y + r * 0.2f, r * 0.25f, DANGER);
    } else if (t == SPLITTER) {
        drawTriangle(e.x - 2, e.y - r, e.x - r - 2, e.y + r * 0.8f, e.x - 2, e.y + r * 0.8f, body);
        drawTriangle(e.x + 2, e.y - r, e.x + r + 2, e.y + r * 0.8f, e.x + 2, e.y + r * 0.8f, body);
        setBlend(1);
        drawLine(e.x, e.y - r, e.x, e.y + r, 2, DANGER);
        setBlend(0);
    } else if (t == MINI) {
        drawTriangle(e.x, e.y + r, e.x - r, e.y - r * 0.7f, e.x + r, e.y - r * 0.7f, body);
    } else if (t == SNIPER) {
        drawTriangle(e.x, e.y + r * 1.8f, e.x - r * 0.6f, e.y, e.x + r * 0.6f, e.y, body);
        drawTriangle(e.x, e.y - r * 1.2f, e.x - r * 0.6f, e.y, e.x + r * 0.6f, e.y, shade);
        drawCircle(e.x, e.y, 3, DANGER);
        if (e.phase == 1) {                            // red aim line
            setAlpha(e.timer2 < 1.1f ? 0.25f : 0.7f + 0.3f * sinf(gameTime * 50));
            float a = atan2f(e.aimY - e.y, e.aimX - e.x);
            drawLine(e.x, e.y, e.x + cosf(a) * 1400, e.y + sinf(a) * 1400, e.timer2 < 1.1f ? 1 : 2, DANGER);
            setAlpha(1);
        }
    } else if (t == MINELAYER) {
        drawRoundRect(e.x - r * 1.3f, e.y - r * 0.8f, r * 2.6f, r * 1.6f, 8, 0, body, 1);
        drawRect(e.x - r * 0.9f, e.y - 2, r * 1.8f, 4, BLACK);
        drawCircle(e.x - r * 0.5f, e.y + r * 0.9f, 3, DANGER);
        drawCircle(e.x + r * 0.5f, e.y + r * 0.9f, 3, DANGER);
    } else if (t == MINE) {
        for (int i = 0; i < 4; i++) {
            float a = gameTime * 2 + i * PI / 2;
            drawLine(e.x, e.y, e.x + cosf(a) * r * 1.6f, e.y + sinf(a) * r * 1.6f, 2, shade);
        }
        drawCircle(e.x, e.y, r, "#2a2c33");
        bool blink = e.phase == 1 ? fmodf(gameTime, 0.12f) < 0.06f : fmodf(gameTime, 1.0f) < 0.15f;
        drawCircle(e.x, e.y, r * 0.45f, blink ? DANGER : "#55303a");
    } else if (t == SPINNER) {
        for (int k = 0; k < 4; k++) {
            float a = e.angle + k * PI / 2;
            drawTriangle(e.x, e.y, e.x + cosf(a) * r * 1.4f, e.y + sinf(a) * r * 1.4f,
                         e.x + cosf(a + 0.6f) * r, e.y + sinf(a + 0.6f) * r, body);
        }
        drawCircle(e.x, e.y, r * 0.45f, BLACK);
        drawCircle(e.x, e.y, r * 0.2f, DANGER);
    } else if (t == HUNTER) {
        drawTriangle(e.x, e.y + r * 1.3f, e.x - r * 1.3f, e.y - r * 0.8f, e.x + r * 1.3f, e.y - r * 0.8f, body);
        drawRect(e.x - r * 1.1f, e.y - r * 0.2f, 4, r * 1.2f, shade);          // twin cannons
        drawRect(e.x + r * 1.1f - 4, e.y - r * 0.2f, 4, r * 1.2f, shade);
        drawRect(e.x - r * 0.6f, e.y - r * 0.35f, r * 1.2f, 4, DANGER);       // red visor
        drawTriangle(e.x, e.y + r * 0.6f, e.x - r * 0.4f, e.y, e.x + r * 0.4f, e.y, BLACK);
    } else if (t == ORBITER) {
        drawRing(e.x, e.y, r, 3, body);
        for (int k = 0; k < 3; k++) {
            float a = -e.angle * 2 + k * 2 * PI / 3;
            drawCircle(e.x + cosf(a) * r * 1.35f, e.y + sinf(a) * r * 1.35f, 4, body);
        }
        drawCircle(e.x, e.y, r * 0.5f, shade);
        drawCircle(e.x, e.y, r * 0.22f, DANGER);
    } else if (t == STALKER) {
        drawTriangle(e.x - 2, e.y - r, e.x - r * 1.3f, e.y + r * 0.2f, e.x - 4, e.y + r * 1.3f, body);   // pincers
        drawTriangle(e.x + 2, e.y - r, e.x + r * 1.3f, e.y + r * 0.2f, e.x + 4, e.y + r * 1.3f, body);
        drawCircle(e.x, e.y - r * 0.1f, r * 0.42f, BLACK);
        bool angry = e.phase == 2;
        drawCircle(e.x, e.y - r * 0.1f, r * 0.24f, angry ? WHITE : DANGER);
    } else if (t == WASP) {
        float flap = sinf(gameTime * 40) * 3;
        drawLine(e.x - 3, e.y, e.x - 10, e.y - 4 + flap, 1.5f, shade);
        drawLine(e.x + 3, e.y, e.x + 10, e.y - 4 + flap, 1.5f, shade);
        drawTriangle(e.x, e.y + r, e.x - r * 0.7f, e.y - r * 0.6f, e.x + r * 0.7f, e.y - r * 0.6f, body);
    } else {
        // ---------------- bosses ----------------
        float pulse = sinf(gameTime * 3) * 3;
        if (e.bossKind == 0) {                         // MONOLITH
            drawRoundRect(e.x - r, e.y - r * 0.85f, r * 2, r * 1.7f, 10, 0, body, 1);
            for (int i = -1; i <= 1; i++) drawRect(e.x - r * 0.7f, e.y + i * r * 0.45f - 3, r * 1.4f, 6, BLACK);
            drawRect(e.x - r * 0.2f, e.y - 3, r * 0.4f, 6, DANGER);
            drawRect(e.x - r * 1.25f, e.y - r * 0.5f, r * 0.2f, r, shade);
            drawRect(e.x + r * 1.05f, e.y - r * 0.5f, r * 0.2f, r, shade);
        } else if (e.bossKind == 1) {                  // HALO
            drawRing(e.x, e.y, r + pulse, 4, body);
            drawRing(e.x, e.y, r * 0.62f, 2, shade);
            for (int i = 0; i < 8; i++) {
                float a = e.angle + i * PI / 4;
                drawCircle(e.x + cosf(a) * r * 0.82f, e.y + sinf(a) * r * 0.82f, 5, body);
            }
            drawCircle(e.x, e.y, r * 0.3f, body);
            drawCircle(e.x, e.y, r * 0.15f, DANGER);
        } else if (e.bossKind == 2) {                  // HYDRA: three heads
            drawTriangle(e.x, e.y + r * 0.9f, e.x - r * 1.1f, e.y - r * 0.6f, e.x + r * 1.1f, e.y - r * 0.6f, body);
            for (int i = -1; i <= 1; i++) {
                float hx = e.x + i * r * 0.75f, hy = e.y + r * 0.5f + (i == 0 ? r * 0.35f : 0) + sinf(gameTime * 4 + i) * 3;
                drawCircle(hx, hy, r * 0.28f, shade);
                drawCircle(hx, hy, r * 0.12f, DANGER);
            }
            drawTriangle(e.x, e.y + r * 0.1f, e.x - r * 0.45f, e.y - r * 0.45f, e.x + r * 0.45f, e.y - r * 0.45f, BLACK);
        } else if (e.bossKind == 3) {                  // PRISM
            drawTriangle(e.x, e.y - r, e.x - r * 0.9f, e.y, e.x + r * 0.9f, e.y, body);
            drawTriangle(e.x, e.y + r * 1.1f, e.x - r * 0.9f, e.y, e.x + r * 0.9f, e.y, shade);
            drawLine(e.x, e.y - r, e.x, e.y + r * 1.1f, 2, BLACK);
            drawLine(e.x - r * 0.9f, e.y, e.x + r * 0.9f, e.y, 2, BLACK);
            setBlend(1);
            drawSprite(S_GLOW, e.x, e.y, r * 1.6f, r * 1.6f, 0, e.laserState ? 1 : 0.5f, DANGER);
            setBlend(0);
        } else {                                       // CARRIER
            drawRoundRect(e.x - r * 1.5f, e.y - r * 0.55f, r * 3, r * 1.1f, 12, 0, body, 1);
            drawTriangle(e.x - r * 1.5f, e.y - r * 0.4f, e.x - r * 2.1f, e.y + r * 0.6f, e.x - r * 1.2f, e.y + r * 0.5f, shade);
            drawTriangle(e.x + r * 1.5f, e.y - r * 0.4f, e.x + r * 2.1f, e.y + r * 0.6f, e.x + r * 1.2f, e.y + r * 0.5f, shade);
            for (int i = -2; i <= 2; i++) {            // hangar lights
                bool on = fmodf(gameTime * 2 + i * 0.2f, 1) < 0.5f;
                drawRect(e.x + i * r * 0.5f - 5, e.y + r * 0.25f, 10, 5, on ? DANGER : "#3a2026");
            }
            drawRect(e.x - r, e.y - r * 0.15f, r * 2, 4, BLACK);
        }
        return;
    }

    // tiny health bar for damaged enemies
    if (e.hp < e.maxHp && e.hp > 0 && t != MINE) {
        drawRect(e.x - r, e.y - r - 9, r * 2, 2, DARK);
        drawRect(e.x - r, e.y - r - 9, r * 2 * e.hp / e.maxHp, 2, WHITE);
    }
}

void drawEnemies() {
    // lasers first so they are under the ships
    for (EnemyNode* n = enemies; n != NULL; n = n->next) {
        Enemy& e = n->data;
        if (e.type == LASER && e.laserState) drawLaser(e.aimX, e.y + e.radius * 0.5f, e.laserState, 8, e.timer2);
        if (e.isBoss && e.bossKind == 3 && e.laserState) {
            drawLaser(e.aimX, e.y + e.radius, e.laserState, 14, e.timer2);
            if (e.aimY > -999) drawLaser(e.aimY, e.y + e.radius, e.laserState, 14, e.timer2);
        }
    }
    for (EnemyNode* n = enemies; n != NULL; n = n->next) drawEnemy(n->data);
}

#endif
