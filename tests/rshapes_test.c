#include "../src/Engine/RShapes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int ld32x(const void *p)
{
    int v;
    memcpy(&v, p, 4);
    return v;
}
static int fails, ncalls, nfail, nrel, nvc;
static uint32_t lastTarget;
static size_t lastBytes;
static int lastOff;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static intptr_t hc(uint32_t t, const intptr_t *a, int n, void *c)
{
    (void)a;
    (void)n;
    (void)c;
    lastTarget = t;
    ncalls++;
    return 0;
}
static intptr_t hv(void *o, int off, void *c)
{
    (void)o;
    (void)c;
    lastOff = off;
    nvc++;
    return 0;
}
static void hr(void *p, void *c)
{
    (void)p;
    (void)c;
    nrel++;
}
static void *ha(size_t b, void *c)
{
    (void)c;
    lastBytes = b;
    return NULL;
}
static void hf(void *c)
{
    (void)c;
    nfail++;
}
int main(void)
{
    unsigned tot = 0;
    for (int f = 0; f < RS_COUNT; f++) {
        unsigned n;
        const RShapeMember *m = RShapeMembers(f, &n);
        tot += n;
        for (unsigned i = 1; i < n; i++)
            CHECK(m[i - 1].addr < m[i].addr);
    }
    CHECK(tot >= 240);
    RShapeHooks h = {hc, hv, hr, ha, hf, NULL};
    unsigned n;
    const RShapeMember *m = RShapeMembers(RS_ALLOC_MUL, &n);
    CHECK(n >= 60);
    intptr_t p[2] = {0, 3};
    RShapeRun(RS_ALLOC_MUL, &m[0], p, &h);
    CHECK(lastBytes == (size_t)3 * (size_t)m[0].k[1] && nfail == 0);
    p[1] = (intptr_t)(uint32_t)(m[0].k[0]) + 1;
    RShapeRun(RS_ALLOC_MUL, &m[0], p, &h);
    CHECK(nfail == 1);
    m = RShapeMembers(RS_ALLOC_SHIFT, &n);
    p[1] = 2;
    RShapeRun(RS_ALLOC_SHIFT, &m[0], p, &h);
    CHECK(lastBytes == (size_t)2 << m[0].k[1]);
    const RShapeMember *vm;
    int fam = RShapeFamilyOf(RShapeMembers(RS_VCALL, &n)[0].addr, &vm);
    CHECK(fam == RS_VCALL && vm->k[0] % 4 == 0);
    intptr_t obj[1] = {0};
    RShapeRun(RS_VCALL, vm, obj, &h);
    CHECK(nvc == 1 && lastOff == vm->k[0]);
    m = RShapeMembers(RS_VCALL_GUARDED, &n);
    RShapeRun(RS_VCALL_GUARDED, &m[0], obj, &h);
    CHECK(nvc == 1);
    obj[0] = 5;
    RShapeRun(RS_VCALL_GUARDED, &m[0], obj, &h);
    CHECK(nvc == 2);
    m = RShapeMembers(RS_FIELD_NE, &n);
    uint8_t buf[0x100];
    memset(buf, 0, sizeof buf);
    intptr_t bp[1] = {(intptr_t)buf};
    int32_t c = m[0].k[1];
    memcpy(buf + m[0].k[0], &c, 4);
    CHECK(RShapeRun(RS_FIELD_NE, &m[0], bp, &h) == 0);
    c++;
    memcpy(buf + m[0].k[0], &c, 4);
    CHECK(RShapeRun(RS_FIELD_NE, &m[0], bp, &h) == 1);
    m = RShapeMembers(RS_DELETE_THEN_CALL, &n);
    void *slot = &buf[0];
    intptr_t sp[1] = {(intptr_t)&slot};
    RShapeRun(RS_DELETE_THEN_CALL, &m[0], sp, &h);
    CHECK(nrel == 1 && lastTarget == m[0].callee[0]);
    m = RShapeMembers(RS_PAIR_CALL, &n);
    int32_t pr[2] = {1, 2};
    intptr_t pp[1] = {(intptr_t)pr};
    ncalls = 0;
    RShapeRun(RS_PAIR_CALL, &m[0], pp, &h);
    CHECK(ncalls == 1 && lastTarget == m[0].callee[0]);
    {
        unsigned nn;
        const RShapeMember *mm;
        mm = RShapeMembers(RS_CONST_ID, &nn);
        CHECK(RShapeRun(RS_CONST_ID, &mm[0], bp, &h) == mm[0].k[0]);
        CHECK(RShapeRun(RS_RET_ONE, RShapeMembers(RS_RET_ONE, &nn), bp, &h) == 1);
        CHECK(RShapeRun(RS_RET_SELF, RShapeMembers(RS_RET_SELF, &nn), bp, &h) == bp[0]);
        mm = RShapeMembers(RS_FACTORY_INIT, &nn);
        ncalls = 0;
        intptr_t fp[4] = {1, 2, 3, 4};
        RShapeRun(RS_FACTORY_INIT, &mm[0], fp, &h);
        CHECK(ncalls == 2 && lastTarget == mm[0].callee[1]);
        mm = RShapeMembers(RS_CALL_CALL_RET, &nn);
        ncalls = 0;
        RShapeRun(RS_CALL_CALL_RET, &mm[0], fp, &h);
        CHECK(ncalls == 2);
        mm = RShapeMembers(RS_DEREF_FIELD, &nn);
        uint8_t inner[0x100] = {0}, outer[0x100] = {0};
        uint8_t *ip = inner;
        memcpy(outer + mm[0].k[0], &ip, sizeof ip);
        inner[mm[0].k[1]] = 9;
        intptr_t op[1] = {(intptr_t)outer};
        CHECK(RShapeRun(RS_DEREF_FIELD, &mm[0], op, &h) == 9);
        mm = RShapeMembers(RS_STORE_SHORT_CALL, &nn);
        uint8_t ob[0x400] = {0};
        intptr_t sp2[1] = {(intptr_t)ob};
        ncalls = 0;
        RShapeRun(RS_STORE_SHORT_CALL, &mm[0], sp2, &h);
        CHECK(ncalls == 1 && ob[mm[0].k[0]] == (uint8_t)mm[0].k[1]);
        mm = RShapeMembers(RS_DTOR_DELETE_P1, &nn);
        nrel = 0;
        intptr_t dp[2] = {0, 0};
        RShapeRun(RS_DTOR_DELETE_P1, &mm[0], dp, &h);
        CHECK(nrel == 0);
        dp[0] = 8;
        RShapeRun(RS_DTOR_DELETE_P1, &mm[0], dp, &h);
        CHECK(nrel == 1);
    }
    {
        unsigned nn;
        const RShapeMember *mm;
        mm = RShapeMembers(RS_INDEX_ADDR, &nn);
        int32_t base0 = 100;
        intptr_t ip2[2] = {(intptr_t)&base0, 3};
        CHECK(RShapeRun(RS_INDEX_ADDR, &mm[0], ip2, &h) == 100 + 3 * mm[0].k[0]);
        mm = RShapeMembers(RS_EQ_P3, &nn);
        intptr_t e3[3] = {0, 0, mm[0].k[0]};
        CHECK(RShapeRun(RS_EQ_P3, &mm[0], e3, &h) == 1);
        e3[2]++;
        CHECK(RShapeRun(RS_EQ_P3, &mm[0], e3, &h) == 0);
        mm = RShapeMembers(RS_CALL_THEN_VCALL, &nn);
        nvc = 0;
        RShapeRun(RS_CALL_THEN_VCALL, &mm[0], bp, &h);
        CHECK(nvc == 1 && lastOff == mm[0].k[0]);
        mm = RShapeMembers(RS_FIRST_EQ_OR, &nn);
        int32_t fw[8] = {0};
        fw[0] = mm[0].k[1];
        fw[mm[0].k[2]] = 77;
        intptr_t fp2[1] = {(intptr_t)fw};
        CHECK(RShapeRun(RS_FIRST_EQ_OR, &mm[0], fp2, &h) == 77);
        fw[0]++;
        CHECK(RShapeRun(RS_FIRST_EQ_OR, &mm[0], fp2, &h) == mm[0].k[0]);
        mm = RShapeMembers(RS_VBASE_CALL, &nn);
        CHECK(nn >= 3);
        mm = RShapeMembers(RS_CALL_SX16, &nn);
        CHECK(nn >= 4);
    }
    {
        unsigned nn;
        const RShapeMember *mm;
        mm = RShapeMembers(RS_PTR_DIFF_SHIFT, &nn);
        int32_t d1 = 64, d2 = 0;
        intptr_t dp2[2] = {(intptr_t)&d1, (intptr_t)&d2};
        CHECK(RShapeRun(RS_PTR_DIFF_SHIFT, &mm[0], dp2, &h) == (64 >> mm[0].k[0]));
        mm = RShapeMembers(RS_FIELD_MINUS, &nn);
        uint8_t fb2[0x100] = {0};
        fb2[mm[0].k[0]] = 10;
        intptr_t fp3[1] = {(intptr_t)fb2};
        CHECK(RShapeRun(RS_FIELD_MINUS, &mm[0], fp3, &h) == 10 + mm[0].k[1]);
        mm = RShapeMembers(RS_STORE_FUNC_ADDR, &nn);
        uint8_t sf[0x100] = {0};
        intptr_t sfp[1] = {(intptr_t)sf};
        RShapeRun(RS_STORE_FUNC_ADDR, &mm[0], sfp, &h);
        uint32_t got;
        memcpy(&got, sf + mm[0].k[0], 4);
        CHECK(got == mm[0].callee[0]);
        mm = RShapeMembers(RS_VCALL_P3_DEFAULT, &nn);
        intptr_t v3[3] = {0, 0, 0};
        CHECK(RShapeRun(RS_VCALL_P3_DEFAULT, &mm[0], v3, &h) == mm[0].k[0]);
        mm = RShapeMembers(RS_CALL3_RET_CONST, &nn);
        CHECK(nn >= 2 && RShapeRun(RS_CALL3_RET_CONST, &mm[0], v3, &h) == mm[0].k[0]);
        mm = RShapeMembers(RS_FIELD_SHORT_EQ, &nn);
        uint8_t fs[0x100] = {0};
        int16_t cv = (int16_t)mm[0].k[1];
        memcpy(fs + mm[0].k[0], &cv, 2);
        intptr_t fsp[1] = {(intptr_t)fs};
        CHECK(RShapeRun(RS_FIELD_SHORT_EQ, &mm[0], fsp, &h) == 1);
        mm = RShapeMembers(RS_STORE_TWO_SHORTS_DEEP, &nn);
        CHECK(nn >= 2);
    }
    {
        unsigned nn;
        const RShapeMember *mm;
        mm = RShapeMembers(RS_RET_P1, &nn);
        intptr_t r1[1] = {77};
        CHECK(nn >= 2 && RShapeRun(RS_RET_P1, &mm[0], r1, &h) == 77);
        mm = RShapeMembers(RS_LESS_DEREF, &nn);
        int32_t lv[2] = {1, 2};
        intptr_t lp[2] = {(intptr_t)&lv[0], (intptr_t)&lv[1]};
        CHECK(RShapeRun(RS_LESS_DEREF, &mm[0], lp, &h) == 1 &&
              RShapeRun(RS_LESS_DEREF, &mm[0], (intptr_t[]){lp[1], lp[0]}, &h) == 0);
        mm = RShapeMembers(RS_CMP3_DEREF, &nn);
        CHECK(RShapeRun(RS_CMP3_DEREF, &mm[0], lp, &h) == -1 &&
              RShapeRun(RS_CMP3_DEREF, &mm[0], (intptr_t[]){lp[1], lp[0]}, &h) == 1 &&
              RShapeRun(RS_CMP3_DEREF, &mm[0], (intptr_t[]){lp[0], lp[0]}, &h) == 0);
        mm = RShapeMembers(RS_INC_FIELD32, &nn);
        uint8_t ib[0x400] = {0};
        intptr_t ibp[1] = {(intptr_t)ib};
        RShapeRun(RS_INC_FIELD32, &mm[0], ibp, &h);
        CHECK(ld32x(ib + mm[0].k[1]) == mm[0].k[2]);
        mm = RShapeMembers(RS_VCALL_GUARDED_RET, &nn);
        intptr_t vg[1] = {0};
        nvc = 0;
        CHECK(RShapeRun(RS_VCALL_GUARDED_RET, &mm[0], vg, &h) == mm[0].k[2] && nvc == 0);
        vg[0] = 4;
        RShapeRun(RS_VCALL_GUARDED_RET, &mm[0], vg, &h);
        CHECK(nvc == 1);
        mm = RShapeMembers(RS_CALL_NULL_ELSE_VCALL, &nn);
        CHECK(nn >= 2);
    }
    {
        unsigned nn;
        const RShapeMember *mm;
        mm = RShapeMembers(RS_ALLOC_CONSTRUCT_INIT, &nn);
        CHECK(nn >= 10);
        intptr_t ap[2] = {16, 5};
        ncalls = 0;
        RShapeRun(RS_ALLOC_CONSTRUCT_INIT, &mm[0], ap, &h);
        CHECK(ncalls == 4 && lastTarget == mm[0].callee[3]);
        mm = RShapeMembers(RS_CALL_USE_RELEASE, &nn);
        ncalls = 0;
        RShapeRun(RS_CALL_USE_RELEASE, &mm[0], ap, &h);
        CHECK(ncalls == 3 && lastTarget == mm[0].callee[2]);
        mm = RShapeMembers(RS_ALLOC_NODE_INIT, &nn);
        ncalls = 0;
        intptr_t an[3] = {1, 2, 3};
        RShapeRun(RS_ALLOC_NODE_INIT, &mm[0], an, &h);
        CHECK(ncalls == 3);
    }
    CHECK(RShapeFamilyOf(1, NULL) == -1);
    if (!fails) printf("rshapes ok\n");
    return fails != 0;
}
