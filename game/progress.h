/*
 * progress.h  -  everything you KEEP between runs
 * Owner: Md Asif
 *
 *   ore        -> glowing ore: buys ship upgrades (bosses drop it)
 *   wishStars  -> Stars: the rare currency for wishes (only some bosses drop one)
 *   ships[]    -> 6 ships, each with its own stats, rarity and upgrade levels
 *   skins[]    -> 9 skins that change how your ship looks AND fights
 *   banner     -> the wish system: 3-star / 4-star / 5-star rewards
 *   settings[], leaderboard[], developer mode
 */
#ifndef PROGRESS_H
#define PROGRESS_H

#include <string>
#include <cstdlib>
#include "screen.h"
#include "data_structures.h"
using namespace std;

// =============================================================
//  SHIPS  (array of structs). Rarity: 3, 4 or 5 stars
// =============================================================
const int SHIP_ARROW  = 0;
const int SHIP_SWIFT  = 1;
const int SHIP_NOVA   = 2;
const int SHIP_AEGIS  = 3;
const int SHIP_LANCE  = 4;
const int SHIP_SERAPH = 5;
const int SHIP_HIVE    = 6;
const int SHIP_ECLIPSE = 7;
const int SHIP_COUNT  = 8;

// every ship has 4 upgrade tracks; each level adds a percentage on top of the ship's own stats.
// There is NO maximum level (the game is endless), but every level costs more ore.
const int TR_HULL = 0, TR_WEAPON = 1, TR_SKILL = 2, TR_BURST = 3;
const int TRACK_COUNT = 4;
const char* TRACK_NAMES[TRACK_COUNT] = {"Hull", "Weapons", "Skill", "Burst"};
const char* TRACK_INFO[TRACK_COUNT] = {
    "+8% max HP",
    "+8% damage, +4% fire rate",
    "+10% power, 5% shorter cooldown",
    "+10% power, +8% faster charge" };      // what ONE level adds

struct Ship {
    const char* name;
    const char* tagline;     // its role
    int rarity;              // 3, 4 or 5 stars
    const char* weaponName;  // how it shoots
    const char* weaponDesc;
    const char* passiveName; // a bonus that is always on
    const char* passiveDesc;
    const char* skillName;
    const char* skillDesc;
    const char* burstName;
    const char* burstDesc;
    int hp;
    float speed;
    float damageMul;
    float fireDelay;
    float skillCooldown;
    float skillPower;        // the ship's own multipliers
    float burstPower;
    int bullets;             // bullets per shot
    bool owned;
    int level[TRACK_COUNT];  // its upgrade levels
};

Ship ships[SHIP_COUNT];

