#pragma once

#include <Arduino.h>

enum ServoName : uint8_t {
  R1 = 0, 
  R2 = 1,
  L1 = 2,
  L2 = 3,
  R4 = 4,
  R3 = 5,
  L3 = 6,
  L4 = 7
};

const String ServoNames[]={"R1","R2","L1","L2","R4","R3","L3","L4"};

inline int servoNameToIndex(const String& servo) {
  if (servo == "L1") return L1;
  if (servo == "L2") return L2;
  if (servo == "L3") return L3;
  if (servo == "L4") return L4;
  if (servo == "R1") return R1;
  if (servo == "R2") return R2;
  if (servo == "R3") return R3;
  if (servo == "R4") return R4;
  return -1;
}

enum FaceAnimMode : uint8_t {
  FACE_ANIM_LOOP = 0,
  FACE_ANIM_ONCE = 1,
  FACE_ANIM_BOOMERANG = 2
};

// External globals and helpers used by movement/pose sequences
extern int frameDelay;
extern int walkCycles;
extern String currentCommand;

extern void setServoAngle(uint8_t channel, int angle);
extern void setFace(const String& faceName);
extern void setFaceMode(FaceAnimMode mode);
extern void setFaceWithMode(const String& faceName, FaceAnimMode mode);
extern void delayWithFace(unsigned long ms);
extern void enterIdle();
extern bool pressingCheck(String cmd, int ms);

// Pose/animation prototypes
void runRestPose();
void runStandPose(int face = 1);
void runWalkPose();
void runWalkBackward();
void runTurnLeft();
void runTurnRight();

// ====== POSES ======
inline void runRestPose() { 
  Serial.println(F("REST")); 
  setFaceWithMode("rest", FACE_ANIM_BOOMERANG); 
  setServoAngle(R1, 72);
  setServoAngle(R2, 83);
  setServoAngle(L1, 94);
  setServoAngle(L2, 0);
  setServoAngle(R4, 71);
  setServoAngle(R3, 16);
  setServoAngle(L3, 78);
  setServoAngle(L4, 72);
}

inline void runStandPose(int face) { 
  Serial.println(F("STAND")); 
  if (face == 1) setFaceWithMode("stand", FACE_ANIM_ONCE); 
  setServoAngle(R1, 93);
  setServoAngle(R2, 70);
  setServoAngle(L1, 76);
  setServoAngle(L2, 20);
  setServoAngle(R4, 2);
  setServoAngle(R3, 93);
  setServoAngle(L3, 19);
  setServoAngle(L4, 135);
  if (face == 1) enterIdle();
}

// --- MOVEMENT ANIMATIONS (RESCUE CRAWL & TROT TURNS) ---
inline void runWalkPose() {
  Serial.println(F("CRAWL FWD"));
  setFaceWithMode("walk", FACE_ANIM_ONCE);
  for (int i = 0; i < walkCycles; i++) {
    // PHASE 1: Lift FL 
    setServoAngle(L2, 0); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(L1, 90);  setServoAngle(R3, 60); 
    setServoAngle(R1, 105); setServoAngle(L3, 20); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(L2, 20); 
    if (!pressingCheck("forward", frameDelay)) return;

    // PHASE 2: Lift BR 
    setServoAngle(R4, 65); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(R3, 105); setServoAngle(R1, 120); 
    setServoAngle(L3, 35);  setServoAngle(L1, 75); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(R4, 2); 
    if (!pressingCheck("forward", frameDelay)) return;

    // PHASE 3: Lift FR 
    setServoAngle(R2, 110); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(R1, 75);  setServoAngle(L3, 50); 
    setServoAngle(L1, 60);  setServoAngle(R3, 90); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(R2, 70); 
    if (!pressingCheck("forward", frameDelay)) return;

    // PHASE 4: Lift BL 
    setServoAngle(L4, 80); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(L3, 5);   setServoAngle(L1, 45); 
    setServoAngle(R3, 75);  setServoAngle(R1, 90); 
    if (!pressingCheck("forward", frameDelay)) return;
    setServoAngle(L4, 135); 
    if (!pressingCheck("forward", frameDelay)) return;
  }
  runStandPose(1);
}

inline void runWalkBackward() {
  Serial.println(F("CRAWL BACK"));
  setFaceWithMode("walk", FACE_ANIM_ONCE);
  for (int i = 0; i < walkCycles; i++) {
    // PHASE 1: Lift FL
    setServoAngle(L2, 0); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(L1, 45);  setServoAngle(R3, 105); 
    setServoAngle(R1, 90);  setServoAngle(L3, 35); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(L2, 20); 
    if (!pressingCheck("backward", frameDelay)) return;

    // PHASE 2: Lift BR
    setServoAngle(R4, 65); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(R3, 60);  setServoAngle(R1, 105); 
    setServoAngle(L3, 20);  setServoAngle(L1, 60); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(R4, 2); 
    if (!pressingCheck("backward", frameDelay)) return;

    // PHASE 3: Lift FR
    setServoAngle(R2, 110); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(R1, 120); setServoAngle(L3, 5);  
    setServoAngle(L1, 75);  setServoAngle(R3, 90); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(R2, 70); 
    if (!pressingCheck("backward", frameDelay)) return;

    // PHASE 4: Lift BL
    setServoAngle(L4, 80); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(L3, 50);  setServoAngle(L1, 90);  
    setServoAngle(R3, 75);  setServoAngle(R1, 75); 
    if (!pressingCheck("backward", frameDelay)) return;
    setServoAngle(L4, 135); 
    if (!pressingCheck("backward", frameDelay)) return;
  }
  runStandPose(1);
}

