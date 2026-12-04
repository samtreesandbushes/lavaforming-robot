/*
  Lavaforming robot: BotBoarduino -> SSC-32U motion playlist (4 servos)
  Channels:
    0 = femur 1
    1 = tibia 1
    4 = femur 2
    5 = tibia 2

  Runs an automatic playlist of moods, on a loop:
    wake up
    jittery vibes
    sleep with twitch
    sleep
    slow motion
    sleep with twitch
    waving both tibia
    slow motion
    dancing
    sleep

  Notes:
  - Talks to the SSC-32U over hardware Serial at 115200.
  - Uses grouped moves with Txxxx.
  - Keeps pulses clamped for safety.
*/

#include <Arduino.h>
#include <math.h>

// -------------------- Channel map --------------------
const uint8_t FEMUR_1 = 0;
const uint8_t TIBIA_1 = 1;
const uint8_t FEMUR_2 = 4;
const uint8_t TIBIA_2 = 5;

// -------------------- Safety & timing --------------------
const int SERVO_MIN_US = 900;
const int SERVO_MAX_US = 2100;

const uint16_t UPDATE_MS = 40;    // ~25 Hz
const uint16_t MOVE_T_MS = 140;   // smoothing between updates

const float PI_F = 3.14159265f;

// -------------------- Neutral centers (tune per joint) --------------------
int c_femur1 = 1500, c_tibia1 = 1500;
int c_femur2 = 1500, c_tibia2 = 1500;

// -------------------- Direction flips (set -1 if a joint is reversed) -----
int dir_femur1 = +1, dir_tibia1 = +1;
int dir_femur2 = +1, dir_tibia2 = +1;

// -------------------- Helper funcs --------------------
static inline int clampPulse(int p) {
  if (p < SERVO_MIN_US) return SERVO_MIN_US;
  if (p > SERVO_MAX_US) return SERVO_MAX_US;
  return p;
}

static inline void sendChan(uint8_t ch, int pulse) {
  Serial.print("#"); Serial.print(ch);
  Serial.print(" P"); Serial.print(pulse);
  Serial.print(" ");
}

// deterministic "noise" 0..1 from time (no RNG state)
static inline float frac(float x) { return x - floorf(x); }
static inline float noise01(float t) {
  float n = sinf(t * 12.9898f) * 43758.5453f;
  return frac(fabsf(n));
}

// smooth-ish wave with a tiny harmonic
static inline float softWave(float p) {
  return 0.85f * sinf(p) + 0.15f * sinf(2.0f * p + 0.6f);
}

// "tibia bends more on lift"
static inline float tibiaBend(float p) {
  float s = sinf(p);
  float lift = (s > 0.0f) ? s : 0.0f;
  return 0.6f * sinf(p) + 0.4f * lift;
}

// -------------------- Scene system --------------------
enum Scene {
  SC_WAKE_UP,
  SC_JITTERY,
  SC_SLEEP_TWITCH,
  SC_SLEEP,
  SC_SLOW,
  SC_SLEEP_TWITCH2,
  SC_TIBIA_WAVE,
  SC_SLOW2,
  SC_DANCE,
  SC_SLEEP2,
  SC_COUNT
};

struct SceneDef {
  Scene scene;
  uint32_t durMs;
};

SceneDef playlist[] = {
  { SC_WAKE_UP,      12000 },  // wake up
  { SC_JITTERY,      25000 },  // jittery vibes
  { SC_SLEEP_TWITCH, 20000 },  // sleep with twitch
  { SC_SLEEP,        20000 },  // sleep
  { SC_SLOW,         35000 },  // slow motion
  { SC_SLEEP_TWITCH2,20000 },  // sleep with twitch
  { SC_TIBIA_WAVE,   25000 },  // waving both tibia
  { SC_SLOW2,        30000 },  // slow motion
  { SC_DANCE,        25000 },  // dancing
  { SC_SLEEP2,       25000 }   // sleep
};

uint8_t sceneIndex = 0;
uint32_t sceneStartMs = 0;

// -------------------- Scene implementations --------------------
void poseNeutral(uint16_t Tms) {
  sendChan(FEMUR_1, c_femur1);
  sendChan(TIBIA_1, c_tibia1);
  sendChan(FEMUR_2, c_femur2);
  sendChan(TIBIA_2, c_tibia2);
  Serial.print("T"); Serial.print(Tms); Serial.print("\r");
}

