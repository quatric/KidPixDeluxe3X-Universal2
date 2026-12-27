#include "../src/Engine/RLeaf158.h"
#include <stdio.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint8_t M[0x8000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
/* a simple host model of the guest lists: each list head h has a vector of values stored at a side table; the callbacks
 * keep it in sync with the head's next word */
static int vals[66][32], cnt[66];
static int slot(uint32_t head)
{
    return head == 0x100 ? 65 : head >= 0x1000 && head < 0x1400 ? (int)((head - 0x1000) / 8) : 62;
}
static void sync(uint32_t head)
{
    int s = slot(head);
    w32(head, cnt[s] ? head + 1 : head);
}
static int nspl, nmerge, nswap, ndest;
static uint32_t splf(A8)
{
    int sc = slot(a), sl = slot(c);
    vals[sc][cnt[sc]++] = vals[sl][0];
    memmove(vals[sl], vals[sl] + 1, sizeof(int) * (cnt[sl] - 1));
    cnt[sl]--;
    sync(a);
    sync(c);
    nspl++;
    return 0;
}
static uint32_t mrgf(A8)
{
    int x = slot(a), y = slot(b);
    int tmp[64], n = 0, i = 0, j = 0;
    while (i < cnt[x] && j < cnt[y])
        tmp[n++] = vals[x][i] <= vals[y][j] ? vals[x][i++] : vals[y][j++];
    while (i < cnt[x])
        tmp[n++] = vals[x][i++];
    while (j < cnt[y])
        tmp[n++] = vals[y][j++];
    memcpy(vals[x], tmp, sizeof(int) * n);
    cnt[x] = n;
    cnt[y] = 0;
    sync(a);
    sync(b);
    nmerge++;
    return 0;
}
static uint32_t swpf(A8)
{
    int x = slot(a), y = slot(b);
    int tmp[32];
    memcpy(tmp, vals[x], sizeof tmp);
    memcpy(vals[x], vals[y], sizeof tmp);
    memcpy(vals[y], tmp, sizeof tmp);
    int t = cnt[x];
    cnt[x] = cnt[y];
    cnt[y] = t;
    sync(a);
    sync(b);
    nswap++;
    return 0;
}
static uint32_t dstf(A8)
{
    ndest++;
    return 0;
}

int main(void)
{
    int in[7] = {5, 3, 9, 1, 7, 2, 8};
    /* head 0x100 holds the list; the node chain words only need next != head and the second node's next != head */
    w32(0x100, 0x101);
    w32(0x101, 0x102);
    memcpy(vals[65], in, sizeof in);
    cnt[65] = 7;
    /* the guard reads word(word(head)) which is 0x102 != head */
    RListMergeSort(&G, 0x100, 0, 0x1000, splf, mrgf, swpf, dstf);
    CHECK(cnt[65] == 7);
    for (int i = 0; i < 6; i++)
        CHECK(vals[65][i] <= vals[65][i + 1]);
    CHECK(vals[65][0] == 1 && vals[65][6] == 9 && ndest == 65 && nspl == 7);
    /* short lists are untouched */
    w32(0x100, 0x100);
    nspl = 0;
    RListMergeSort(&G, 0x100, 0, 0x1000, splf, mrgf, swpf, dstf);
    CHECK(nspl == 0);
    w32(0x100, 0x200);
    w32(0x200, 0x100);
    RListMergeSort(&G, 0x100, 0, 0x1000, splf, mrgf, swpf, dstf);
    CHECK(nspl == 0);
    return fails != 0 ? 1 : (printf("rleaf158 OK\n"), 0);
}