void initShips() {
    //               name       role            rarity  weapon                     passive
    ships[SHIP_ARROW]  = {"Arrow", "All-rounder", 3,
        "Twin Blasters", "Straight, steady shots",
        "Momentum", "+5% damage for every 10 kills (up to +50%)",
        "Starfall Strike", "Eight meteors crash down on the enemies",
        "Wingmen", "Two escort ships fly beside you and shoot",
        110, 440, 1.00f, 0.19f, 11, 1.0f, 1.0f, 1, true, {0, 0, 0, 0}};
    ships[SHIP_SWIFT]  = {"Swift", "Speed", 3,
        "Rapid Needles", "Very fast, light shots",
        "Slip", "25% of hits miss you",
        "Phantom Dash", "Dash sideways, untouchable, firing a fan of needles",
        "Razor Ring", "Spinning blades circle you, cutting enemies and bullets",
        105, 560, 0.62f, 0.09f, 8, 1.0f, 1.0f, 1, false, {0, 0, 0, 0}};
    ships[SHIP_NOVA]   = {"Nova", "Crowd control", 4,
        "Wave Orbs", "Three orbs that spread out",
        "Static", "Enemies you destroy shock the enemies next to them",
        "Stasis Pulse", "A shockwave that erases bullets and slows every enemy",
        "Black Hole", "Pulls enemies and bullets in, then explodes",
        100, 460, 0.62f, 0.2f, 12, 1.2f, 1.2f, 1, false, {0, 0, 0, 0}};
    ships[SHIP_AEGIS]  = {"Aegis", "Tank", 4,
        "Heavy Shells", "Slow shells that explode on impact",
        "Plating", "Builds a shield charge every 12 s (up to 2)",
        "Mirror Dome", "A dome that sends enemy bullets back at them",
        "Bulwark Wall", "An energy wall that blocks bullets and burns enemies",
        135, 410, 1.6f, 0.42f, 13, 1.2f, 1.3f, 1, false, {0, 0, 0, 0}};
    ships[SHIP_LANCE]  = {"Lance", "Boss killer", 4,
        "Railgun", "Slow, powerful shots that go through everything",
        "Weak Point", "+50% damage to bosses and big enemies",
        "Hyper Beam", "A giant beam that melts everything above you",
        "Execute", "Homing bolts strike the toughest enemies",
        110, 450, 3.4f, 0.45f, 12, 1.25f, 1.2f, 1, false, {0, 0, 0, 0}};
    ships[SHIP_SERAPH] = {"Seraph", "Holy guardian", 5,
        "Light Lances", "Three lances, plus homing feathers",
        "Grace", "Every kill heals you a little",
        "Judgement", "Spears of light rain on the whole screen",
        "Ascension", "Untouchable for 5 s, firing a wide fan of light",
        130, 480, 1.0f, 0.2f, 12, 1.3f, 1.3f, 3, false, {0, 0, 0, 0}};
    ships[SHIP_HIVE]   = {"Hive", "Summoner", 4,
        "Seeker Missiles", "Missiles that chase enemies",
        "Hive Drone", "A drone always flies with you and shoots",
        "Swarm", "Ten drones hunt enemies and explode",
        "Mothership", "A carrier flies above you, firing missiles",
        115, 450, 1.25f, 0.3f, 11, 1.2f, 1.25f, 2, false, {0, 0, 0, 0}};
    ships[SHIP_ECLIPSE] = {"Eclipse", "Time bender", 5,
        "Spiral Shots", "Twin shots that twist around each other",
        "Time Sense", "Below 30% HP, enemies move slower",
        "Time Stop", "Erases enemy bullets and freezes every enemy for 3 s",
        "Dark Sun", "A dark sun fires lasers at enemies",
        135, 490, 1.35f, 0.12f, 13, 1.35f, 1.35f, 2, false, {0, 0, 0, 0}};
}

int trackCost(int ship, int track) {
    float rarityMul = ships[ship].rarity == 5 ? 2.0f : (ships[ship].rarity == 4 ? 1.5f : 1.0f);
    int L = ships[ship].level[track];
    return (int)((6 + L * 5 + L * L / 2) * rarityMul);
}

int shipLevels(int ship) {
    int total = 0;
    for (int t = 0; t < TRACK_COUNT; t++) total += ships[ship].level[t];
    return total;
}

// =============================================================
//  SKINS  (they add parts to your ship and change its glow, trail, bullets and explosions)
// =============================================================
const int TRAIL_DOTS = 0, TRAIL_FLAME = 1, TRAIL_SPARKLE = 2, TRAIL_SMOKE = 3, TRAIL_RIBBON = 4;
const int SHOT_CAPSULE = 0, SHOT_DIAMOND = 1, SHOT_NEEDLE = 2, SHOT_ORB = 3;
// extra parts a skin bolts onto the ship
const int STYLE_NONE = 0, STYLE_FINS = 1, STYLE_CRYSTAL = 2, STYLE_PRONGS = 3, STYLE_THORNS = 4;
const int STYLE_ARMOR = 5, STYLE_ORBS = 6, STYLE_BLADES = 7, STYLE_CROWN = 8;

struct Skin {
    const char* name;
    int rarity;
    const char* accent;      // glow color
    const char* hull;        // main body color
    const char* wing;        // wing color
    int trail;
    int shot;
    int style;               // which extra parts it adds (fins, crystals, blades ...)
    bool owned;
};

const int SKIN_COUNT = 9;
const int SKIN_CLASSIC = 0;
const int SKIN_AURORA = 7;
Skin skins[SKIN_COUNT];

