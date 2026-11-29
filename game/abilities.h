/*
 * abilities.h  -  what makes every ship different
 * Owner: Snigdha Chakma
 *
 *   WEAPON   how it shoots (fireWeapon)
 *   PASSIVE  a bonus that is always on (onPlayerKill, updateAbilities)
 *   SKILL    Q / left button, has a cooldown (useSkillNow)
 *   BURST    E / right button, charges as you destroy enemies (useBurstNow)
 *
 *   minions[]  -> fixed-size array of helpers (wingmen, blades, drones ...)
 */
#ifndef ABILITIES_H
#define ABILITIES_H

#include "game_state.h"
#include "effects.h"
#include "player.h"

// how strong the Burst is: the ship's own multiplier + its Burst upgrade level
float burstPower() {
    return ships[selectedShip].burstPower * (1 + 0.10f * ships[selectedShip].level[TR_BURST]);
}

// damage of one volley compared to one normal bullet (used for the Hangar's damage-per-second)
float volleyPower(int ship) {
    int n = ships[ship].bullets;
    if (ship == SHIP_ARROW)  return (n + 1) * 0.6f;
    if (ship == SHIP_NOVA)   return n + 2;
    if (ship == SHIP_AEGIS)  return n * 1.5f;            // + explosion
    if (ship == SHIP_SERAPH) return n * 0.5f + 0.4f;     // + feathers
    return n;
}

// Lance passive WEAK POINT: +50% damage to bosses and big enemies
float hitBonus(Enemy& e) {
    if (selectedShip == SHIP_LANCE && (e.isBoss || e.radius >= 20)) return 1.5f;
    return 1.0f;
}

Enemy* closestEnemy(float x, float y) {
    Enemy* best = NULL;
    float bestD = 1e9f;
    for (EnemyNode* n = enemies; n != NULL; n = n->next) {
        if (n->data.dead || n->data.y < 0 || n->data.type == MINE) continue;
        float d = distance(x, y, n->data.x, n->data.y);
        if (d < bestD) { bestD = d; best = &n->data; }
    }
    return best;
}

// =============================================================
//  WEAPONS
// =============================================================
// one shot from the player (adds CRITICAL and HOMING power-ups)
void playerShot(float x, float y, float angle, float speed, float dmgMul, int kind, float radius, int pierce) {
    float dmg = player.damage * dmgMul;
    if (selectedShip == SHIP_ARROW) dmg *= 1 + 0.05f * min(10, player.momentumKills / 10);   // Arrow passive MOMENTUM
    if (player.ascendTimer > 0) dmg *= 1.4f;
    bool crit = rand() % 100 < player.critChance;
    if (crit) { dmg *= 3; radius += 2; }
    if (kind == B_NORMAL && rand() % 100 < player.homingChance) kind = B_HOMING;
    shoot(x, y, angle, speed, (int)(dmg + 0.5f), pierce, radius, false, kind);
    if (crit) bullets->data.extra = 9;               // remember it was a critical (for the big spark)
}

