/*
 * game_state.h  -  constants, structs and global variables shared by
 * Owner: Md Asif
 *                  every part of the game (player, enemies, effects ...)
 */
#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "screen.h"
#include "data_structures.h"
#include "progress.h"
using namespace std;

const float PI = 3.14159265f;

// ---------------- game states / menu pages ----------------
const int ST_MENU    = 0;
const int ST_PLAYING = 1;
const int ST_PAUSED  = 2;
const int ST_RESULTS = 3;

// ---------------- enemy types ----------------
const int DRIFTER   = 0;    // falls and rams you
const int WEAVER    = 1;    // swings side to side, shoots sometimes
const int DIVER     = 2;    // drops in, then dives straight at you
const int GUNNER    = 3;    // parks and fires aimed shots
const int TANK      = 4;    // slow, heavy, fires spreads
const int LASER     = 5;    // parks, shows a warning line, fires a laser beam
const int BOMBER    = 6;    // drops bombs that burst into bullets
const int SPLITTER  = 7;    // splits into two minis when destroyed
const int SNIPER    = 8;    // aims a red line at you, then a very fast shot
const int MINELAYER = 9;    // crosses the screen leaving mines
const int SPINNER   = 10;   // spins and sprays bullets in 4 directions
const int WASP      = 11;   // tiny, fast, comes in swarms
const int MINI      = 12;   // the pieces of a splitter
const int MINE      = 13;   // left by mine layers, explodes near you
const int BOSS      = 14;
const int HUNTER    = 15;   // STAYS: strafes after you and fires bursts
const int ORBITER   = 16;   // STAYS: circles a point and fires rings
const int STALKER   = 17;   // STAYS: shadows you and lunges down
const int ENEMY_KINDS = 15; // real enemy types (not counting mini / mine / boss)

const int BOSS_KINDS = 5;
const char* BOSS_NAMES[BOSS_KINDS] = {"MONOLITH", "HALO", "HYDRA", "PRISM", "CARRIER"};

// ---------------- bullet kinds ----------------
const int B_NORMAL = 0;
const int B_BOMB   = 1;
const int B_MINION = 2;
const int B_SNIPE  = 3;
const int B_SHELL  = 4;     // Aegis: explodes and hurts enemies around it
const int B_RAIL   = 5;     // Lance: very fast, goes through everything
const int B_HOMING = 6;     // missiles and feathers that chase enemies
const int B_WAVE   = 7;     // Eclipse: twisting spiral shots
const int B_STRIKE = 8;     // meteors / light spears falling from the sky

// ---------------- pictures made by the page (screen.h drawSprite) ----------------
const int S_GLOW   = 0;     // soft round glow
const int S_BULLET = 1;     // glowing capsule bullet
const int S_ORB    = 2;     // enemy energy orb
const int S_SPARK  = 3;     // thin bright streak
const int S_CLOUD  = 4;     // nebula / smoke cloud
const int S_ORE    = 5;     // glowing ore crystal
const int S_FLAME  = 6;     // engine flame
const int S_RING   = 7;     // shockwave ring
const int S_STAR   = 8;     // 4-point sparkle

// ---------------- buffs (only for the current run) ----------------
const int BUFF_TWIN = 0, BUFF_RAPID = 1, BUFF_POWER = 2, BUFF_SHIELD = 3;
const int BUFF_REPAIR = 4, BUFF_CRIT = 5, BUFF_CHARGE = 6, BUFF_FOCUS = 7;
const int BUFF_HOMING = 8, BUFF_DRONE = 9, BUFF_SIDE = 10, BUFF_FROST = 11;
const int BUFF_LIFESTEAL = 12, BUFF_OVERDRIVE = 13;
const int BUFF_COUNT = 14;
const char* BUFF_NAMES[BUFF_COUNT] = {
    "TWIN SHOT", "RAPID FIRE", "POWER", "SHIELD", "REPAIR", "CRITICAL", "BURST CHARGE", "SKILL FOCUS",
    "HOMING", "DRONE", "SIDE GUNS", "FROST", "LIFESTEAL", "OVERDRIVE" };
const char* BUFF_INFO[BUFF_COUNT] = {           // short, so the player knows what they pick
    "+1 bullet per shot", "Shoot 15% faster", "+20% damage", "Blocks the next hit",
    "Heal 35% HP", "15% chance of x3 damage", "Burst charges faster", "Skill ready sooner",
    "Shots curve to enemies", "A drone joins you", "Two guns shoot sideways", "Enemy bullets 15% slower",
    "Kills heal 2% HP", "+15% speed and fire rate" };