void initSkins() {
    //            name        rarity glow       hull       wing       trail          shot          parts
    skins[0] = {"Classic",  3, "#e8f0ff", "#eef1f6", "#b9bfca", TRAIL_DOTS,    SHOT_CAPSULE, STYLE_NONE,    true};
    skins[1] = {"Ember",    3, "#ff7a2e", "#f4ede8", "#bfb2a8", TRAIL_FLAME,   SHOT_CAPSULE, STYLE_FINS,    false};
    skins[2] = {"Glacier",  3, "#7cc8ff", "#eef6fb", "#aebfcc", TRAIL_SPARKLE, SHOT_DIAMOND, STYLE_CRYSTAL, false};
    skins[3] = {"Viper",    3, "#5dffa8", "#e9f0ec", "#7d8a83", TRAIL_DOTS,    SHOT_NEEDLE,  STYLE_PRONGS,  false};
    skins[4] = {"Thorn",    3, "#ff4d6d", "#f3eef0", "#9a8f93", TRAIL_SPARKLE, SHOT_DIAMOND, STYLE_THORNS,  false};
    skins[5] = {"Graphite", 3, "#d6dbe4", "#4a4e57", "#2c2f36", TRAIL_SMOKE,   SHOT_NEEDLE,  STYLE_ARMOR,   false};
    skins[6] = {"Nebula",   4, "#b47dff", "#f1edf8", "#8a80a0", TRAIL_SPARKLE, SHOT_ORB,     STYLE_ORBS,    false};
    skins[7] = {"Aurora",   4, "#7dffd9", "#f4f7fa", "#a9b5c0", TRAIL_RIBBON,  SHOT_DIAMOND, STYLE_BLADES,  false};
    skins[8] = {"Solar",    5, "#ffc93d", "#fff1c9", "#d6a64a", TRAIL_FLAME,   SHOT_ORB,     STYLE_CROWN,   false};
}

// =============================================================
//  THE WISH BANNER
// =============================================================
const int REWARD_SHIP = 0, REWARD_SKIN = 1, REWARD_ORE = 2;
struct Reward {
    int type;        // ship, skin or ore
    int index;       // which ship / skin
    int amount;      // ore amount
    int rarity;      // 3, 4 or 5
    bool duplicate;  // already owned -> turned into ore (and stars for 5-star)
};

const int WISH_COST = 1;           // Stars per wish
const int CHANCE_5 = 2;            // percent
const int CHANCE_4 = 13;           // percent
const int PITY_5 = 60;             // a 5-star is guaranteed by the 60th wish
Reward wishResults[10];
int wishCount = 0;
int pity5 = 0;                     // wishes since the last 5-star

// =============================================================
//  CURRENCIES, SETTINGS, LEADERBOARD, DEVELOPER MODE
// =============================================================
int ore = 0;
int wishStars = 0;
int selectedShip = SHIP_ARROW;
int selectedSkin = SKIN_CLASSIC;

const int SET_MUSIC = 0, SET_SOUND = 1, SET_VIBRATE = 2, SET_SHAKE = 3;
const int SETTING_COUNT = 4;
bool settings[SETTING_COUNT];

bool devMode = false;
bool devGodMode = false;
int devStartSector = 1;

// Developer mode is LOCKED until the right password is typed.
// Only a hash of the password is stored, so reading the code doesn't reveal it.
const unsigned int DEV_PASSWORD_HASH = 0x8500bb28u;
bool devUnlocked = false;           // never saved: locked again every time the game loads
unsigned int devTyped = 5381;       // hash of what has been typed so far (djb2)

void devPassClear()      { devTyped = 5381; }
void devPassAdd(int c)   { devTyped = devTyped * 33 + (unsigned int)c; }
bool devPassCheck()      { devUnlocked = devTyped == DEV_PASSWORD_HASH; devPassClear(); return devUnlocked; }

const int TOP_SCORES = 5;
ScoreEntry leaderboard[TOP_SCORES + 1];
int scoreCount = 0;

