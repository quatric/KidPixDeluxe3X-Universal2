// RKeyNames: the key name chain of FUN_0023f5cc.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RKeyNames.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int parse(const char *s, unsigned char *k, unsigned char *m)
{
    unsigned char out[2] = {0, 0};
    int r = RKeyNameParse(s, (short)strlen(s), out);
    *k = out[0];
    *m = out[1];
    return r;
}
int main(void)
{
    unsigned char k, m;
    CHECK(RKEYNAMES_COUNT == 87);
    CHECK(parse("key0", &k, &m) == 3 && k == '0' && m == 0);
    CHECK(parse("keyA", &k, &m) == 3 && k == 'A');
    CHECK(parse("keyADD", &k, &m) == 5 && k == 107); // longer name first
    CHECK(parse("keyBACKSPACE", &k, &m) == 11 && k == 8);
    CHECK(parse("keyB", &k, &m) == 3 && k == 66);
    CHECK(parse("keyF9", &k, &m) == 4 && k == 120);
    CHECK(parse("keyF3", &k, &m) == 4 && k == 114);
    CHECK(parse("keyF12", &k, &m) == 4 && k == 112); // the binary tries keyF1 first
    CHECK(parse("keySPACE", &k, &m) == 7 && k == 32);
    CHECK(parse("keyNUM9", &k, &m) == 6 && k == 105 && parse("keyNUM0", &k, &m) == 6 && k == 96);
    CHECK(parse("keyDIVIDE", &k, &m) == 8 && k == 111 && parse("keyDECIMAL", &k, &m) == 9 && k == 110);
    CHECK(parse("keyPAGEDOWN", &k, &m) == 10 && k == 34 && parse("keyPAGEUP", &k, &m) == 8 && k == 33);
    CHECK(parse("keyDELETE", &k, &m) == 8 && k == 46 && parse("keyDOWN", &k, &m) == 6 && k == 40);
    CHECK(parse("keySHIFT", &k, &m) == 7 && k == 0 && m == 4);
    CHECK(parse("keyCONTROL", &k, &m) == 9 && m == 1 && parse("keyCOMMAND", &k, &m) == 9 && m == 2 &&
          parse("keyOPTION", &k, &m) == 8 && m == 8);
    CHECK(parse("keyENTER", &k, &m) == 7 && k == 13 && parse("keyRETURN", &k, &m) == 8 && k == 13);
    CHECK(parse("keyUP", &k, &m) == 4 && k == 38 && parse("keyTAB", &k, &m) == 5 && k == 9);
    CHECK(parse("abc", &k, &m) == 0 && k == 0);             // under four characters
    CHECK(parse("nokey", &k, &m) == 3 && k == 0 && m == 0); // no match
    CHECK(parse("keySHI", &k, &m) == 3 && m == 0);          // text shorter than the name
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}
