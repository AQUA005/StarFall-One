/*
 * data_structures.h  -  ALL the data structures of StarFall, written by hand
 * Owner: Md Asif
 *
 *   1. LINKED LIST (insert at end)    -> enemies alive on screen (12 types + 5 bosses)
 *   2. LINKED LIST (insert at front)  -> bullets flying on screen
 *   3. QUEUE                          -> the level plan (enemy waves, gates, boss)
 *   4. STACK                          -> menu navigation (open page = push, Back = pop)
 *   5. ARRAY + FISHER-YATES SHUFFLE   -> pick 2 different random buffs for a gate
 *   6. ARRAY + INSERTION SORT         -> top 5 leaderboard
 *
 * Each structure lives in its own file under ds/:
 *   ds/linked_list.h   (1, 2)  Md Asif
 *   ds/queue.h         (3)     Md Asif
 *   ds/stack.h         (4)     Snigdha Chakma
 *   ds/sort_shuffle.h  (5, 6)  Sushanto
 */
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <cstdlib>

// =============================================================
//  THE ITEMS WE STORE
// =============================================================
struct Enemy {
    int id;            // unique number
    int type;          // DRIFTER, WEAVER, DIVER, GUNNER, TANK or BOSS
    float x, y;
    float vx, vy;      // speed (used by divers)
    float radius;
    int hp, maxHp;
    float speed;
    int damage;        // damage when it crashes into you
    float age;         // seconds since it appeared
    float shootTimer;
    float baseX;       // starting x (weavers swing around it)
    float targetY;     // gunners stop here
    float angle;       // boss spiral angle
    int phase;         // what the enemy is doing right now
    int bossKind;      // which boss (0 .. 4)
    float timer2;      // extra timer (laser charge, bomb drop ...)
    float aimX, aimY;  // where a sniper / laser is aiming
    int laserState;    // 0 none, 1 charging (warning line), 2 firing
    int scoreValue;
    float flash;       // white flash when hit
    bool isBoss;
    bool dead;
};

struct Bullet {
    float x, y;
    float vx, vy;
    float radius;
    int damage;
    int pierce;        // how many enemies it can go through
    int lastHitId;     // so a piercing bullet hits each enemy once
    int kind;          // B_NORMAL, B_BOMB, B_MINION, B_SNIPE
    float timer;       // bombs explode when this runs out / age of the bullet
    float extra;       // spiral shots: which side (+1 / -1)
    bool fromEnemy;
    bool dead;
};

// one step of the level plan
const int EV_ENEMY = 0;    // spawn one enemy
const int EV_GATE  = 1;    // spawn a pair of buff gates
const int EV_BOSS  = 2;    // spawn the boss
const int EV_WAIT  = 3;    // just wait

struct Event {
    int kind;
    int enemyType;
    float x;           // 0.0 = left edge, 1.0 = right edge
    float delay;       // seconds to wait before the next event
};

struct ScoreEntry {
    int score;
    int sector;
    bool isNew;
};

#include "ds/linked_list.h"
#include "ds/queue.h"
#include "ds/stack.h"
#include "ds/sort_shuffle.h"

#endif