// =============================================================
//  SAVE / LOAD
// =============================================================
void saveProgress() {
    saveValue("ore", ore);
    saveValue("stars", wishStars);
    saveValue("ship", selectedShip);
    saveValue("skin", selectedSkin);
    saveValue("pity", pity5);
    saveValue("dev", devMode ? 1 : 0);
    saveValue("devsector", devStartSector);
    for (int s = 0; s < SHIP_COUNT; s++) {
        saveValue("own" + to_string(s), ships[s].owned ? 1 : 0);
        for (int t = 0; t < TRACK_COUNT; t++) saveValue("lv" + to_string(s) + "_" + to_string(t), ships[s].level[t]);
    }
    for (int k = 0; k < SKIN_COUNT; k++) saveValue("skin" + to_string(k), skins[k].owned ? 1 : 0);
    for (int i = 0; i < SETTING_COUNT; i++) saveValue("set" + to_string(i), settings[i] ? 1 : 0);
    saveValue("scores", scoreCount);
    for (int i = 0; i < scoreCount; i++) {
        saveValue("score" + to_string(i), leaderboard[i].score);
        saveValue("sector" + to_string(i), leaderboard[i].sector);
    }
}

void loadProgress() {
    initShips();
    initSkins();
    ore = loadValue("ore", 0);
    wishStars = loadValue("stars", 3);              // 3 free stars to start
    selectedShip = loadValue("ship", SHIP_ARROW);
    selectedSkin = loadValue("skin", SKIN_CLASSIC);
    pity5 = loadValue("pity", 0);
    devMode = false;                                // locked: needs the password again
    devStartSector = loadValue("devsector", 1);
    for (int s = 0; s < SHIP_COUNT; s++) {
        ships[s].owned = ships[s].owned || loadValue("own" + to_string(s), 0) == 1;
        for (int t = 0; t < TRACK_COUNT; t++) ships[s].level[t] = loadValue("lv" + to_string(s) + "_" + to_string(t), 0);
    }
    for (int k = 0; k < SKIN_COUNT; k++) skins[k].owned = skins[k].owned || loadValue("skin" + to_string(k), 0) == 1;
    for (int i = 0; i < SETTING_COUNT; i++) settings[i] = loadValue("set" + to_string(i), 1) == 1;
    int saved = min(loadValue("scores", 0), TOP_SCORES);
    scoreCount = 0;
    for (int i = 0; i < saved; i++) {
        int sc = loadValue("score" + to_string(i), 0);
        if (sc <= 0) continue;                          // skip empty runs
        leaderboard[scoreCount].score = sc;
        leaderboard[scoreCount].sector = loadValue("sector" + to_string(i), 1);
        leaderboard[scoreCount].isNew = false;
        scoreCount++;
    }
    if (selectedShip < 0 || selectedShip >= SHIP_COUNT || !ships[selectedShip].owned) selectedShip = SHIP_ARROW;
    if (selectedSkin < 0 || selectedSkin >= SKIN_COUNT || !skins[selectedSkin].owned) selectedSkin = SKIN_CLASSIC;
}

void resetProgress() {
    initShips();
    initSkins();
    ore = 0;
    wishStars = 3;
    pity5 = 0;
    selectedShip = SHIP_ARROW;
    selectedSkin = SKIN_CLASSIC;
    scoreCount = 0;
    saveProgress();
}

int addScore(int score, int sector) {
    leaderboard[scoreCount].score = score;
    leaderboard[scoreCount].sector = sector;
    leaderboard[scoreCount].isNew = true;
    scoreCount++;
    insertionSort(leaderboard, scoreCount);
    if (scoreCount > TOP_SCORES) scoreCount = TOP_SCORES;
    int place = -1;
    for (int i = 0; i < scoreCount; i++) {
        if (leaderboard[i].isNew) place = i;
        leaderboard[i].isNew = false;
    }
    leaderboard[TOP_SCORES].isNew = false;
    saveProgress();
    return place;
}

