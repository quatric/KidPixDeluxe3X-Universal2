#include "../src/Engine/RLeaf221.h"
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
static uint8_t M[0x2000];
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
static char lg[300];
static uint32_t gh(A8)
{
    return 0x55;
}
static uint32_t u8(A8)
{
    return a == 1 ? 0x1000 : a == 2 ? 0x1010 : 0x1020;
}
static uint32_t mk(A8)
{
    char t[40];
    snprintf(t, sizeof t, "mk%x:%x,", a, b);
    strcat(lg, t);
    return 0;
}
static uint32_t cend(A8)
{
    char t[40];
    snprintf(t, sizeof t, "end%x:%x/%x/%x,", a, b, c, d);
    strcat(lg, t);
    return 0;
}
static uint32_t dis(A8)
{
    char t[20];
    snprintf(t, sizeof t, "d%x,", a);
    strcat(lg, t);
    return 0;
}
static uint32_t len(A8)
{
    return (uint32_t)strlen((char *)M + a);
}
static uint32_t mkrec(A8)
{
    strcat(lg, "rec,");
    return 0;
}
static uint32_t deref(A8)
{
    return a;
}
static uint32_t wport(A8)
{
    return 0x777;
}
static uint32_t rtext(A8)
{
    return 0x900;
}
static uint32_t rlen(A8)
{
    return 5;
}
static uint32_t tes(A8)
{
    char t[40];
    snprintf(t, sizeof t, "set%x:%x:%x,", a, b, c);
    strcat(lg, t);
    return 0;
}
static uint32_t getr(A8)
{
    w32(b, 0x00010002);
    w32(b + 4, 0x00030004);
    strcat(lg, "rect,");
    return 0;
}
static uint32_t setw(A8)
{
    char t[30];
    snprintf(t, sizeof t, "win%x,", a);
    strcat(lg, t);
    return 0;
}
static uint32_t refr(A8)
{
    char t[40];
    snprintf(t, sizeof t, "ref%x:%x:%x,", a, b, c);
    strcat(lg, t);
    return 0;
}
static uint32_t drec(A8)
{
    strcat(lg, "free,");
    return 0;
}
int main(void)
{
    RParserEndOps po = {gh, u8, mk, cend, dis};
    RParserEndElement(&G, 9, 1, 2, 3, 0x100, &po);
    /* qualified (3 -> 0x1020) at +8, namespace (2 -> 0x1010) at +4, element (1 -> 0x1000) at +0 */
    CHECK(!strcmp(lg, "mk108:1020,mk104:1010,mk100:1000,end55:100/104/108,d100,d104,d108,"));
    lg[0] = 0;
    RParserEndElement(&G, 9, 0, 0, 0, 0x100, &po);
    CHECK(strstr(lg, "mk108:0,mk104:0,mk100:0,"));
    /* text set */
    RSetTextOps so = {len, mkrec, deref, wport, rtext, rlen, tes, getr, setw, refr, drec};
    uint32_t self = 0x200, te = 0x300;
    w32(self + 4, 0x400);
    w32(self + 0x18, te);
    w32(te + 0x52, 0xdead);
    strcpy((char *)M + 0x500, "hello");
    lg[0] = 0;
    RTextSetAndRefresh(&G, self, 0, 0x600, 0x700, &so);
    CHECK(lg[0] == 0);
    RTextSetAndRefresh(&G, self, 0x500, 0x600, 0x700, &so);
    CHECK(!strcmp(lg, "rec,set900:5:300,rect,win400,rect,ref200:20001:40003,free,"));
    CHECK(r32(te + 0x52) == 0xdead);
    return fails != 0 ? 1 : (printf("rleaf221 OK\n"), 0);
}
