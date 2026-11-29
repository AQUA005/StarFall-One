/*
 * player.h  -  your ship: looks (ship + skin), movement, shooting,
 * Owner: Snigdha Chakma
 *              its Skill, and its Burst (which summons minions)
 *
 *   minions[]  -> fixed-size array of the drones summoned by Burst
 */
#ifndef PLAYER_H
#define PLAYER_H

#include "game_state.h"
#include "effects.h"
#include "ships.h"

// written in abilities.h (each ship's weapon, passive, Skill and Burst)
void fireWeapon();
void updateAbilities(float dt);
void addDrone();

const char* AURORA_HUES[6] = {"#7dffd9", "#7dc8ff", "#a68dff", "#ff8de0", "#ffd37d", "#9dff8d"};

// =============================================================
//  DRAWING THE SHIPS (game, menu showcase and hangar)
// =============================================================
void glowDot(float x, float y, float size, const char* color, float alpha) {
    setBlend(1);
    drawSprite(S_GLOW, x, y, size, size, 0, alpha, color);
    setBlend(0);
}

void drawPlayerShip(float x, float y, float s, float tilt, bool engines, float alpha = 1) {
    drawShip(selectedShip, selectedSkin, x, y, s, tilt, engines, alpha);
}

void drawPlayer() {
    if (!player.alive) return;
    if (player.hurtTimer > 0 && fmodf(gameTime, 0.14f) < 0.07f) return;
    string accent = accentColor();
    const char* c = accent.c_str();

    // rare skins always carry a soft aura
    if (skins[selectedSkin].rarity >= 4) glowDot(player.x, player.y, 90, c, 0.22f + 0.06f * sinf(gameTime * 3));

    // supercharged: after-images and a pulsing aura
    if (player.ascendTimer > 0 || player.dodgeTimer > 0) {
        for (int i = 3; i >= 1; i--)
            drawPlayerShip(player.x - player.vx * 0.025f * i, player.y + 10 * i, 1, player.tilt, false, 0.13f * (4 - i));
        setBlend(1);
        float pulse = 1 + 0.08f * sinf(gameTime * 20);
        drawSprite(S_GLOW, player.x, player.y, 120 * pulse, 120 * pulse, 0, 0.55f, c);
        drawSprite(S_RING, player.x, player.y, 74 * pulse, 74 * pulse, 0, 0.75f, c);
        setBlend(0);
    }
    drawPlayerShip(player.x, player.y, 1, player.tilt, true, player.dodgeTimer > 0 ? 0.55f : 1);

    if (player.muzzleFlash > 0) glowDot(player.x, player.y - 26, 36, c, player.muzzleFlash * 12);
    for (int i = 0; i < player.shields; i++) {
        setAlpha(0.6f);
        drawRing(player.x, player.y, 28 + i * 5, 1.2f, c);
        setAlpha(1);
    }
    if (player.shieldTimer > 0) {
        setBlend(1);
        drawSprite(S_GLOW, player.x, player.y, 110, 110, 0, 0.35f + 0.1f * sinf(gameTime * 12), c);
        drawSprite(S_RING, player.x, player.y, 86, 86, 0, 0.9f, c);
        setBlend(0);
    }
}

// =============================================================
//  MOVEMENT, SHOOTING, ENGINE TRAIL
// =============================================================
// keyboard: -1 = left, 0 = still, +1 = right
float steeringInput() {
    return (keyRight ? 1.0f : 0.0f) - (keyLeft ? 1.0f : 0.0f);
}

void engineTrail() {
    const Skin& k = skins[selectedSkin];
    float ex = player.x + randFloat(-5, 5), ey = player.y + 24;
    float vy = randFloat(160, 260) * (0.6f + starBoost * 0.4f);
    const char* col = (selectedSkin == SKIN_AURORA) ? AURORA_HUES[((int)(gameTime * 8)) % 6] : k.accent;
    if (k.trail == TRAIL_FLAME) {
        addParticle(P_FIRE, ex, ey, randFloat(-15, 15), vy, 0.22f, randFloat(3, 5), col);
    } else if (k.trail == TRAIL_SPARKLE) {
        addParticle(P_DOT, ex, ey, randFloat(-20, 20), vy, 0.3f, 2, col);
        if (rand() % 3 == 0) addParticle(P_STAR, ex, ey, randFloat(-40, 40), vy * 0.7f, 0.5f, randFloat(6, 9), col);
    } else if (k.trail == TRAIL_SMOKE) {
        addParticle(P_SMOKE, ex, ey, randFloat(-10, 10), vy * 0.6f, 0.5f, 16, GREY);
        addParticle(P_DOT, ex, ey, 0, vy, 0.2f, 2, col);
    } else if (k.trail == TRAIL_RIBBON) {
        addParticle(P_DOT, player.x - 6, ey, -10, vy, 0.45f, 3, col);
        addParticle(P_DOT, player.x + 6, ey, 10, vy, 0.45f, 3, AURORA_HUES[((int)(gameTime * 8) + 3) % 6]);
    } else {
        addParticle(P_DOT, ex, ey, randFloat(-20, 20), vy, randFloat(0.15f, 0.3f), randFloat(1.5f, 2.5f), col);
    }
}