// =============================================================
//  BUYING UPGRADES
// =============================================================
bool buyTrack(int ship, int track) {
    if (ship < 0 || ship >= SHIP_COUNT || track < 0 || track >= TRACK_COUNT) return false;
    if (!ships[ship].owned) return false;
    int cost = trackCost(ship, track);
    if (ore < cost) return false;
    ore -= cost;
    ships[ship].level[track]++;
    saveProgress();
    return true;
}

// =============================================================
//  WISHING  (array pool + shuffle)
// =============================================================
// build the list of possible rewards for one rarity, shuffle it, take the first
Reward rollReward(int rarity) {
    Reward pool[16];
    int n = 0;
    if (rarity == 3) {
        pool[n++] = {REWARD_SHIP, SHIP_SWIFT, 0, 3, false};
        for (int k = 1; k <= 5; k++) pool[n++] = {REWARD_SKIN, k, 0, 3, false};
        for (int k = 0; k < 4; k++) pool[n++] = {REWARD_ORE, 0, 25 + rand() % 36, 3, false};
    } else if (rarity == 4) {
        pool[n++] = {REWARD_SHIP, SHIP_NOVA, 0, 4, false};
        pool[n++] = {REWARD_SHIP, SHIP_AEGIS, 0, 4, false};
        pool[n++] = {REWARD_SHIP, SHIP_LANCE, 0, 4, false};
        pool[n++] = {REWARD_SHIP, SHIP_HIVE, 0, 4, false};
        pool[n++] = {REWARD_SKIN, 6, 0, 4, false};
        pool[n++] = {REWARD_SKIN, 7, 0, 4, false};
    } else {
        pool[n++] = {REWARD_SHIP, SHIP_SERAPH, 0, 5, false};
        pool[n++] = {REWARD_SHIP, SHIP_ECLIPSE, 0, 5, false};
        pool[n++] = {REWARD_SKIN, 8, 0, 5, false};
    }
    int order[16];
    for (int i = 0; i < n; i++) order[i] = i;
    shuffle(order, n);
    return pool[order[0]];
}

void giveReward(Reward& r) {
    if (r.type == REWARD_ORE) { ore += r.amount; return; }
    bool owned = (r.type == REWARD_SHIP) ? ships[r.index].owned : skins[r.index].owned;
    if (owned) {                                              // duplicate -> ore (and stars back for 5-star)
        r.duplicate = true;
        r.amount = r.rarity == 5 ? 150 : (r.rarity == 4 ? 60 : 15);
        ore += r.amount;
        if (r.rarity == 5) wishStars += 2;
        return;
    }
    if (r.type == REWARD_SHIP) ships[r.index].owned = true;
    else skins[r.index].owned = true;
}

// returns how many rewards (0 = not enough Stars)
int makeWish(int times) {
    if (times != 1 && times != 10) return 0;
    if (wishStars < WISH_COST * times) return 0;
    wishStars -= WISH_COST * times;

    bool got4 = false;
    for (int i = 0; i < times; i++) {
        int roll = rand() % 100;
        int rarity = 3;
        if (roll < CHANCE_5 || pity5 >= PITY_5 - 1) rarity = 5;
        else if (roll < CHANCE_5 + CHANCE_4) rarity = 4;
        if (times == 10 && i == 9 && !got4 && rarity == 3) rarity = 4;   // every x10 has a 4-star or better
        if (rarity >= 4) got4 = true;
        pity5 = (rarity == 5) ? 0 : pity5 + 1;

        Reward r = rollReward(rarity);
        giveReward(r);
        wishResults[i] = r;
    }
    wishCount = times;
    saveProgress();
    return times;
}

// =============================================================
//  DEVELOPER MODE TOOLS
// =============================================================
// +10 levels on every track of every ship
void devMaxAllShips() {
    for (int s = 0; s < SHIP_COUNT; s++)
        for (int t = 0; t < TRACK_COUNT; t++) ships[s].level[t] += 10;
    saveProgress();
}

void devUnlockAll() {
    for (int s = 0; s < SHIP_COUNT; s++) ships[s].owned = true;
    for (int k = 0; k < SKIN_COUNT; k++) skins[k].owned = true;
    saveProgress();
}

#endif
