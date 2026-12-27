// Reconstruction of the engine's particle emitter (RParticle: FUN_0013583e spawns, FUN_00134ff4 steps,
// FUN_00134ef0 deposits a dead particle's colour on the picture, FUN_001356e2 turns two angles into a direction,
// FUN_00135bf2 spawns a random number per frame). Field names say what the original offsets (in the emitter
// at `this + ...`) hold. Random terms are r = rand / 2^31 - 0.5 (the engine's (rand - 0x3fffffff) * 9.313226e-10),
// supplied through a callback returning u in [0, 1).
#ifndef RPARTICLESYSTEM_H
#define RPARTICLESYSTEM_H
#include <stddef.h>

typedef struct {
    float pos[3], prev[3], vel[3], color[3], prevColor[3], colorStep[3];
    int life;
    int alive;
} RParticle;

typedef struct {
    float origin[3];                     // +0x60, +0x64, +0x68: where particles start
    float elevBase, elevSpread;          // +0x74, +0x78: first angle (a = base + r * spread)
    float azimBase, azimSpread;          // +0x6c, +0x70: second angle
    float speedBase, speedSpread;        // +0x7c, +0x80: speed multiplier
    int maxParticles;                    // +0x88
    int perFrameBase, perFrameSpread;    // +0x90, +0x94: particles spawned per frame: int(r * spread) + base
    int lifeBase, lifeSpread;            // +0x98, +0x9c: lifetime in steps
    float startColor[3], startSpread[3]; // +0xa0..: start colour = base + r * spread, per channel
    float endColor[3], endSpread[3];     // +0xb8..: end colour (reached when the life ends)
    float gravity[3];                    // +0xd0, +0xd4, +0xd8: added to the velocity every step
} REmitter;

typedef struct {
    REmitter emitter;
    RParticle *particles; // maxParticles slots
    int count;            // +0x8c: live particles
    double (*random01)(void);
    // called when a particle dies (life over or z <= 0) with its position and colour clamped to 0...1
    void (*deposit)(void *context, int x, int y, float r, float g, float b);
    void *context;
} RParticleSystem;

void RParticleSystem_Init(RParticleSystem *s, const REmitter *e, double (*random01)(void),
                          void (*deposit)(void *, int, int, float, float, float), void *context);
void RParticleSystem_Free(RParticleSystem *s);
void RParticleDirection(float elevation, float azimuth, float out[3]); // FUN_001356e2
int RParticleSystem_Spawn(RParticleSystem *s);                         // one particle; 0 when the pool is full
void RParticleSystem_Step(RParticleSystem *s);  // moves every live particle once, depositing the dead
void RParticleSystem_Frame(RParticleSystem *s); // a random number of spawns, then a step
#endif