void fireWeapon() {
    float x = player.x, y = player.y - 24;
    int n = player.bulletCount;
    float up = -PI / 2;
    player.volley++;

    if (selectedShip == SHIP_ARROW) {                 // TWIN BLASTERS: straight shots side by side
        for (int i = 0; i < n + 1; i++) playerShot(x + (i - n / 2.0f) * 9, y, up, 860, 0.6f, B_NORMAL, 4, 0);
    } else if (selectedShip == SHIP_SWIFT) {          // RAPID NEEDLES: fast, slightly wobbly
        for (int i = 0; i < n; i++) playerShot(x + ((player.volley + i) % 2 ? 5 : -5), y, up + randFloat(-0.05f, 0.05f), 1000, 1, B_NORMAL, 3, 0);
    } else if (selectedShip == SHIP_NOVA) {           // WAVE ORBS: a fan of orbs
        int count = n + 2;
        for (int i = 0; i < count; i++) playerShot(x, y, up + (i - (count - 1) / 2.0f) * 0.2f, 640, 1, B_NORMAL, 5, 0);
    } else if (selectedShip == SHIP_AEGIS) {          // HEAVY SHELLS: explode on impact
        for (int i = 0; i < n; i++) playerShot(x + (i - (n - 1) / 2.0f) * 12, y, up, 620, 1, B_SHELL, 7, 0);
    } else if (selectedShip == SHIP_LANCE) {          // RAILGUN: goes through every enemy
        for (int i = 0; i < n; i++) playerShot(x + (i - (n - 1) / 2.0f) * 10, y - 6, up, 1700, 1, B_RAIL, 4, 99);
    } else if (selectedShip == SHIP_SERAPH) {         // LIGHT LANCES + homing feathers
        for (int i = 0; i < n; i++) playerShot(x + (i - (n - 1) / 2.0f) * 10, y, up + (i - (n - 1) / 2.0f) * 0.05f, 880, 0.5f, B_NORMAL, 4, 0);
        if (player.volley % 4 == 0)
            for (int s = -1; s <= 1; s += 2) playerShot(x + s * 16, y + 10, up + s * 0.9f, 600, 0.8f, B_HOMING, 4, 0);
    } else if (selectedShip == SHIP_HIVE) {           // SEEKER MISSILES: they curve towards enemies
        for (int i = 0; i < n; i++) {
            float side = (i % 2 == 0) ? -1 : 1;
            playerShot(x + side * 12, y + 6, up + side * 0.5f, 560, 1, B_HOMING, 4, 0);
        }
    } else {                                          // ECLIPSE: SPIRAL SHOTS that twist around each other
        for (int i = 0; i < n; i++) {
            shoot(x, y, up, 780, 0, 0, 4, false, B_WAVE);   // made here, damage set below
            BulletNode* b = bullets;                       // the new bullet is the first node
            b->data.extra = (i % 2 == 0) ? 1 : -1;
            float dmg = player.damage * (rand() % 100 < player.critChance ? 3 : 1);
            b->data.damage = (int)dmg;
        }
    }
    for (int g = 0; g < player.sideGuns; g++)         // SIDE GUNS power-up
        for (int s = -1; s <= 1; s += 2) playerShot(x + s * 14, y + 14, up + s * (0.55f + g * 0.2f), 760, 0.7f, B_NORMAL, 3, 0);
    if (player.ascendTimer > 0)                       // Seraph burst: a wide fan of light
        for (int i = 0; i < 5; i++) playerShot(x, y, up + (i - 2) * 0.2f, 900, 0.5f, B_NORMAL, 4, 0);
}

// =============================================================
//  MINIONS (helpers from Bursts and power-ups)
// =============================================================
Minion* addMinion(int kind, int slot, float angle, float life) {
    for (int i = 0; i < MAX_MINIONS; i++) {
        if (minions[i].active) continue;
        Minion& m = minions[i];
        m.kind = kind;
        m.slot = slot;
        m.angle = angle;
        m.x = player.x;
        m.y = player.y - 10;
        m.vx = cosf(angle) * 420;
        m.vy = sinf(angle) * 420;
        m.life = life;
        m.shootTimer = randFloat(0.1f, 0.4f);
        m.active = true;
        return &m;
    }
    return NULL;
}

int countMinions(int kind) {
    int c = 0;
    for (int i = 0; i < MAX_MINIONS; i++) if (minions[i].active && minions[i].kind == kind) c++;
    return c;
}

// a drone that stays for the whole run (Hive passive, DRONE power-up)
void addDrone() {
    addMinion(M_DRONE, countMinions(M_DRONE), 0, 99999);
}

void steerTo(Minion& m, float tx, float ty, float speed, float turn, float dt) {
    float dx = tx - m.x, dy = ty - m.y;
    float d = sqrtf(dx * dx + dy * dy) + 0.01f;
    m.vx += (dx / d * speed - m.vx) * fminf(1, turn * dt);
    m.vy += (dy / d * speed - m.vy) * fminf(1, turn * dt);
}