void sceneWakeUp(uint32_t now) {
  // a slow "stretch": tibias curl, femurs open, then settle
  float t = (now - sceneStartMs) / 1000.0f;
  float p = 2.0f * PI_F * (t / 10.0f);

  float stretch = sinf(p) * 0.7f;              // -0.7..+0.7
  float curl    = tibiaBend(p + 0.7f) * 0.8f;  // 0..~0.8

  int f1 = clampPulse(c_femur1 + dir_femur1 * (int)(160 * stretch));
  int f2 = clampPulse(c_femur2 + dir_femur2 * (int)(160 * -stretch));
  int t1 = clampPulse(c_tibia1 + dir_tibia1 * (int)(180 * curl));
  int t2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(180 * curl));

  sendChan(FEMUR_1, f1);
  sendChan(TIBIA_1, t1);
  sendChan(FEMUR_2, f2);
  sendChan(TIBIA_2, t2);
  Serial.print("T"); Serial.print(MOVE_T_MS); Serial.print("\r");
}

void sceneJittery(uint32_t now) {
  // irregular bursts + asymmetry, but still clamped and not too violent
  float tsec = now / 1000.0f;
  float p1 = 2.0f * PI_F * (tsec / 4.5f);
  float p2 = p1 + PI_F + 0.35f;

  float gate = noise01(tsec * 0.35f);
  float burst = (gate > 0.80f) ? 1.0f : 0.0f;

  float fem1 = 0.55f * sinf(p1) + 0.25f * sinf(7.0f * p1 + 1.2f) + burst * ((sinf(p1) > 0.6f) ? 0.9f : 0.0f);
  float fem2 = 0.55f * sinf(p2) + 0.25f * sinf(7.0f * p2 + 2.1f) + burst * ((sinf(p2) > 0.6f) ? 0.7f : 0.0f);

  float tib1 = tibiaBend(p1 + 0.8f) + 0.18f * sinf(9.0f * p1);
  float tib2 = tibiaBend(p2 + 0.8f) + 0.18f * sinf(9.0f * p2 + 1.7f);

  int f1 = clampPulse(c_femur1 + dir_femur1 * (int)(260 * fem1));
  int f2 = clampPulse(c_femur2 + dir_femur2 * (int)(260 * fem2));
  int t1 = clampPulse(c_tibia1 + dir_tibia1 * (int)(220 * tib1));
  int t2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(220 * tib2));

  sendChan(FEMUR_1, f1);
  sendChan(TIBIA_1, t1);
  sendChan(FEMUR_2, f2);
  sendChan(TIBIA_2, t2);
  Serial.print("T"); Serial.print(110); Serial.print("\r");
}

void sceneSleepTwitch(uint32_t now, bool bothTibia) {
  // mostly neutral, with a slow tiny twitch (one tibia or both)
  float t = (now - sceneStartMs) / 1000.0f;
  float phase = 2.0f * PI_F * (t / 18.0f);

  int tib1 = c_tibia1;
  int tib2 = c_tibia2;

  int twitch = (int)(60 * sinf(phase)); // small +/- 60us
  tib1 = clampPulse(c_tibia1 + dir_tibia1 * twitch);

  if (bothTibia) {
    tib2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(55 * sinf(phase + 0.9f)));
  }

  sendChan(FEMUR_1, c_femur1);
  sendChan(FEMUR_2, c_femur2);
  sendChan(TIBIA_1, tib1);
  sendChan(TIBIA_2, tib2);

  Serial.print("T"); Serial.print(MOVE_T_MS); Serial.print("\r");
}

void sceneSleepHold(uint32_t now) {
  // true sleep: hold neutral, but don't spam serial
  static uint32_t lastHold = 0;
  if (now - lastHold > 2000) {
    poseNeutral(1200);
    lastHold = now;
  }
}

void sceneSlow(uint32_t now, float periodSec, int aFemur, int aTibia, float leg2Extra) {
  float tsec = now / 1000.0f;
  float phase = 2.0f * PI_F * (tsec / periodSec);

  float p1 = phase;
  float p2 = phase + PI_F + leg2Extra;

  float fem1 = softWave(p1);
  float fem2 = softWave(p2);

  float tib1 = tibiaBend(p1 + 0.9f);
  float tib2 = tibiaBend(p2 + 0.9f);

  int f1 = clampPulse(c_femur1 + dir_femur1 * (int)(aFemur * fem1));
  int f2 = clampPulse(c_femur2 + dir_femur2 * (int)(aFemur * fem2));
  int t1 = clampPulse(c_tibia1 + dir_tibia1 * (int)(aTibia * tib1));
  int t2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(aTibia * tib2));

  sendChan(FEMUR_1, f1);
  sendChan(TIBIA_1, t1);
  sendChan(FEMUR_2, f2);
  sendChan(TIBIA_2, t2);
  Serial.print("T"); Serial.print(MOVE_T_MS); Serial.print("\r");
}