inline void runTurnLeft() {
  Serial.println(F("TURN LEFT (WIDE TROT)"));
  setFaceWithMode("walk", FACE_ANIM_ONCE);
  
  // Initial Stagger: Lift Pair 2
  setServoAngle(R2, 110); setServoAngle(L4, 80); // Lift Pair 2
  if (!pressingCheck("left", frameDelay)) return;
  setServoAngle(R1, 65); setServoAngle(L3, 55); // Pair 2 swing to start (Wider stride)
  setServoAngle(L1, 100); setServoAngle(R3, 50); // Pair 1 pushed (Wider stride)
  if (!pressingCheck("left", frameDelay)) return;
  setServoAngle(R2, 70); setServoAngle(L4, 135); // Plant Pair 2
  if (!pressingCheck("left", frameDelay)) return;

  for (int i = 0; i < walkCycles; i++) {
    // PHASE 1: Lift Pair 1 (FL, BR)
    setServoAngle(L2, 0); setServoAngle(R4, 65);
    if (!pressingCheck("left", frameDelay)) return;
    
    // Pair 1 Swings (FL back, BR fwd), Pair 2 Pushes (FR push back, BL push fwd)
    setServoAngle(L1, 35);  setServoAngle(R3, 115); // Pair 1 swing (Wider stride)
    setServoAngle(R1, 130); setServoAngle(L3, 0);  // Pair 2 push (Wider stride)
    if (!pressingCheck("left", frameDelay)) return;
    
    // Plant Pair 1
    setServoAngle(L2, 20); setServoAngle(R4, 2);
    if (!pressingCheck("left", frameDelay)) return;

    // PHASE 2: Lift Pair 2 (FR, BL)
    setServoAngle(R2, 110); setServoAngle(L4, 80);
    if (!pressingCheck("left", frameDelay)) return;
    
    // Pair 2 Swings (FR fwd, BL back), Pair 1 Pushes (FL push fwd, BR push back)
    setServoAngle(R1, 65);  setServoAngle(L3, 55); // Pair 2 swing (Wider stride)
    setServoAngle(L1, 100);  setServoAngle(R3, 50); // Pair 1 push (Wider stride)
    if (!pressingCheck("left", frameDelay)) return;
    
    // Plant Pair 2
    setServoAngle(R2, 70); setServoAngle(L4, 135);
    if (!pressingCheck("left", frameDelay)) return;
  }
  runStandPose(1);
}

inline void runTurnRight() {
  Serial.println(F("TURN RIGHT (TROT)"));
  setFaceWithMode("walk", FACE_ANIM_ONCE);
  
  // Initial Stagger: Lift Pair 1, set to starting positions
  setServoAngle(L2, 0); setServoAngle(R4, 65); // Lift Pair 1 (FL, BR)
  if (!pressingCheck("right", frameDelay)) return;
  setServoAngle(L1, 90); setServoAngle(R3, 60);  // Pair 1 swing
  setServoAngle(R1, 75); setServoAngle(L3, 50);  // Pair 2 push
  if (!pressingCheck("right", frameDelay)) return;
  setServoAngle(L2, 20); setServoAngle(R4, 2);   // Plant Pair 1
  if (!pressingCheck("right", frameDelay)) return;

  for (int i = 0; i < walkCycles; i++) {
    // PHASE 1: Lift Pair 2 (FR, BL)
    setServoAngle(R2, 110); setServoAngle(L4, 80);
    if (!pressingCheck("right", frameDelay)) return;
    
    // Pair 2 Swings (FR back, BL fwd), Pair 1 Pushes (FL push back, BR push fwd)
    setServoAngle(R1, 120); setServoAngle(L3, 5); // Pair 2 swing
    setServoAngle(L1, 45);  setServoAngle(R3, 105); // Pair 1 push
    if (!pressingCheck("right", frameDelay)) return;
    
    // Plant Pair 2
    setServoAngle(R2, 70); setServoAngle(L4, 135);
    if (!pressingCheck("right", frameDelay)) return;
    
    // PHASE 2: Lift Pair 1 (FL, BR)
    setServoAngle(L2, 0); setServoAngle(R4, 65);
    if (!pressingCheck("right", frameDelay)) return;
    
    // Pair 1 Swings (FL fwd, BR back), Pair 2 Pushes (FR push fwd, BL push back)
    setServoAngle(L1, 90); setServoAngle(R3, 60); // Pair 1 swing
    setServoAngle(R1, 75); setServoAngle(L3, 50); // Pair 2 push
    if (!pressingCheck("right", frameDelay)) return;
    
    // Plant Pair 1
    setServoAngle(L2, 20); setServoAngle(R4, 2);
    if (!pressingCheck("right", frameDelay)) return;
  }
  runStandPose(1);
}