void updateMinions(float dt) {
    float power = burstPower();
    for (int i = 0; i < MAX_MINIONS; i++) {
        Minion& m = minions[i];
        if (!m.active) continue;
        m.life -= dt;
        m.shootTimer -= dt;
        Enemy* t = closestEnemy(m.x, m.y);
        bool moves = true;

        if (m.kind == M_NEEDLE) {                       // Hive SWARM: hunts an enemy and explodes
            if (t) {
                steerTo(m, t->x, t->y, 720, 7, dt);
                if (distance(m.x, m.y, t->x, t->y) < t->radius + 8) {
                    damageEnemy(*t, (int)(player.damage * 5 * player.skillPower * hitBonus(*t)));
                    spawnExplosion(m.x, m.y, 22, skinColor());
                    m.active = false;
                    continue;
                }
            } else {                                    // nothing to hunt: fly up and fade away
                steerTo(m, m.x, -100, 600, 3, dt);
                if (m.life > 0.8f) m.life -= dt * 2;
            }
        } else if (m.kind == M_WINGMAN) {               // Arrow WINGMEN: fly beside you and shoot
            m.x += (player.x + (m.slot == 0 ? -48 : 48) - m.x) * fminf(1, dt * 8);
            m.y += (player.y + 14 - m.y) * fminf(1, dt * 8);
            moves = false;
            if (m.shootTimer <= 0) {
                playerShot(m.x, m.y - 16, -PI / 2, 860, 0.9f * power, B_NORMAL, 4, 0);
                m.shootTimer = player.fireDelay;
            }
        } else if (m.kind == M_BLADE) {                 // Swift RAZOR RING: blades spin around you
            m.angle += 4.5f * dt;
            m.x = player.x + cosf(m.angle) * 74;
            m.y = player.y - 10 + sinf(m.angle) * 74;
            moves = false;
            for (EnemyNode* e = enemies; e != NULL; e = e->next)
                if (!e->data.dead && m.shootTimer <= 0 && distance(m.x, m.y, e->data.x, e->data.y) < e->data.radius + 14) {
                    damageEnemy(e->data, (int)(player.damage * 1.6f * power));
                    spawnSparks(m.x, m.y, 4, 220, skinColor());
                    m.shootTimer = 0.12f;
                }
            for (BulletNode* b = bullets; b != NULL; b = b->next)
                if (b->data.fromEnemy && distance(b->data.x, b->data.y, m.x, m.y) < 18) {
                    b->data.dead = true;
                    spawnSparks(b->data.x, b->data.y, 3, 120, skinColor());
                }
        } else if (m.kind == M_DRONE) {                 // DRONE: follows you, shoots homing darts
            float side = (m.slot % 2 == 0) ? -1 : 1;
            m.x += (player.x + side * (38 + 18 * (m.slot / 2)) - m.x) * fminf(1, dt * 6);
            m.y += (player.y + 6 + sinf(gameTime * 3 + m.slot) * 6 - m.y) * fminf(1, dt * 6);
            moves = false;
            if (t && m.shootTimer <= 0) {
                shoot(m.x, m.y - 6, -PI / 2, 700, (int)(player.damage * 0.6f + 1), 0, 3, false, B_HOMING);
                m.shootTimer = 0.45f;
            }
        } else if (m.kind == M_CARRIER) {               // Hive MOTHERSHIP: floats above you, fires missiles
            m.x += (player.x - m.x) * fminf(1, dt * 2.5f);
            m.y += (player.y - 170 - m.y) * fminf(1, dt * 3);
            moves = false;
            if (m.shootTimer <= 0) {
                for (int s = -1; s <= 1; s += 2)
                    shoot(m.x + s * 24, m.y, -PI / 2 + s * 0.7f, 520, (int)(player.damage * 1.3f * power + 1), 0, 4, false, B_HOMING);
                m.shootTimer = 0.3f;
            }
        } else if (m.kind == M_DARKSUN) {               // Eclipse DARK SUN: lasers at enemies
            m.x += (player.x - m.x) * fminf(1, dt * 1.5f);
            m.y += (screenH * 0.22f - m.y) * fminf(1, dt * 3);
            moves = false;
            if (t && m.shootTimer <= 0) {
                shoot(m.x, m.y, atan2f(t->y - m.y, t->x - m.x), 1800, (int)(player.damage * 2.2f * power + 1), 0, 4, false, B_RAIL);
                m.shootTimer = 0.16f;
            }
        }
        if (moves) {
            m.x += m.vx * dt;
            m.y += m.vy * dt;
        }
        if (m.life <= 0) {
            m.active = false;
            spawnSparks(m.x, m.y, 8, 150, skinColor());
        }
    }
}