// ---------------- minions (summoned by Burst) ----------------
const int M_NEEDLE = 3;     // Hive skill: a swarm drone that explodes
const int M_WINGMAN = 4;    // Arrow burst: escort ship beside you
const int M_BLADE = 5;      // Swift burst: spinning blade
const int M_DRONE = 6;      // Hive passive + DRONE power-up: stays the whole run
const int M_CARRIER = 7;    // Hive burst: mothership
const int M_DARKSUN = 8;    // Eclipse burst

// ---------------- colors ----------------
const char* WHITE  = "#ffffff";
const char* GREY   = "#8e8e93";
const char* DARK   = "#3a3a3c";
const char* DARKER = "#1c1c1e";
const char* BLACK  = "#000000";
const char* DANGER = "#ff4d5e";     // enemy fire
const char* WARN   = "#ff9a5c";     // warning lines
const char* ORE_COLOR = "#6ff7ff";  // glowing ore

// =============================================================
//  STRUCTS
// =============================================================
struct Player {
    float x, y, vx;
    float radius;
    float tilt;
    int hp, maxHp;
    float speed;
    float damage;
    float fireDelay, fireTimer;
    int bulletCount;
    int pierce;
    int critChance;     // % chance a shot does triple damage (CRITICAL power-up)
    int shields;
    float hurtTimer;
    float skillCooldown, skillTimer, skillPower;
    float burstCharge, burstRate;
    float overclockTimer;     // Arrow skill
    float shieldTimer;        // Aegis skill
    float beamTimer, beamCarry; // Lance skill
    float burstTimer;         // minions are out while > 0
    float dodgeTimer;         // Swift afterburner: untouchable
    float muzzleFlash;
    float trailTimer;
    float ascendTimer;        // Seraph burst: untouchable, fan of light
    float plateTimer;         // Aegis passive: time until the next shield
    int momentumKills;        // Arrow passive: kills this run
    int volley;               // counts shots (Seraph feathers every 4th volley)
    int homingChance;         // HOMING power-up (%)
    int sideGuns;             // SIDE GUNS power-up
    int lifesteal;            // LIFESTEAL power-up (% of max HP per kill)
    float frost;              // FROST power-up: enemy bullets move slower
    bool alive;
};

struct Minion {
    float x, y, vx, vy;
    float life;
    float shootTimer;
    float angle;
    int kind;
    int slot;
    bool active;
};

struct Gate {
    float x, y;
    int buff, group;
    float fade;
    bool active, taken, closing;
};

const int P_DOT = 0, P_SPARK = 1, P_RING = 2, P_ORE = 3, P_SMOKE = 4, P_FIRE = 5, P_DEBRIS = 6, P_STAR = 7;
struct Particle {
    float x, y, vx, vy;
    float life, maxLife;
    float size;
    float rot, spin;         // debris pieces tumble
    int kind;
    const char* color;
    bool active;
};

struct Star { float x, y, speed, size; };
struct Cloud { float x, y, size, speed, alpha; int tint; };
struct Rock { float x, y, size, speed, angle, spin; int shape; };

// =============================================================
//  GLOBAL VARIABLES
// =============================================================
int state = ST_MENU;
ScreenStack screens;                 // DS: stack (menu navigation)
EnemyNode*  enemies = NULL;          // DS: linked list
BulletNode* bullets = NULL;          // DS: linked list
EventQueue  levelPlan;               // DS: queue
Player player;

const int MAX_MINIONS = 24;
Minion minions[MAX_MINIONS];
const int MAX_GATES = 4;
Gate gates[MAX_GATES];
const int MAX_PARTICLES = 900;
Particle particles[MAX_PARTICLES];
const int STAR_COUNT = 140;
Star stars[STAR_COUNT];
const int CLOUD_COUNT = 6;
Cloud clouds[CLOUD_COUNT];
const int ROCK_COUNT = 14;
Rock rocks[ROCK_COUNT];
int buffLevel[BUFF_COUNT];

int sector = 1;
int score = 0;
int kills = 0;
int runOre = 0;
int runRank = -1;
bool bossActive = false;
bool tookDamageThisSector = false;
float eventTimer = 0;
float deathTimer = 0;
int nextEnemyId = 1;
int nextGateGroup = 1;
int currentMenuScene = 0;

