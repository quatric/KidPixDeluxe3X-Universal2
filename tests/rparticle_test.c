#include <math.h>
#include <stdio.h>
#include "../src/Engine/RParticleSystem.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static double half(void)
{
    return 0.5;
} // r = 0 in every random term
static int deposits, lastX, lastY;
static float lastR, lastG, lastB;
static void deposit(void *c, int x, int y, float r, float g, float b)
{
    (void)c;
    deposits++;
    lastX = x;
    lastY = y;
    lastR = r;
    lastG = g;
    lastB = b;
}

int main(void)
{
    float d[3];
    RParticleDirection(0, 0, d); // straight along +y
    CHECK(fabsf(d[0]) < 1e-6 && fabsf(d[1] - 1) < 1e-6 && fabsf(d[2]) < 1e-6);
    RParticleDirection((float)M_PI / 2, 0, d); // straight up +z
    CHECK(fabsf(d[2] - 1) < 1e-6 && fabsf(d[1]) < 1e-5);
    RParticleDirection(0, (float)M_PI / 2, d); // azimuth 90 degrees: -x
    CHECK(fabsf(d[0] + 1) < 1e-6);

    REmitter e = {.origin = {10, 20, 5},
                  .speedBase = 2,
                  .maxParticles = 2,
                  .perFrameBase = 0,
                  .lifeBase = 3,
                  .startColor = {1, 0, 0},
                  .endColor = {0, 0, 1},
                  .gravity = {0, 0, -1}};
    RParticleSystem s;
    RParticleSystem_Init(&s, &e, half, deposit, 0);
    CHECK(RParticleSystem_Spawn(&s) && s.count == 1);
    RParticle *p = &s.particles[0];
    CHECK(p->life == 3 && p->vel[1] == 2 && p->vel[0] == 0 && p->color[0] == 1 &&
          fabsf(p->colorStep[2] - 1.0f / 3) < 1e-6);
    CHECK(RParticleSystem_Spawn(&s) && RParticleSystem_Spawn(&s) == 0 && s.count == 2); // pool of 2
    // step: position += velocity, velocity += gravity, colour += step, life--
    RParticleSystem_Step(&s);
    CHECK(p->pos[1] == 22 && p->pos[2] == 5 && p->vel[2] == -1 && p->life == 2 && p->prev[1] == 20);
    RParticleSystem_Step(&s);
    CHECK(p->pos[2] == 4 && p->pos[1] == 24);
    // after the life is used up (z still above 0) the particle is deposited with its clamped colour
    RParticleSystem_Step(&s);
    CHECK(deposits == 0 && p->life == 0);
    RParticleSystem_Step(&s);
    CHECK(deposits == 2 && s.count == 0 && lastX == 10 && lastY == 26 && lastR < 0.01f && lastB > 0.99f);
    // a particle that reaches the ground (z <= 0) dies early
    e.gravity[2] = -4;
    e.lifeBase = 50;
    RParticleSystem t;
    RParticleSystem_Init(&t, &e, half, deposit, 0);
    deposits = 0;
    RParticleSystem_Spawn(&t);
    for (int i = 0; i < 4 && t.count; i++)
        RParticleSystem_Step(&t);
    CHECK(deposits == 1 && t.count == 0);
    // frames spawn the per-frame count: int(r * spread) + base = 1 here
    e.perFrameBase = 1;
    e.maxParticles = 10;
    e.lifeBase = 30;
    e.gravity[2] = 0;
    RParticleSystem u;
    RParticleSystem_Init(&u, &e, half, deposit, 0);
    for (int i = 0; i < 5; i++)
        RParticleSystem_Frame(&u);
    CHECK(u.count == 5);
    RParticleSystem_Free(&s);
    RParticleSystem_Free(&t);
    RParticleSystem_Free(&u);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