void drawMinions() {
    string accent = accentColor();
    const char* c = accent.c_str();
    const char* hull = skins[selectedSkin].hull;
    for (int i = 0; i < MAX_MINIONS; i++) {
        Minion& m = minions[i];
        if (!m.active) continue;
        float fade = fminf(1, m.life * 2);
        if (m.kind == M_WINGMAN) {                     // a small copy of your own ship
            drawShip(selectedShip, selectedSkin, m.x, m.y, 0.5f, 0, true, 0.9f * fade);
        } else if (m.kind == M_CARRIER) {
            glowDot(m.x, m.y, 120, c, 0.35f * fade);
            drawShip(SHIP_HIVE, selectedSkin, m.x, m.y, 1.1f, 0, true, fade);
        } else if (m.kind == M_DARKSUN) {               // a black sun with a burning ring
            setBlend(1);
            drawSprite(S_GLOW, m.x, m.y, 170, 170, 0, 0.6f * fade, c);
            for (int r = 0; r < 10; r++) {
                float a = gameTime * 1.2f + r * PI / 5;
                drawSprite(S_SPARK, m.x + cosf(a) * 36, m.y + sinf(a) * 36, 5, 26, a + PI / 2, 0.9f * fade, c);
            }
            setBlend(0);
            setAlpha(fade);
            drawCircle(m.x, m.y, 28, "#050507");
            drawRing(m.x, m.y, 28, 2.5f, WHITE);
        } else if (m.kind == M_BLADE) {                 // a three-pointed spinning blade
            glowDot(m.x, m.y, 40, c, 0.7f * fade);
            setAlpha(fade);
            float a = gameTime * 14 + m.slot;
            for (int k = 0; k < 3; k++) {
                float b = a + k * 2 * PI / 3;
                drawTriangle(m.x + cosf(b) * 13, m.y + sinf(b) * 13, m.x + cosf(b + 1.9f) * 4, m.y + sinf(b + 1.9f) * 4, m.x, m.y, hull);
            }
            drawCircle(m.x, m.y, 2.5f, c);
        } else if (m.kind == M_DRONE) {                 // a small diamond drone with a glowing eye
            glowDot(m.x, m.y, 30, c, 0.6f);
            drawTriangle(m.x, m.y - 9, m.x - 7, m.y, m.x + 7, m.y, hull);
            drawTriangle(m.x, m.y + 7, m.x - 7, m.y, m.x + 7, m.y, "#9aa0ad");
            drawCircle(m.x, m.y, 2.2f, c);
        } else {                                        // swarm drone: a tiny dart
            glowDot(m.x, m.y, 30, c, 0.75f * fade);
            setAlpha(fade);
            float a = atan2f(m.vy, m.vx);
            float fx = cosf(a), fy = sinf(a), px = -fy, py = fx;
            drawTriangle(m.x + fx * 10, m.y + fy * 10, m.x - fx * 6 + px * 6, m.y - fy * 6 + py * 6, m.x - fx * 6 - px * 6, m.y - fy * 6 - py * 6, hull);
            drawCircle(m.x - fx * 4, m.y - fy * 4, 1.8f, c);
        }
        setAlpha(1);
    }
}

// =============================================================
//  PASSIVES
// =============================================================
int chainDepth = 0;   // stops Nova's shocks from chaining forever

void onPlayerKill(Enemy& e) {
    player.momentumKills++;                                        // Arrow: MOMENTUM
    int heal = 0;
    if (selectedShip == SHIP_SERAPH) heal += max(1, player.maxHp / 100);   // Seraph: GRACE
    heal += player.maxHp * player.lifesteal / 100;                 // LIFESTEAL power-up
    if (heal > 0 && player.alive) player.hp = min(player.maxHp, player.hp + heal);

    if (selectedShip == SHIP_NOVA && chainDepth == 0 && !e.isBoss) {    // Nova: STATIC shock
        chainDepth = 1;
        for (EnemyNode* n = enemies; n != NULL; n = n->next) {
            Enemy& o = n->data;
            if (o.dead || &o == &e || distance(o.x, o.y, e.x, e.y) > 90) continue;
            addParticle(P_SPARK, (o.x + e.x) / 2, (o.y + e.y) / 2, 0, 0, 0.2f, 4, skinColor());
            spawnSparks(o.x, o.y, 4, 200, WHITE);
            damageEnemy(o, (int)(player.damage * 1.5f));
        }
        chainDepth = 0;
    }
}