float gameTime = 0;
int combo = 0;                       // kills in a row (quickly)
float comboTimer = 0;
float comboPop = 0;
float hitStop = 0;                   // tiny slow-motion on big kills
float warpTimer = 0;                 // hyperspace jump between sectors
float starBoost = 1;                 // how fast the stars fly right now (smooth)
int starsEarned = 0;                 // Stars (wish currency) earned this run
float shakeTime = 0, shakeAmount = 0;
float flashTimer = 0;
float pulseRadius = -1;
// big ability effects (see abilities.h)
float slowTimer = 0, slowAmount = 1;     // Stasis Pulse / Time Stop: enemies move at slowAmount speed
float holeX = 0, holeY = 0, holeTimer = 0; // Nova's black hole
float wallTimer = 0;                     // Aegis's bulwark wall
float dashX = 0, dashFromX = 0, dashTimer = 0;  // Swift's phantom dash (for the drawing)
string bannerText = "", bannerSub = "";
float bannerTimer = 0;
string floatText = "";
float floatX = 0, floatY = 0, floatTimer = 0;
float meteorX = -500, meteorY = 0, meteorTimer = 2;

// screen (sent by the browser)
float screenW = 400, screenH = 800;
float fieldX = 0, fieldW = 400;
float safeTop = 0, safeBottom = 0;
float showcaseX = 200, showcaseY = 300, showcaseSize = 1;            // where the ship is drawn now
float showcaseTX = 200, showcaseTY = 300, showcaseTSize = 1;         // where it is gliding to

// input (sent by the browser)
bool keyLeft = false, keyRight = false;
bool stickActive = false;
float stickBaseX = 0, stickBaseY = 0, stickX = 0;   // touch: where the finger is (screen pixels)

// =============================================================
//  FUNCTIONS USED BEFORE THEY ARE WRITTEN (prototypes)
// =============================================================
void damagePlayer(int amount);
void damageEnemy(Enemy& e, int amount);
void killEnemy(Enemy& e);
Enemy* spawnEnemyAt(int type, float x, float y);
void spawnExplosion(float x, float y, float size, const char* color);
void spawnSparks(float x, float y, int count, float speed, const char* color);
void spawnOreParticles(float x, float y, int count);
void shoot(float x, float y, float angle, float speed, int damage, int pierce, float radius, bool fromEnemy, int kind);
void clearEnemyBullets();
void onPlayerKill(Enemy& e);

// =============================================================
//  SMALL HELPERS
// =============================================================
float randFloat(float low, float high) {
    return low + (high - low) * (rand() / (float)RAND_MAX);
}

float distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1, dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

float clampf(float v, float low, float high) {
    if (v < low) return low;
    if (v > high) return high;
    return v;
}

void sound(int id) { if (settings[SET_SOUND]) playSound(id); }
void buzz(int ms)  { if (settings[SET_VIBRATE]) vibrate(ms); }

void shake(float amount, float time) {
    if (!settings[SET_SHAKE]) return;
    if (amount > shakeAmount || shakeTime <= 0) shakeAmount = amount;
    shakeTime = time;
}

void showBanner(string text, string sub) {
    bannerText = text;
    bannerSub = sub;
    bannerTimer = 2.4f;
}

// a power-up icon that pops up and floats away when you take a gate
int floatIcon = -1;
float floatIconX = 0, floatIconY = 0, floatIconTimer = 0;
void showFloatIcon(int buff, float x, float y) {
    floatIcon = buff;
    floatIconX = x;
    floatIconY = y;
    floatIconTimer = 1.0f;
}

void showFloatText(string text, float x, float y) {
    floatText = text;
    floatX = x;
    floatY = y;
    floatTimer = 1.2f;
}

// the glow color of a skin (Aurora slowly changes color)
string accentFor(int skin) {
    if (skin == SKIN_AURORA) {
        char buf[40];
        snprintf(buf, sizeof(buf), "hsl(%d,100%%,70%%)", ((int)(gameTime * 6) * 10) % 360);
        return string(buf);
    }
    return string(skins[skin].accent);
}
string accentColor() { return accentFor(selectedSkin); }
const char* skinColor() { return skins[selectedSkin].accent; }

// how strong enemies are: grows every sector AND with your upgrades,
// so upgraded players still meet enemies that fight back
float playerPower() { return 1.0f + 0.02f * shipLevels(selectedShip) + 0.1f * (ships[selectedShip].rarity - 3); }
float hpScale()     { int w = sector - 1; return (1.0f + 0.4f * w + 0.06f * w * w) * playerPower(); }
float speedScale()  { return fminf(2.2f, 1.0f + 0.06f * (sector - 1) + 0.008f * shipLevels(selectedShip)); }
// enemy bullets hit harder every sector, and much harder deep in the run (endless = it must get hard)
float damageScale() { int w = sector - 1; return 1.0f + 0.13f * w + 0.012f * w * w; }

#endif
