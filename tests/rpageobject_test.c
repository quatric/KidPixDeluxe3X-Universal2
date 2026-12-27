#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RPageObject.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RPageObject o;
    memset(&o, 0, sizeof o);
    RPageObjectSetData(&o, "abcd", 4);
    CHECK(o.data && RPageObjectDataSize(&o) == 4 && memcmp(o.data, "abcd", 4) == 0);
    int x, y;
    CHECK(RPageObjectSetOwner(&o, &x) == NULL && RPageObjectSetOwner(&o, &y) == &x);
    uint32_t e[2] = {7, 9};
    RPageObjectSetExtent(&o, e);
    CHECK(o.extent[0] == 7 && o.extent[1] == 9);
    RPageObjectSetValue(&o, 42);
    CHECK(RPageObjectValue(&o) == 42);
    CHECK(RPageObjectEffective(5, 0) == 5 && RPageObjectEffective(5, 8) == 8);
    int f = 3;
    CHECK(!RPageObjectUpdateIfChanged(&f, 3) && RPageObjectUpdateIfChanged(&f, 4) && f == 4);
    void *hnd = NULL;
    CHECK(RPageObjectSetMovie(&hnd, &x) == 1 && hnd == &x && RPageObjectSetMovie(&hnd, NULL) == 0);
    free(o.data);
    printf("rpageobject ok\n");
    return 0;
}
