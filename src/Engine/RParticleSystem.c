#include "RParticleSystem.h"
#include <math.h>
#include <stdlib.h>

static float rnd(RParticleSystem *s)
{
    return (float)s->random01() - 0.5f;
}

static float clamp01(float v)
{
    return v > 1.0f ? 1.0f : v < 0.0f ? 0.0f : v;
}

void RParticleSystem_Init(RParticleSystem *s, const REmitter *e, double (*random01)(void),
                          void (*deposit)(void *, int, int, float, float, float), void *context)
{
    s->emitter = *e;
    s->particles = calloc((size_t)(e->maxParticles > 0 ? e->maxParticles : 1), sizeof(RParticle));
    s->count = 0;
    s->random01 = random01;
    s->deposit = deposit;
    s->context = context;
}

void RParticleSystem_Free(RParticleSystem *s)
{
    free(s->particles);
    s->particles = NULL;
}

void RParticleDirection(float a, float b, float out[3])
{
    out[0] = (float)(-sin((double)b) * cos((double)a));
    out[2] = sinf(a);
    out[1] = (float)(cos((double)a) * cos((double)b));
}

int RParticleSystem_Spawn(RParticleSystem *s)
{
    const REmitter *e = &s->emitter;
    if (s->count >= e->maxParticles) return 0;
    RParticle *p = NULL;
    for (int i = 0; i < e->maxParticles; i++)
        if (!s->particles[i].alive) {
            p = &s->particles[i];
            break;
        }
    if (!p) return 0;
    for (int k = 0; k < 3; k++) {
        p->pos[k] = e->origin[k];
        p->prev[k] = e->origin[k];
    }
    // The engine reads the azimuth term first, then the elevation term, then the speed.
    float azim = e->azimBase + rnd(s) * e->azimSpread;
    float elev = e->elevBase + rnd(s) * e->elevSpread;
    RParticleDirection(elev, azim, p->vel);
    float speed = e->speedBase + rnd(s) * e->speedSpread;
    for (int k = 0; k < 3; k++)
        p->vel[k] *= speed;
    float start[3];
    for (int k = 0; k < 3; k++)
        start[k] = e->startColor[k] + rnd(s) * e->startSpread[k];
    float end[3];
    for (int k = 0; k < 3; k++)
        end[k] = e->endColor[k] + rnd(s) * e->endSpread[k];
    p->life = (int)(rnd(s) * (float)e->lifeSpread) + e->lifeBase;
    for (int k = 0; k < 3; k++) {
        p->color[k] = start[k];
        p->prevColor[k] = start[k];
        p->colorStep[k] = (end[k] - start[k]) / (float)p->life;
    }
    p->alive = 1;
    s->count++;
    return 1;
}

void RParticleSystem_Step(RParticleSystem *s)
{
    const REmitter *e = &s->emitter;
    for (int i = 0; i < e->maxParticles; i++) {
        RParticle *p = &s->particles[i];
        if (!p->alive) continue;
        if (p->life < 1 || p->pos[2] <= 0.0f) {
            if (s->deposit)
                s->deposit(s->context, (short)(int)p->pos[0], (short)(int)p->pos[1], clamp01(p->color[0]),
                           clamp01(p->color[1]), clamp01(p->color[2]));
            p->alive = 0;
            s->count--;
            continue;
        }
        for (int k = 0; k < 3; k++) {
            p->prev[k] = p->pos[k];
            p->pos[k] += p->vel[k];
            p->vel[k] += e->gravity[k];
            p->prevColor[k] = p->color[k];
            p->color[k] += p->colorStep[k];
        }
        p->life--;
    }
}

void RParticleSystem_Frame(RParticleSystem *s)
{
    const REmitter *e = &s->emitter;
    int n = (int)(rnd(s) * (float)e->perFrameSpread) + e->perFrameBase;
    for (int i = 0; i < n; i++)
        RParticleSystem_Spawn(s);
    RParticleSystem_Step(s);
}
