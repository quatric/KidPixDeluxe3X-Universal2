#include "RShapes.h"
#include <string.h>

#define RSHAPE(name)                                                                                                   \
    extern const RShapeMember kRShape_##name[];                                                                        \
    extern const unsigned kRShapeCount_##name;
#include "RShapeNames.inc"
#undef RSHAPE

const RShapeMember *RShapeMembers(int family, unsigned *count)
{
    switch (family) {
#define RSHAPE(name)                                                                                                   \
    case RS_##name:                                                                                                    \
        *count = kRShapeCount_##name;                                                                                  \
        return kRShape_##name;
#include "RShapeNames.inc"
#undef RSHAPE
    default:
        *count = 0;
        return 0;
    }
}

const RShapeMember *RShapeFind(int family, uint32_t addr)
{
    unsigned n;
    const RShapeMember *m = RShapeMembers(family, &n);
    unsigned lo = 0, hi = n;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (m[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < n && m[lo].addr == addr ? &m[lo] : 0;
}

int RShapeFamilyOf(uint32_t addr, const RShapeMember **member)
{
    for (int f = 0; f < RS_COUNT; f++) {
        const RShapeMember *m = RShapeFind(f, addr);
        if (m) {
            if (member) *member = m;
            return f;
        }
    }
    return -1;
}

static int32_t ld32(const void *p)
{
    int32_t v;
    memcpy(&v, p, 4);
    return v;
}

intptr_t RShapeRun(int family, const RShapeMember *m, const intptr_t *p, const RShapeHooks *h)
{
    switch (family) {
    case RS_ALLOC_MUL:
    case RS_ALLOC_SHIFT: {
        uint32_t n = (uint32_t)p[1];
        if ((uint32_t)m->k[0] < n) {
            if (h->fail) h->fail(h->ctx);
        }
        size_t bytes =
            family == RS_ALLOC_MUL ? (size_t)(uint32_t)(n * (uint32_t)m->k[1]) : (size_t)(uint32_t)(n << m->k[1]);
        return (intptr_t)(h->alloc ? h->alloc(bytes, h->ctx) : NULL);
    }
    case RS_VCALL:
        return h->vcall((void *)p[0], m->k[0], h->ctx);
    case RS_VCALL_GUARDED:
        return p[0] ? h->vcall((void *)p[0], m->k[1], h->ctx) : 0;
    case RS_VCALL2: {
        void *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[0], sizeof inner);
        return h->vcall(inner, m->k[1], h->ctx);
    }
    case RS_VCALL_SELF_RET:
        h->vcall((void *)p[0], m->k[0], h->ctx);
        return m->k[1];
    case RS_FIELD_NE:
        return ld32((const uint8_t *)p[0] + m->k[0]) != m->k[1];
    case RS_FIELD_GUARD_CALL:
        if (ld32((const uint8_t *)p[0] + m->k[0]) != m->k[1]) h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    case RS_CALL_FIELD_THEN_CALL: {
        intptr_t a[2] = {p[0], ld32((const uint8_t *)p[0] + m->k[0])};
        h->call(m->callee[0], a, 2, h->ctx);
        h->call(m->callee[1], NULL, 0, h->ctx);
        return 0;
    }
    case RS_DELETE_THEN_CALL: {
        void *q;
        memcpy(&q, (const void *)p[0], sizeof q);
        if (q) h->release(q, h->ctx);
        h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    }
    case RS_PAIR_CALL: {
        const int32_t *src = (const int32_t *)p[0];
        intptr_t loc[2] = {src[0], src[1]};
        intptr_t a[2] = {(intptr_t)&loc[1], (intptr_t)&loc[0]};
        h->call(m->callee[0], a, 2, h->ctx);
        return 0;
    }
    case RS_BASE_THEN_VCALL: {
        intptr_t a[4] = {p[0], p[1], p[2], p[3]};
        h->call(m->callee[0], a, 4, h->ctx);
        return h->vcall((void *)p[0], m->k[0], h->ctx);
    }
    case RS_CONST_ID:
        return m->k[0];
    case RS_RET_ONE:
        return 1;
    case RS_RET_SELF:
        return p[0];
    case RS_VCALL_P3:
        return h->vcall((void *)p[2], m->k[0], h->ctx);
    case RS_VCALL_P2_GUARDED:
        return p[1] ? h->vcall((void *)p[1], m->k[1], h->ctx) : 0;
    case RS_CALL_THEN_CALL_RESULT: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        intptr_t a[2] = {r, p[0]};
        h->call(m->callee[1], a, 2, h->ctx);
        return 0;
    }
    case RS_CALL_RET_CONST:
        h->call(m->callee[0], NULL, 0, h->ctx);
        return m->k[0];
    case RS_STORE_SHORT_CALL: {
        int16_t v = (int16_t)m->k[1];
        memcpy((uint8_t *)p[0] + m->k[0], &v, 2);
        h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    }
    case RS_FREE_IF_SET: {
        void *q;
        memcpy(&q, (const void *)p[0], sizeof q);
        if (q) h->release(q, h->ctx);
        return 0;
    }
    case RS_DEREF2_SHORT: {
        const uint8_t *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[0], sizeof inner);
        int16_t v;
        memcpy(&v, inner + m->k[1], 2);
        return (uint16_t)v;
    }
    case RS_CALL_FIELD: {
        intptr_t a[1] = {ld32((const uint8_t *)p[0] + m->k[0])};
        h->call(m->callee[0], a, 1, h->ctx);
        return 0;
    }
    case RS_CALL_FIELD_RET16: {
        intptr_t a[1] = {ld32((const uint8_t *)p[0] + m->k[0])};
        return (uint16_t)h->call(m->callee[0], a, 1, h->ctx);
    }
    case RS_DEREF_FIELD: {
        const uint8_t *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[0], sizeof inner);
        return ld32(inner + m->k[1]);
    }
    case RS_COPY_THEN_CALL:
        memcpy((void *)p[2], (const void *)p[0], 4);
        h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    case RS_VCALL_THEN_VCALL:
        h->vcall((void *)p[0], m->k[0], h->ctx);
        return h->vcall((void *)p[0], m->k[1], h->ctx);
    case RS_DTOR_DELETE_P1:
    case RS_DTOR_DELETE_P2: {
        intptr_t o = family == RS_DTOR_DELETE_P1 ? p[0] : p[1];
        if (o) {
            intptr_t a[1] = {o};
            h->call(m->callee[0], a, 1, h->ctx);
            h->release((void *)o, h->ctx);
        }
        return 0;
    }
    case RS_VCALL_ARGS_RET:
        h->vcall((void *)p[0], m->k[0], h->ctx);
        return m->k[4];
    case RS_FACTORY_INIT: {
        intptr_t a0[1] = {m->k[0]};
        intptr_t r = h->call(m->callee[0], a0, 1, h->ctx);
        intptr_t a[5] = {r, p[0], p[1], p[2], p[3]};
        h->call(m->callee[1], a, 5, h->ctx);
        return r;
    }
    case RS_CALL_CALL_RET:
    case RS_CALL_CALL_RET_CHAR: {
        intptr_t a0[3] = {p[0], p[1], m->k[0]};
        intptr_t r = h->call(m->callee[0], a0, 3, h->ctx);
        intptr_t a[3] = {p[2], p[3], r};
        h->call(m->callee[1], a, 3, h->ctx);
        return r;
    }
    case RS_CALL_SX16: {
        intptr_t a[1] = {p[0]};
        return (int16_t)h->call(m->callee[0], a, 1, h->ctx);
    }
    case RS_VCALL_RET8:
        return (uint8_t)h->vcall((void *)p[0], m->k[0], h->ctx);
    case RS_INDEX_ADDR:
        return (intptr_t)(int32_t)((uint32_t)p[1] * (uint32_t)m->k[0] + (uint32_t)ld32((const void *)p[0]));
    case RS_CALL_DEREF: {
        const uint32_t *q = (const uint32_t *)h->call(m->callee[0], NULL, 0, h->ctx);
        return q ? (intptr_t)*q : 0;
    }
    case RS_CALL_RESULT_FIELD: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        return ld32((const uint8_t *)r + m->k[0]);
    }
    case RS_CALL_THEN_CALL2: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        intptr_t a[3] = {r, p[0], p[1]};
        h->call(m->callee[1], a, 3, h->ctx);
        return 0;
    }
    case RS_CALL_RET_CONST1: {
        intptr_t a[1] = {p[0]};
        h->call(m->callee[0], a, 1, h->ctx);
        return m->k[0];
    }
    case RS_VCALL_ARG:
        h->vcall((void *)p[0], m->k[0], h->ctx);
        return 0;
    case RS_EQ_P3:
        return (int32_t)p[2] == m->k[0];
    case RS_DEREF_OR_DEFAULT: {
        int32_t f = ld32((const uint8_t *)p[0] + m->k[1]);
        if (f == 0) return m->k[0];
        const uint8_t *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[3], sizeof inner);
        return ld32(inner + m->k[4]);
    }
    case RS_P2_FIELD_EQ_CALL:
        if (ld32((const uint8_t *)p[1] + m->k[0]) == m->k[1]) h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    case RS_VCALL_RET_FIELD16: {
        int32_t f = ld32((const uint8_t *)p[0] + (size_t)m->k[0] * 4);
        h->vcall((void *)p[0], m->k[1], h->ctx);
        return (int16_t)f;
    }
    case RS_FIRST_EQ_OR:
        return ld32((const void *)p[0]) == m->k[1] ? ld32((const uint8_t *)p[0] + (size_t)m->k[2] * 4) : m->k[0];
    case RS_CALL_FIELD_RET8: {
        intptr_t a[1] = {ld32((const uint8_t *)p[0] + m->k[0])};
        return (uint8_t)h->call(m->callee[0], a, 1, h->ctx);
    }
    case RS_CALL_THEN_VCALL: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        return h->vcall((void *)r, m->k[0], h->ctx);
    }
    case RS_CALL_THEN_VCALL_ARG: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        return h->vcall((void *)r, m->k[0], h->ctx);
    }
    case RS_VBASE_CALL: {
        intptr_t vt;
        memcpy(&vt, (const void *)p[0], sizeof vt);
        intptr_t a[2] = {p[0] + ld32((const uint8_t *)vt + m->k[0]), m->k[1]};
        h->call(m->callee[0], a, 2, h->ctx);
        return 0;
    }
    case RS_CALL5_ADJ: {
        intptr_t a[5] = {p[0], p[1] + m->k[0], p[1] + m->k[1], ld32((const uint8_t *)p[1] + m->k[2]), p[2]};
        h->call(m->callee[0], a, 5, h->ctx);
        return 0;
    }
    case RS_PTR_DIFF_SHIFT:
        return (int32_t)(ld32((const void *)p[0]) - ld32((const void *)p[1])) >> m->k[0];
    case RS_PTR_DIFF_MUL:
        return ((int32_t)(ld32((const void *)p[0]) - ld32((const void *)p[1])) >> m->k[0]) * m->k[1];
    case RS_FIELD_MINUS:
        return ld32((const uint8_t *)p[0] + m->k[0]) + m->k[1];
    case RS_BYTE_MASK_VCALL:
        if (((const uint8_t *)p[0])[m->k[0]] & m->k[1]) h->vcall((void *)p[0], m->k[3], h->ctx);
        return m->k[4];
    case RS_CALL_FIELD_P2_RET_P1: {
        intptr_t a[2] = {p[0], ld32((const uint8_t *)p[1] + m->k[0])};
        h->call(m->callee[0], a, 2, h->ctx);
        return p[0];
    }
    case RS_CALL_THEN_FIELD: {
        intptr_t a[3] = {p[0], m->k[0], p[1]};
        h->call(m->callee[0], a, 3, h->ctx);
        return ld32((const uint8_t *)p[0] + m->k[1]);
    }
    case RS_DEREF2_SHORT_B: {
        const uint8_t *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[0], sizeof inner);
        int16_t v;
        memcpy(&v, inner + m->k[1], 2);
        return (uint16_t)v;
    }
    case RS_FIELD_SHORT_EQ: {
        int16_t v;
        memcpy(&v, (const uint8_t *)p[0] + m->k[0], 2);
        return v == m->k[1];
    }
    case RS_CALL3_RET_CONST: {
        intptr_t a[3] = {p[0], p[1], p[2]};
        h->call(m->callee[0], a, 3, h->ctx);
        return m->k[0];
    }
    case RS_CALL3_ROT_RET_P1: {
        intptr_t a[3] = {p[1], p[2], p[0]};
        h->call(m->callee[0], a, 3, h->ctx);
        return p[0];
    }
    case RS_CALL_CALL_RET_CONST: {
        intptr_t a0[1] = {p[0]};
        intptr_t r = h->call(m->callee[0], a0, 1, h->ctx);
        intptr_t a[2] = {r, p[1]};
        h->call(m->callee[1], a, 2, h->ctx);
        return m->k[0];
    }
    case RS_STORE_FUNC_ADDR: {
        uint32_t target = m->callee[0];
        memcpy((uint8_t *)p[0] + m->k[0], &target, 4);
        return 0;
    }
    case RS_CALL_CONST_SX16: {
        intptr_t a[3] = {m->k[0], m->k[1], p[1]};
        return (int16_t)h->call(m->callee[0], a, 3, h->ctx);
    }
    case RS_CALL5_RET16: {
        intptr_t a[5] = {p[0], p[1], p[2], m->k[0], m->k[1]};
        return (uint16_t)h->call(m->callee[0], a, 5, h->ctx);
    }
    case RS_GUARDED_VCALL2: {
        void *inner;
        memcpy(&inner, (const uint8_t *)p[0] + m->k[0], sizeof inner);
        if (inner) h->vcall(inner, m->k[3], h->ctx);
        return 0;
    }
    case RS_VCALL_P3_DEFAULT:
        return p[2] ? h->vcall((void *)p[2], m->k[2], h->ctx) : m->k[0];
    case RS_STORE_SHORT_CALL_VCALL: {
        int16_t v = (int16_t)m->k[1];
        memcpy((uint8_t *)p[0] + m->k[0], &v, 2);
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        return h->vcall((void *)r, m->k[2], h->ctx);
    }
    case RS_VCALL_ARG_STORE_SHORT: {
        h->vcall((void *)p[0], m->k[0], h->ctx);
        int16_t v = (int16_t)m->k[2];
        memcpy((uint8_t *)p[0] + m->k[3], &v, 2);
        return 0;
    }
    case RS_STORE_TWO_SHORTS_DEEP: {
        const uint8_t *a;
        memcpy(&a, (const uint8_t *)p[0] + m->k[0], sizeof a);
        uint8_t *b;
        memcpy(&b, a + m->k[1], sizeof b);
        int16_t v2 = (int16_t)p[1], v3 = (int16_t)p[2];
        memcpy(b + m->k[2], &v2, 2);
        const uint8_t *a2;
        memcpy(&a2, (const uint8_t *)p[0] + m->k[3], sizeof a2);
        uint8_t *b2;
        memcpy(&b2, a2 + m->k[4], sizeof b2);
        memcpy(b2 + m->k[5], &v3, 2);
        return 0;
    }
    case RS_GUARD_VCALL_CLEAR_CALL: {
        void *q;
        memcpy(&q, (const uint8_t *)p[0] + m->k[0], sizeof q);
        if (q) h->vcall(q, m->k[2], h->ctx);
        memset((uint8_t *)p[0] + m->k[3], 0, 4);
        h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    }
    case RS_CALL_NULL_ELSE_VCALL: {
        intptr_t a[1] = {p[0]};
        intptr_t r = h->call(m->callee[0], a, 1, h->ctx);
        if (r == 0) {
            h->call(m->callee[1], NULL, 0, h->ctx);
            return 0;
        }
        return h->vcall((void *)r, m->k[1], h->ctx);
    }
    case RS_STORE_P2_CALL: {
        uint32_t v = (uint32_t)p[1];
        memcpy((uint8_t *)p[0] + m->k[0], &v, 4);
        h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    }
    case RS_LESS_FIELD_P2:
        return (uint32_t)ld32((const uint8_t *)p[0] + m->k[0]) < (uint32_t)ld32((const uint8_t *)p[1] + m->k[1]);
    case RS_LESS_DEREF:
        return (uint32_t)ld32((const void *)p[0]) < (uint32_t)ld32((const void *)p[1]);
    case RS_FIELDS_DIFFER:
        return ld32((const uint8_t *)p[0] + m->k[0]) != ld32((const uint8_t *)p[0] + m->k[1]);
    case RS_DEREF_FIELD_PTR: {
        const void *q;
        memcpy(&q, (const uint8_t *)p[0] + m->k[0], sizeof q);
        return ld32(q);
    }
    case RS_VBASE_OFFSET_PLUS: {
        intptr_t vt;
        memcpy(&vt, (const void *)p[0], sizeof vt);
        return ld32((const uint8_t *)vt + m->k[0]) + m->k[1];
    }
    case RS_RET_P1:
        return p[0];
    case RS_RET_CHAR:
        return m->k[0];
    case RS_INC_FIELD32: {
        int32_t v = ld32((const uint8_t *)p[0] + m->k[0]) + m->k[2];
        memcpy((uint8_t *)p[0] + m->k[1], &v, 4);
        return 0;
    }
    case RS_INC_FIELD16: {
        int16_t v;
        memcpy(&v, (const uint8_t *)p[0] + m->k[1], 2);
        v = (int16_t)(v + m->k[2]);
        memcpy((uint8_t *)p[0] + m->k[0], &v, 2);
        return 0;
    }
    case RS_CALL_THEN_STORE16: {
        intptr_t a[1] = {p[0]};
        h->call(m->callee[0], a, 1, h->ctx);
        int16_t v = (int16_t)m->k[1];
        memcpy((uint8_t *)p[0] + m->k[0], &v, 2);
        return 0;
    }
    case RS_CALL_FIELD_P2: {
        intptr_t a[2] = {ld32((const uint8_t *)p[0] + m->k[0]), p[1]};
        h->call(m->callee[0], a, 2, h->ctx);
        return 0;
    }
    case RS_CALL_TWO_FIELDS_P2: {
        intptr_t a[3] = {ld32((const uint8_t *)p[0] + m->k[0]), ld32((const uint8_t *)p[0] + m->k[1]), p[1]};
        h->call(m->callee[0], a, 3, h->ctx);
        return 0;
    }
    case RS_CALL_IF_P2:
        if (p[1] != m->k[0]) h->call(m->callee[0], NULL, 0, h->ctx);
        return 0;
    case RS_CALL4_STORE_P3: {
        intptr_t a[4] = {p[0], p[1], p[2], p[3]};
        h->call(m->callee[0], a, 4, h->ctx);
        uint32_t v = (uint32_t)m->k[1];
        memcpy((uint8_t *)p[2] + m->k[0], &v, 4);
        return 0;
    }
    case RS_CMP3_DEREF: {
        uint32_t a = (uint32_t)ld32((const void *)p[1]), b = (uint32_t)ld32((const void *)p[0]);
        return a == b ? m->k[0] : (a < b ? 1 : -1);
    }
    case RS_VCALL_GUARDED_RET:
        if (p[0]) h->vcall((void *)p[0], m->k[1], h->ctx);
        return m->k[2];
    case RS_VCALL_ZERO_TO_MINUS: {
        intptr_t r = h->vcall((void *)p[0], m->k[0], h->ctx);
        return r == m->k[1] ? m->k[2] : r;
    }
    case RS_CALL_IF_P1_ZERO_P2:
        if (p[0] == m->k[0] && p[1] != m->k[1]) {
            intptr_t a[1] = {p[1]};
            h->call(m->callee[0], a, 1, h->ctx);
        }
        return m->k[2];
    case RS_VBASE_BYTE_FIELD: {
        intptr_t vt;
        memcpy(&vt, (const void *)p[0], sizeof vt);
        return ((const uint8_t *)p[0])[ld32((const uint8_t *)vt + m->k[0]) + m->k[1]];
    }
    case RS_STORE_BYTE_VBASE_CALL: {
        ((uint8_t *)p[0])[m->k[0]] = (uint8_t)m->k[1];
        intptr_t vt;
        memcpy(&vt, (const void *)p[0], sizeof vt);
        intptr_t a[2] = {p[0] + ld32((const uint8_t *)vt + m->k[2]), m->k[3]};
        h->call(m->callee[0], a, 2, h->ctx);
        return 0;
    }
    case RS_CLEAR_FIELD_CALL: {
        int32_t f = ld32((const uint8_t *)p[0] + m->k[0]);
        if (f != m->k[1]) {
            intptr_t a[1] = {f};
            h->call(m->callee[0], a, 1, h->ctx);
            memset((uint8_t *)p[0] + m->k[3], 0, 4);
        }
        h->call(m->callee[1], NULL, 0, h->ctx);
        return 0;
    }
    case RS_CALL_RESULT_FIELD_NE: {
        intptr_t r = h->call(m->callee[0], NULL, 0, h->ctx);
        return ld32((const uint8_t *)r + m->k[0]) != m->k[1];
    }
    case RS_CALL_USE_RELEASE: {
        intptr_t a0[2] = {p[0], p[1]};
        intptr_t r = h->call(m->callee[0], a0, 2, h->ctx);
        intptr_t a1[1] = {r};
        intptr_t out = h->call(m->callee[1], a1, 1, h->ctx);
        intptr_t a2[2] = {p[0], r};
        h->call(m->callee[2], a2, 2, h->ctx);
        return out;
    }
    case RS_CALL_ERASE_DIFF: {
        intptr_t a0[2] = {p[0], p[1]};
        intptr_t r = h->call(m->callee[0], a0, 2, h->ctx);
        int32_t before = ld32((const uint8_t *)p[0] + m->k[0]);
        intptr_t a1[2] = {p[0], r};
        h->call(m->callee[1], a1, 2, h->ctx);
        return before - ld32((const uint8_t *)p[0] + m->k[1]);
    }
    case RS_ALLOC_NODE_INIT: {
        intptr_t a0[3] = {p[0] + m->k[0], p[2], p[1]};
        intptr_t u = h->call(m->callee[0], a0, 3, h->ctx);
        intptr_t a1[1] = {m->k[1]};
        intptr_t node = h->call(m->callee[1], a1, 1, h->ctx);
        intptr_t a2[2] = {node, u};
        h->call(m->callee[2], a2, 2, h->ctx);
        return node;
    }
    case RS_CALL_RESULT_CHAIN: {
        intptr_t a0[1] = {p[0]};
        intptr_t r = h->call(m->callee[0], a0, 1, h->ctx);
        intptr_t a1[4] = {r, p[1], p[2], p[2]};
        r = h->call(m->callee[1], a1, 4, h->ctx);
        h->call(m->callee[2], a0, 1, h->ctx);
        return r;
    }
    case RS_ALLOC_CONSTRUCT_INIT: {
        intptr_t tmp[1] = {0};
        intptr_t a0[3] = {p[0], m->k[0], m->k[1]};
        intptr_t r = h->call(m->callee[0], a0, 3, h->ctx);
        intptr_t a1[2] = {(intptr_t)tmp, p[0]};
        h->call(m->callee[1], a1, 2, h->ctx);
        intptr_t a2[3] = {(intptr_t)tmp, r + m->k[2], p[1]};
        h->call(m->callee[2], a2, 3, h->ctx);
        intptr_t a3[1] = {(intptr_t)tmp};
        h->call(m->callee[3], a3, 1, h->ctx);
        return r;
    }
    default:
        return 0;
    }
}