void sceneTibiaWave(uint32_t now) {
  // hold femurs steady, wave both tibias like a slow seaweed gesture
  float t = (now - sceneStartMs) / 1000.0f;
  float phase = 2.0f * PI_F * (t / 7.5f);

  int t1 = clampPulse(c_tibia1 + dir_tibia1 * (int)(220 * softWave(phase)));
  int t2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(220 * softWave(phase + 1.1f)));

  sendChan(FEMUR_1, c_femur1);
  sendChan(FEMUR_2, c_femur2);
  sendChan(TIBIA_1, t1);
  sendChan(TIBIA_2, t2);
  Serial.print("T"); Serial.print(MOVE_T_MS); Serial.print("\r");
}

void sceneDance(uint32_t now) {
  // more animated: alternating femurs + tibias with different frequencies
  float tsec = (now - sceneStartMs) / 1000.0f;

  float pA = 2.0f * PI_F * (tsec / 3.2f);
  float pB = 2.0f * PI_F * (tsec / 2.1f);

  float fem1 = 0.65f * sinf(pA) + 0.25f * sinf(2.0f * pA + 0.7f);
  float fem2 = 0.65f * sinf(pA + PI_F) + 0.25f * sinf(2.0f * (pA + PI_F) + 0.7f);

  float tib1 = 0.70f * tibiaBend(pB + 0.5f) + 0.20f * sinf(4.0f * pB);
  float tib2 = 0.70f * tibiaBend(pB + PI_F + 0.5f) + 0.20f * sinf(4.0f * (pB + PI_F));

  int f1 = clampPulse(c_femur1 + dir_femur1 * (int)(260 * fem1));
  int f2 = clampPulse(c_femur2 + dir_femur2 * (int)(260 * fem2));
  int t1 = clampPulse(c_tibia1 + dir_tibia1 * (int)(260 * tib1));
  int t2 = clampPulse(c_tibia2 + dir_tibia2 * (int)(260 * tib2));

  sendChan(FEMUR_1, f1);
  sendChan(TIBIA_1, t1);
  sendChan(FEMUR_2, f2);
  sendChan(TIBIA_2, t2);
  Serial.print("T"); Serial.print(110); Serial.print("\r");
}

// -------------------- Setup & loop --------------------
void setup() {
  Serial.begin(115200);
  delay(800);

  sceneIndex = 0;
  sceneStartMs = millis();

  // Start gentle
  poseNeutral(1200);
}

void loop() {
  static uint32_t last = 0;
  uint32_t now = millis();
  if (now - last < UPDATE_MS) return;
  last = now;

  // advance playlist
  SceneDef cur = playlist[sceneIndex];
  if (now - sceneStartMs >= cur.durMs) {
    sceneIndex = (sceneIndex + 1) % (sizeof(playlist) / sizeof(playlist[0]));
    sceneStartMs = now;

    // ease to neutral on transitions (keeps it readable and reduces spikes)
    poseNeutral(800);
    return;
  }

  // play current scene
  switch (cur.scene) {
    case SC_WAKE_UP:
      sceneWakeUp(now);
      break;

    case SC_JITTERY:
      sceneJittery(now);
      break;

    case SC_SLEEP_TWITCH:
      sceneSleepTwitch(now, false);
      break;

    case SC_SLEEP:
      sceneSleepHold(now);
      break;

    case SC_SLOW:
      sceneSlow(now, 12.0f, 220, 260, 0.00f);
      break;

    case SC_SLEEP_TWITCH2:
      sceneSleepTwitch(now, false);
      break;

    case SC_TIBIA_WAVE:
      sceneTibiaWave(now);
      break;

    case SC_SLOW2:
      sceneSlow(now, 9.0f, 200, 230, 0.15f);
      break;

    case SC_DANCE:
      sceneDance(now);
      break;

    case SC_SLEEP2:
      sceneSleepHold(now);
      break;

    default:
      sceneSleepHold(now);
      break;
  }
}