void updatePlayer(float dt) {
    player.y = screenH - safeBottom - 175;
    if (!player.alive) return;

    bool oc = player.ascendTimer > 0 || player.dodgeTimer > 0;
    float speed = player.speed * (player.dodgeTimer > 0 ? 1.5f : 1.0f);
    if (stickActive) {
        // touch: the ship slides to the finger's x position and follows it exactly
        float targetX = stickX - fieldX;                       // screen x -> play-area x
        float newX = player.x + (targetX - player.x) * fminf(1, dt * 22);
        player.vx = (newX - player.x) / fmaxf(dt, 0.0001f);    // for the tilt
        player.x = newX;
    } else {
        // keyboard: speed up / slow down smoothly
        float target = steeringInput() * speed;
        player.vx += (target - player.vx) * fminf(1, dt * 14);
        player.x += player.vx * dt;
    }
    if (player.x < player.radius + 6) { player.x = player.radius + 6; player.vx = 0; }
    if (player.x > fieldW - player.radius - 6) { player.x = fieldW - player.radius - 6; player.vx = 0; }
    player.tilt = clampf(player.vx / player.speed, -1, 1);

    if (player.hurtTimer > 0) player.hurtTimer -= dt;
    if (player.skillTimer > 0) player.skillTimer = fmaxf(0, player.skillTimer - dt);
    if (player.overclockTimer > 0) player.overclockTimer -= dt;
    if (player.dodgeTimer > 0) player.dodgeTimer -= dt;
    if (player.shieldTimer > 0) player.shieldTimer -= dt;
    if (player.burstTimer > 0) player.burstTimer -= dt;
    if (player.muzzleFlash > 0) player.muzzleFlash -= dt;

    // automatic shooting: every ship has its own weapon (abilities.h)
    player.fireTimer -= dt;
    if (player.fireTimer <= 0) {
        player.fireTimer = player.fireDelay;
        fireWeapon();
        player.muzzleFlash = 0.05f;
        sound(0);
    }

    player.trailTimer -= dt;
    if (player.trailTimer <= 0) {
        player.trailTimer = oc ? 0.015f : 0.035f;
        engineTrail();
    }

    updateAbilities(dt);

}

// =============================================================
//  BUFFS
// =============================================================
void applyBuff(int b) {
    buffLevel[b]++;
    if (b == BUFF_TWIN)   player.bulletCount++;
    if (b == BUFF_RAPID)  player.fireDelay *= 0.85f;
    if (b == BUFF_POWER)  player.damage *= 1.2f;
    if (b == BUFF_SHIELD) player.shields++;
    if (b == BUFF_REPAIR) player.hp = min(player.maxHp, player.hp + player.maxHp * 35 / 100);
    if (b == BUFF_CRIT)   player.critChance += 15;
    if (b == BUFF_CHARGE) { player.burstRate *= 1.25f; player.burstCharge = fminf(100, player.burstCharge + 25); }
    if (b == BUFF_FOCUS)  { player.skillCooldown *= 0.85f; player.skillTimer *= 0.5f; }
    if (b == BUFF_HOMING) player.homingChance += 25;
    if (b == BUFF_DRONE)  addDrone();
    if (b == BUFF_SIDE)   player.sideGuns++;
    if (b == BUFF_FROST)  player.frost += 0.15f;
    if (b == BUFF_LIFESTEAL) player.lifesteal += 2;
    if (b == BUFF_OVERDRIVE) { player.speed *= 1.15f; player.fireDelay *= 0.87f; }
}

// =============================================================
//  GETTING HIT
// =============================================================
void playerDies() {
    player.alive = false;
    player.hp = 0;
    deathTimer = 1.8f;
    hitStop = 0.4f;
    spawnExplosion(player.x, player.y, 80, skinColor());
    spawnExplosion(player.x, player.y, 40, WHITE);
    shake(16, 0.7f);
    sound(2);
    buzz(240);
    setMusic(0);
}

void damagePlayer(int amount) {
    if (!player.alive || player.hurtTimer > 0 || player.shieldTimer > 0 || player.dodgeTimer > 0 || player.ascendTimer > 0) return;
    if (selectedShip == SHIP_SWIFT && rand() % 100 < 25) {            // Swift passive SLIP: the hit misses
        player.hurtTimer = 0.4f;
        addParticle(P_STAR, player.x, player.y - 20, 0, -60, 0.5f, 18, WHITE);
        return;
    }
    if (devGodMode) { player.hurtTimer = 0.3f; spawnSparks(player.x, player.y, 6, 160, WHITE); return; }
    if (player.shields > 0) {
        player.shields--;
        player.hurtTimer = 0.7f;
        addParticle(P_RING, player.x, player.y, 0, 0, 0.4f, 20, skinColor());
        sound(3);
        buzz(25);
        return;
    }
    player.hp -= amount;
    player.hurtTimer = 1.0f;
    tookDamageThisSector = true;
    combo = 0;
    spawnSparks(player.x, player.y, 14, 260, DANGER);
    shake(9, 0.28f);
    flashTimer = 0.08f;
    sound(3);
    buzz(60);
    if (player.hp <= 0) playerDies();
}

#endif
