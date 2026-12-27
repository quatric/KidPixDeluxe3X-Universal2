#include <stdio.h>
#include "../src/Engine/RButton.h"
static int fails, locks, releases, lastCode, notes, lastDrawn;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void lock(RButton *b)
{
    (void)b;
    locks++;
}
static void release(RButton *b)
{
    (void)b;
    releases++;
}
static void note(RButton *b, int code)
{
    (void)b;
    lastCode = code;
    notes++;
}
static void draw(RButton *b, int id)
{
    (void)b;
    lastDrawn = id;
}
static void wire(RButton *b)
{
    b->lockOwner = lock;
    b->releaseOwner = release;
    b->notify = note;
    b->draw = draw;
    b->ownerListens = true;
    b->bitmap[0] = 10;
    b->bitmap[1] = 11;
    b->bitmap[2] = 12;
    b->bitmap[3] = 13;
}
int main(void)
{
    RButton b;
    // a push button: enter and leave, click turns it on (0x65), release lets go and calls the owner
    RButtonInit(&b, RButtonKindPush);
    wire(&b);
    CHECK(RButtonHandle(&b, RButtonEnter, true) == RButtonStatePressed && lastDrawn == 11);
    CHECK(RButtonHandle(&b, RButtonLeave, true) == RButtonStateNormal && lastDrawn == 10);
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateOn && b.on && lastCode == 0x65 && notes == 1 &&
          lastDrawn == 12);
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateOn && notes == 1); // on and not a toggle: nothing
    CHECK(RButtonHandle(&b, RButtonRefresh, false) == RButtonStateOn);
    CHECK(RButtonHandle(&b, RButtonRelease, true) == RButtonStateNormal && !b.on && releases == 1);
    CHECK(RButtonHandle(&b, RButtonRefresh, false) == RButtonStateNormal);
    // a toggle: the second click turns it off, no release call
    releases = 0;
    notes = 0;
    RButtonInit(&b, RButtonKindToggle);
    wire(&b);
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateOn && notes == 1);
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateNormal && !b.on && notes == 1 && releases == 0);
    CHECK(RButtonHandle(&b, RButtonRelease, true) == RButtonStateNormal &&
          releases == 0); // only a push button calls the owner
    // a latch: a click locks it and calls the owner (0x66); leaving the locked state releases the owner
    RButtonInit(&b, RButtonKindLatch);
    wire(&b);
    locks = releases = notes = 0;
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateLocked && locks == 1 && lastCode == 0x66 &&
          lastDrawn == 13);
    CHECK(RButtonHandle(&b, RButtonLeave, true) == RButtonStateNormal && releases == 1);
    // the lock message, and its refusal when the button is not enabled
    RButtonInit(&b, RButtonKindPush);
    wire(&b);
    locks = releases = 0;
    CHECK(RButtonHandle(&b, RButtonLock, true) == RButtonStateLocked && locks == 1);
    CHECK(RButtonHandle(&b, RButtonReset, true) == RButtonStateNormal &&
          releases == 2); // leaving the lock, then a push button's reset
    b.bitmap[3] = 0;      // no art for the locked state: the lock message does nothing
    CHECK(RButtonHandle(&b, RButtonLock, true) == RButtonStateNormal && locks == 1);
    // a click on a button with art for neither the on nor the locked state drops to normal
    b.bitmap[2] = 0;
    b.state = RButtonStatePressed;
    CHECK(RButtonHandle(&b, RButtonClick, true) == RButtonStateNormal && !b.on);
    // the loader derives the kind from the ids (the first row of Easel.MHK MBTN 75: 1003 1004 1004 1004 is a toggle)
    {
        short toggle[4] = {1003, 1004, 1004, 1004}, latch[4] = {1, 2, 0, 3}, push[4] = {1, 2, 0, 0};
        RButtonInit(&b, 0);
        RButtonSetBitmaps(&b, toggle);
        CHECK(b.kind == RButtonKindToggle && b.bitmap[1] == 1004);
        RButtonInit(&b, 0);
        RButtonSetBitmaps(&b, latch);
        CHECK(b.kind == RButtonKindLatch);
        RButtonInit(&b, 0);
        RButtonSetBitmaps(&b, push);
        CHECK(b.kind == RButtonKindPush);
    }
    // the draw rule: no art or a zero id draws nothing
    RButtonInit(&b, RButtonKindPush);
    wire(&b);
    b.drawn = 0;
    b.bitmap[0] = 0;
    CHECK(RButtonDraw(&b) == 0 && b.drawn == 0);
    b.bitmap[0] = 7;
    b.hasArt = false;
    CHECK(RButtonDraw(&b) == 0 && b.drawn == 0);
    b.hasArt = true;
    CHECK(RButtonDraw(&b) == 7 && b.drawn == 1);
    if (!fails) printf("rbutton_test: ok\n");
    return fails;
}