// =============================================================
//  SKILL  (Q / left button)
// =============================================================
// meteors or spears that fall from the top of the screen
void skyStrike(int count, float damageMul, float radius) {
    for (int i = 0; i < count; i++) {
        float x = fieldW * (i + 0.5f) / count + randFloat(-12, 12);
        shoot(x, -30 - i * 55 - randFloat(0, 40), PI / 2, 1150, (int)(player.damage * damageMul * player.skillPower), 99, radius, false, B_STRIKE);
    }
}

void pulseAll(float power) {                                   // shockwave from your ship
    pulseRadius = 0;
    clearEnemyBullets();
    for (EnemyNode* n = enemies; n != NULL; n = n->next)
        if (n->data.y > -20) damageEnemy(n->data, (int)(power * player.skillPower * hpScale() * (n->data.isBoss ? 0.35f : 1)));
}

void useSkillNow() {
    if (state != ST_PLAYING || !player.alive || player.skillTimer > 0) return;
    player.skillTimer = player.skillCooldown;
    const char* c = skinColor();
    int lvl = ships[selectedShip].level[TR_SKILL];
    int s = selectedShip;

    if (s == SHIP_ARROW) {                                     // STARFALL STRIKE
        skyStrike(8, 3.5f, 14);
    } else if (s == SHIP_SWIFT) {                              // PHANTOM DASH
        float dir = steeringInput();
        if (fabsf(dir) < 0.1f) dir = (player.x < fieldW / 2) ? 1 : -1;
        dashFromX = player.x;
        player.x = clampf(player.x + (dir > 0 ? 1 : -1) * fieldW * 0.42f, player.radius + 6, fieldW - player.radius - 6);
        dashTimer = 0.4f;
        player.dodgeTimer = 1.2f + 0.05f * lvl;
        for (int i = 0; i < 18; i++) {
            float x = dashFromX + (player.x - dashFromX) * i / 17.0f;
            shoot(x, player.y - 20, -PI / 2 + randFloat(-0.12f, 0.12f), 1050, (int)(player.damage * 2.2f * player.skillPower), 0, 3, false, B_NORMAL);
        }
    } else if (s == SHIP_NOVA) {                               // STASIS PULSE
        pulseAll(45);
        slowTimer = 3.0f + 0.1f * lvl;
        slowAmount = 0.25f;
    } else if (s == SHIP_AEGIS) {                              // MIRROR DOME
        player.shieldTimer = 3.5f + 0.2f * lvl;
    } else if (s == SHIP_LANCE) {                              // HYPER BEAM
        player.beamTimer = 3.0f + 0.1f * lvl;
    } else if (s == SHIP_SERAPH) {                             // JUDGEMENT
        clearEnemyBullets();
        skyStrike(16, 2.5f, 10);
    } else if (s == SHIP_HIVE) {                               // SWARM
        for (int i = 0; i < 10; i++) addMinion(M_NEEDLE, i, -PI / 2 + (i - 4.5f) * 0.3f, 6);
    } else {                                                   // TIME STOP
        clearEnemyBullets();
        slowTimer = 3.0f + 0.1f * lvl;
        slowAmount = 0;
    }
    addParticle(P_RING, player.x, player.y, 0, 0, 0.5f, 30, c);
    spawnSparks(player.x, player.y, 24, 380, c);
    flashTimer = 0.1f;
    shake(6, 0.2f);
    sound(5);
    buzz(25);
}

