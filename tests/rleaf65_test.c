#include "../src/Engine/RLeaf65.h"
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
static char lt(const uint32_t *a, const uint32_t *b)
{
    return *a < *b;
}
static void prep(RVec55 *v, int n)
{
    v->begin = v->end = malloc((size_t)n * 4);
    v->cap = v->begin + n * 4;
}
static int16_t sc(int off, uint32_t k)
{
    return (int16_t)(off * (int)k);
}
static uint32_t acc;
static void ac(uint32_t p)
{
    acc = acc * 10 + p;
}
static int dn;
static void ds(uint8_t *r)
{
    (void)r;
    dn++;
}
static int fn;
static void fi(RVec55 *v)
{
    (void)v;
    fn++;
}
int main(void)
{
    uint32_t pal[4] = {0x10, 0x11, 0x12, 0x13};
    uint8_t src[6] = {1, 0, 3, 2, 0, 1};
    uint32_t dst[6];
    memset(dst, 0xaa, sizeof dst);
    RPaletteExpand((uint8_t *)dst, src, 12, 3, 3, 2, pal, 0);
    CHECK(dst[0] == 0x11 && dst[1] == 0x10 && dst[2] == 0x13 && dst[3] == 0x12 && dst[4] == 0x10 && dst[5] == 0x11);
    memset(dst, 0xaa, sizeof dst);
    RPaletteExpand((uint8_t *)dst, src, 12, 3, 3, 2, pal, 1);
    CHECK(dst[0] == 0x11 && dst[1] == 0xaaaaaaaa && dst[4] == 0xaaaaaaaa && dst[5] == 0x11);
    RPaletteExpand((uint8_t *)dst, src, 12, 3, 3, 0, pal, 0);
    CHECK(dst[0] == 0x11);
    uint32_t arr[32] = {0}; /* items at 0, 8, 16; insert at slot 24 */
    arr[0] = 5;
    arr[8] = 20;
    arr[16] = 40;
    uint32_t it[8] = {30};
    RInsertItem8(arr + 24, it, lt);
    CHECK(arr[0] == 5 && arr[8] == 20 && arr[16] == 30 && arr[24] == 40);
    RVec55 v;
    uint32_t val = 7;
    RFillWords65(&v, 3, &val, prep);
    CHECK(v.end == v.begin + 12 && ((uint32_t *)v.begin)[2] == 7);
    free(v.begin);
    uint8_t o[0x80] = {0};
    int16_t f24 = 100, f26 = 200, f28 = 10, f2a = 20;
    uint32_t k = 3;
    memcpy(o + 0x24, &f24, 2);
    memcpy(o + 0x26, &f26, 2);
    memcpy(o + 0x28, &f28, 2);
    memcpy(o + 0x2a, &f2a, 2);
    int16_t in[2] = {15, 30}, out[2] = {0, 0};
    RMapPointScaled65(o, out, in, sc);
    CHECK(out[1] == 105 && out[0] == 210);
    int16_t one = 1;
    memcpy(o + 0x56, &one, 2);
    memcpy(o + 0x58, &one, 2);
    memcpy(o + 0x5c, &k, 4);
    memcpy(o + 0x60, &k, 4);
    RMapPointScaled65(o, out, in, sc);
    CHECK(out[1] == 100 + 15 && out[0] == 200 + 30);
    RLNode65 a = {0}, b = {0}, c = {0};
    a.next = &b;
    b.next = &c;
    a.payload = 1;
    b.payload = 2;
    c.payload = 3;
    CHECK(RForEachNode(&a, &c, ac) == ac && acc == 12);
    RChain65 ch;
    memset(&ch, 0, sizeof ch);
    RSNode65 *n1 = malloc(sizeof *n1), *n2 = malloc(sizeof *n2);
    n1->next = n2;
    n2->next = NULL;
    ch.head = n1;
    RFreeChain(&ch);
    CHECK(ch.head == NULL);
    uint8_t recs[0x30];
    RVec55 rv = {recs, recs + 0x30, recs + 0x30};
    RDestroyRecords24(&rv, ds, fi);
    CHECK(dn == 2 && fn == 1);
    if (!fails) printf("rleaf65 ok\n");
    return fails != 0;
}
