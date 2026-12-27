#include <stdio.h>
#include <string.h>
#include "../src/Engine/RLibraryList.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RLibraryList l;
    RLibraryListInit(&l);
    RLibraryListAdd(&l, "Zebra.klb", 1);
    RLibraryListAdd(&l, "Ant.klb", 1);
    RLibraryListAdd(&l, "Spin.3da", 0);
    RLibraryListAdd(&l, "-", 1);
    RLibraryListAdd(&l, "Cube.3da", 0);
    RLibraryListAdd(&l, "Mid.klb", 1);
    CHECK(l.count == 6 && strcmp(l.items[0].name, "Zebra") == 0); // cut at the dot
    RLibraryListSort(&l);
    // regular first by name ("-" sorts before the letters), then the 3D toons by name
    CHECK(strcmp(l.items[0].name, "-") == 0 && strcmp(l.items[1].name, "Ant") == 0 &&
          strcmp(l.items[2].name, "Mid") == 0 && strcmp(l.items[3].name, "Zebra") == 0);
    CHECK(strcmp(l.items[4].name, "Cube") == 0 && strcmp(l.items[5].name, "Spin") == 0);
    CHECK(l.items[0].number == 0 && l.items[3].number == 3 && l.items[4].number == 0 && l.items[5].number == 1);
    CHECK(RLibraryListFirstOfSecondCategory(&l) == 4);
    RLibraryList none;
    RLibraryListInit(&none);
    RLibraryListAdd(&none, "A.klb", 1);
    RLibraryListSort(&none);
    CHECK(RLibraryListFirstOfSecondCategory(&none) == 0);
    // keys: down from Ant (1) goes to Mid (2); up from Ant skips the separator and stays (index 0 is "-", -1 is out)
    RLibraryListSelect(&l, 1);
    CHECK(RLibraryListStep(&l, 1) == 2 && l.selection[0] == 2);
    CHECK(RLibraryListStep(&l, -1) == 1);
    CHECK(RLibraryListStep(&l, -1) == 1); // the item before is "-": two back is -1, so nothing
    RLibraryListSelect(&l, 5);
    CHECK(RLibraryListStep(&l, 1) == 5); // the end
    // a separator in the middle is stepped over
    RLibraryList s;
    RLibraryListInit(&s);
    RLibraryListAdd(&s, "a", 0);
    RLibraryListAdd(&s, "b", 0);
    strcpy(s.items[1].name, "-");
    RLibraryListAdd(&s, "c", 0);
    s.items[2].number = 0;
    RLibraryListSelect(&s, 0);
    CHECK(RLibraryListStep(&s, 1) == 2);
    CHECK(RLibraryListStep(&s, -1) == 0);
    // tabs each remember a selection
    RLibraryListSelect(&l, 3);
    CHECK(RLibraryListSelectTab(&l, 1) == 0 && l.tab == 1);
    RLibraryListSelect(&l, 4);
    CHECK(RLibraryListSelectTab(&l, 0) == 3 && RLibraryListSelectTab(&l, 1) == 4);
    CHECK(RLibraryListSelect(&l, 6) == -1 && RLibraryListSelect(&l, -1) == -1 && l.selection[1] == 4);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