// =============================================================
//  BURST  (E / right button)
// =============================================================
void useBurstNow() {
    if (state != ST_PLAYING || !player.alive || player.burstCharge < 100) return;
    player.burstCharge = 0;
    player.burstTimer = 8;
    int s = selectedShip;
    if (s == SHIP_ARROW) {                                     // WINGMEN
        for (int i = 0; i < 2; i++) addMinion(M_WINGMAN, i, 0, 9);
    } else if (s == SHIP_SWIFT) {                              // RAZOR RING
        for (int i = 0; i < 6; i++) addMinion(M_BLADE, i, i * PI / 3, 7.5f);
    } else if (s == SHIP_NOVA) {                               // BLACK HOLE
        holeX = player.x;
        holeY = player.y - screenH * 0.4f;
        holeTimer = 5;
    } else if (s == SHIP_AEGIS) {                              // BULWARK WALL
        wallTimer = 7;
    } else if (s == SHIP_LANCE) {                              // EXECUTE: bolts for the toughest enemies
        for (int k = 0; k < 6; k++) {
            Enemy* best = NULL;
            for (EnemyNode* n = enemies; n != NULL; n = n->next)
                if (!n->data.dead && n->data.y > 0 && n->data.flash < 0.5f && (!best || n->data.hp > best->hp)) best = &n->data;
            if (!best) break;
            best->flash = 0.6f;                                // marked (so the next bolt picks another)
            addParticle(P_RING, best->x, best->y, 0, 0, 0.6f, best->radius + 10, WHITE);
            shoot(player.x, player.y - 30, atan2f(best->y - player.y, best->x - player.x), 1100,
                  (int)(player.damage * 14 * burstPower() * hitBonus(*best)), 0, 6, false, B_HOMING);
        }
        player.burstTimer = 1;
    } else if (s == SHIP_SERAPH) {                             // ASCENSION
        player.ascendTimer = 5;
    } else if (s == SHIP_HIVE) {                               // MOTHERSHIP
        Minion* m = addMinion(M_CARRIER, 0, -PI / 2, 9);
        if (m) { m->x = player.x; m->y = player.y; }
    } else {                                                   // DARK SUN
        Minion* m = addMinion(M_DARKSUN, 0, 0, 7);
        if (m) { m->x = player.x; m->y = screenH * 0.22f; }
    }
    clearEnemyBullets();
    addParticle(P_RING, player.x, player.y, 0, 0, 0.6f, 40, skinColor());
    flashTimer = 0.18f;
    shake(10, 0.35f);
    sound(6);
    buzz(50);
}

// =============================================================
//  UPDATING THE BIG EFFECTS (every frame)
// =============================================================
float beamCarry = 0, holeCarry = 0, wallCarry = 0;

// how fast enemies move right now (Stasis Pulse, Time Stop, Eclipse passive)
float enemyTimeScale() {
    float k = slowTimer > 0 ? slowAmount : 1;
    if (selectedShip == SHIP_ECLIPSE && player.hp < player.maxHp * 0.3f) k *= 0.7f;   // TIME SENSE
    return k;
}

