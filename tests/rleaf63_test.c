#include "../src/Engine/RLeaf63.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
/* fake guest memory: word at address a is mem[a / 4] */
static uint32_t mem[64];
static uint32_t rdm(uint32_t a)
{
    return mem[a / 4];
}
static uint32_t rh, ra, rb;
static int rn;
static void rel(uint32_t h, int a, int b)
{
    rh = h;
    ra = a;
    rb = b;
    rn++;
}
static int dn;
static uint32_t dsum;
static void dest(uint32_t i)
{
    dn++;
    dsum += i;
}
static int fin;
static void fi(RWordVec63 *v)
{
    (void)v;
    fin++;
}
static int pd;
static void pdest(void *p)
{
    (void)p;
    pd++;
}
static int used;
static void bld(RNode63 *l, uint32_t c, uint32_t d)
{
    for (uint32_t i = 0; i < c + d; i++) {
        RNode63 *n = calloc(1, 16);
        n->next = l;
        n->prev = l->prev;
        l->prev->next = n;
        l->prev = n;
    }
}
static void usel(uint32_t a, uint32_t b, RNode63 *l)
{
    used = (int)(a + b);
    CHECK(l->next != l);
}
int main(void)
{
    uint8_t o[0x40] = {0};
    uint32_t v = 8, w;
    mem[(8 + 8) / 4] = 77;
    memcpy(o + 0x10, &v, 4);
    CHECK(RSwapCurrent(o, 8, rdm, rel) == 0 && rn == 0);
    CHECK(RSwapCurrent(o, 12, rdm, rel) == 0 && rn == 1 && rh == 77 && ra == 0 && rb == 1);
    memcpy(&w, o + 0x18, 4);
    CHECK(w == 8);
    memcpy(&w, o + 0x10, 4);
    CHECK(w == 12);
    memset(o, 0, sizeof o);
    rn = 0;
    RSwapCurrent(o, 4, rdm, rel);
    CHECK(rn == 0);
    /* slots at 0x80..0x88: pointers to records at 0x90 and 0xa0 */
    uint32_t b = 0x80, e = 0x88;
    memcpy(o + 0x20, &b, 4);
    memcpy(o + 0x24, &e, 4);
    mem[0x80 / 4] = 0x90;
    mem[0x84 / 4] = 0xa0;
    mem[0x94 / 4] = 0x40;
    mem[0x44 / 4 + 0] = 0;
    mem[0x48 / 4] = 5;
    mem[0xa4 / 4] = 0;
    rn = 0;
    CHECK(RReleaseAllSlots(o, rdm, rel) == 0 && rn == 1 && rh == 5 && ra == 0 && rb == 0);
    RDestroyWordVec(NULL, dest, fi);
    CHECK(fin == 0);
    RWordVec63 *vec = malloc(sizeof *vec);
    vec->begin = malloc(12);
    vec->end = vec->begin + 3;
    vec->begin[0] = 1;
    vec->begin[1] = 2;
    vec->begin[2] = 3;
    uint32_t *keep = vec->begin;
    RDestroyWordVec(vec, dest, fi);
    CHECK(dn == 3 && dsum == 6 && fin == 1);
    free(keep);
    RNode63 head = {&head, &head};
    RNode63 *n1 = calloc(1, 16), *n2 = calloc(1, 16);
    n1->next = n2;
    n2->next = &head;
    head.next = n1;
    RFreeList(&head, pdest);
    CHECK(pd == 2);
    RWithTempList(1, 2, 2, 1, bld, usel);
    CHECK(used == 3);
    if (!fails) printf("rleaf63 ok\n");
    return fails != 0;
}