void updateAbilities(float dt) {
    if (player.ascendTimer > 0) player.ascendTimer -= dt;
    if (slowTimer > 0) slowTimer -= dt;
    if (dashTimer > 0) dashTimer -= dt;

    // Aegis passive PLATING: a new shield charge every 12 s
    if (selectedShip == SHIP_AEGIS) {
        player.plateTimer -= dt;
        if (player.plateTimer <= 0) {
            player.plateTimer = 12;
            if (player.shields < 2) { player.shields++; addParticle(P_RING, player.x, player.y, 0, 0, 0.4f, 24, skinColor()); }
        }
    }

    // Lance HYPER BEAM
    if (player.beamTimer > 0) {
        player.beamTimer -= dt;
        beamCarry += 260 * player.skillPower * hpScale() * 0.6f * dt;
        int dmg = (int)beamCarry;
        beamCarry -= dmg;
        for (EnemyNode* n = enemies; n != NULL; n = n->next) {
            Enemy& e = n->data;
            if (fabsf(e.x - player.x) < e.radius + 26 && e.y < player.y && e.y > -20) {
                damageEnemy(e, (int)(dmg * hitBonus(e)));
                if (randFloat(0, 1) < 0.3f) spawnSparks(e.x, e.y + e.radius, 2, 260, skinColor());
            }
        }
        for (BulletNode* n = bullets; n != NULL; n = n->next)
            if (n->data.fromEnemy && fabsf(n->data.x - player.x) < 28 && n->data.y < player.y) n->data.dead = true;
    }

    // Nova BLACK HOLE: pulls enemies and bullets in, then explodes
    if (holeTimer > 0) {
        holeTimer -= dt;
        holeCarry += player.damage * 3 * burstPower() * dt;
        int tick = (int)holeCarry;
        holeCarry -= tick;
        for (EnemyNode* n = enemies; n != NULL; n = n->next) {
            Enemy& e = n->data;
            float d = distance(e.x, e.y, holeX, holeY);
            if (e.dead || d > 280) continue;
            if (!e.isBoss) {
                e.x += (holeX - e.x) / (d + 1) * 220 * dt;
                e.y += (holeY - e.y) / (d + 1) * 220 * dt;
            }
            if (d < 120) damageEnemy(e, tick);
        }
        for (BulletNode* n = bullets; n != NULL; n = n->next) {
            Bullet& b = n->data;
            if (!b.fromEnemy) continue;
            float d = distance(b.x, b.y, holeX, holeY);
            if (d < 30) b.dead = true;
            else if (d < 260) { b.vx += (holeX - b.x) / d * 900 * dt; b.vy += (holeY - b.y) / d * 900 * dt; }
        }
        float a = randFloat(0, 2 * PI), r = randFloat(60, 150);        // swirling dust
        addParticle(P_DOT, holeX + cosf(a) * r, holeY + sinf(a) * r, -sinf(a) * 200 - cosf(a) * 150, cosf(a) * 200 - sinf(a) * 150, 0.5f, 2, skinColor());
        if (holeTimer <= 0) {                                          // collapse!
            for (EnemyNode* n = enemies; n != NULL; n = n->next)
                if (distance(n->data.x, n->data.y, holeX, holeY) < 220)
                    damageEnemy(n->data, (int)(player.damage * 10 * burstPower() * (n->data.isBoss ? 0.5f : 1)));
            spawnExplosion(holeX, holeY, 90, skinColor());
            spawnExplosion(holeX, holeY, 50, WHITE);
            shake(14, 0.5f);
            sound(2);
        }
    }

    // Aegis BULWARK WALL: blocks bullets and burns enemies that touch it
    if (wallTimer > 0) {
        wallTimer -= dt;
        float wy = player.y - 130;
        wallCarry += player.damage * 8 * burstPower() * dt;
        int tick = (int)wallCarry;
        wallCarry -= tick;
        for (BulletNode* n = bullets; n != NULL; n = n->next)
            if (n->data.fromEnemy && fabsf(n->data.y - wy) < 14) {
                n->data.dead = true;
                spawnSparks(n->data.x, wy, 3, 140, skinColor());
            }
        for (EnemyNode* n = enemies; n != NULL; n = n->next)
            if (!n->data.dead && fabsf(n->data.y - wy) < n->data.radius + 10) {
                damageEnemy(n->data, tick);
                if (!n->data.isBoss && n->data.y > wy - 10) n->data.y = wy - n->data.radius - 10;   // it cannot pass
            }
    }
}

// =============================================================
//  DRAWING THE BIG EFFECTS
// =============================================================
void drawAbilityEffects() {
    string accent = accentColor();
    const char* c = accent.c_str();

    if (player.beamTimer > 0 && player.alive) {                        // Lance HYPER BEAM
        float wob = 1 + sinf(gameTime * 50) * 0.15f;
        float grow = fminf(1, (3.0f - player.beamTimer) * 4 + 0.2f);
        setBlend(1);
        setAlpha(0.35f);
        drawRect(player.x - 34 * wob * grow, 0, 68 * wob * grow, player.y - 26, c);
        setAlpha(0.7f);
        drawRect(player.x - 16 * wob * grow, 0, 32 * wob * grow, player.y - 26, c);
        setAlpha(1);
        drawRect(player.x - 5 * wob, 0, 10 * wob, player.y - 26, WHITE);
        drawSprite(S_GLOW, player.x, player.y - 26, 140, 140, 0, 1, c);
        setBlend(0);
    }
    if (pulseRadius >= 0) {                                            // shockwave
        setBlend(1);
        float a = fmaxf(0, 1 - pulseRadius / (screenH * 1.3f));
        drawSprite(S_RING, player.x, player.y, pulseRadius * 2, pulseRadius * 2, 0, a, c);
        drawSprite(S_RING, player.x, player.y, pulseRadius * 1.6f, pulseRadius * 1.6f, 0, a * 0.6f, WHITE);
        setBlend(0);
    }
    if (holeTimer > 0) {                                               // Nova BLACK HOLE
        float grow = fminf(1, (5 - holeTimer) * 3);
        setBlend(1);
        drawSprite(S_GLOW, holeX, holeY, 300 * grow, 300 * grow, 0, 0.5f, c);
        for (int i = 0; i < 3; i++)
            drawSprite(S_RING, holeX, holeY, (90 + i * 40) * grow, (90 + i * 40) * grow * 0.9f, gameTime * (2 + i), 0.5f - i * 0.12f, c);
        setBlend(0);
        drawCircle(holeX, holeY, 34 * grow, "#000000");
        drawRing(holeX, holeY, 34 * grow, 2, WHITE);
    }
    if (wallTimer > 0) {                                               // Aegis BULWARK WALL
        float wy = player.y - 130, a = fminf(1, wallTimer * 2);
        setBlend(1);
        drawSprite(S_GLOW, fieldW / 2, wy, fieldW * 1.4f, 60, 0, 0.5f * a, c);
        setBlend(0);
        setAlpha(a);
        drawRect(0, wy - 2, fieldW, 4, WHITE);
        for (int i = 0; i < 12; i++) {                                 // hexagon-ish plates
            float x = (i + 0.5f) * fieldW / 12;
            drawRing(x, wy, 9 + sinf(gameTime * 6 + i) * 1.5f, 1.2f, c);
        }
        setAlpha(1);
    }
    if (dashTimer > 0) {                                               // Swift PHANTOM DASH afterimages
        for (int i = 0; i < 5; i++) {
            float k = i / 5.0f;
            drawShip(selectedShip, selectedSkin, dashFromX + (player.x - dashFromX) * k, player.y, 1, 0, false, dashTimer * 0.5f * (0.3f + k));
        }
        setBlend(1);
        setAlpha(dashTimer * 2);
        drawLine(dashFromX, player.y, player.x, player.y, 3, c);
        setAlpha(1);
        setBlend(0);
    }
    if (slowTimer > 0) {                                               // Stasis / Time Stop: a cold tint
        float a = fminf(1, slowTimer * 2) * (slowAmount == 0 ? 0.12f : 0.07f);
        setAlpha(a);
        drawRect(0, 0, fieldW, screenH, "#b9c8ff");
        setAlpha(1);
        if (slowAmount == 0) {                                         // Time Stop: a big clock ring
            setBlend(1);
            drawSprite(S_RING, fieldW / 2, screenH * 0.4f, fieldW * 0.9f, fieldW * 0.9f, 0, 0.25f, c);
            setBlend(0);
            float hand = -PI / 2 + slowTimer * 2;
            setAlpha(0.3f);
            drawLine(fieldW / 2, screenH * 0.4f, fieldW / 2 + cosf(hand) * fieldW * 0.4f, screenH * 0.4f + sinf(hand) * fieldW * 0.4f, 2, WHITE);
            setAlpha(1);
        }
    }
    if (player.ascendTimer > 0 && player.alive) {                     // Seraph ASCENSION: wings of light
        setBlend(1);
        float p = 1 + 0.08f * sinf(gameTime * 8);
        drawSprite(S_GLOW, player.x, player.y, 200 * p, 200 * p, 0, 0.5f, c);
        for (int s = -1; s <= 1; s += 2)
            for (int k = 0; k < 4; k++)
                drawSprite(S_SPARK, player.x + s * (30 + k * 12), player.y - 10 - k * 6, 6, 60 - k * 8, s * (1.1f + k * 0.18f), 0.8f, c);
        setBlend(0);
    }
}

#endif
