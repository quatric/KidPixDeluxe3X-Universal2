#include <string.h>
#include "RButton.h"

void RButtonInit(RButton *b, int kind)
{
    memset(b, 0, sizeof *b);
    b->kind = kind;
    b->hasArt = true;
}

void RButtonSetBitmaps(RButton *b, const short ids[4])
{
    for (int i = 0; i < 4; i++)
        b->bitmap[i] = ids[i];
    if (ids[2] != 0)
        b->kind = RButtonKindToggle;
    else if (ids[3] != 0)
        b->kind = RButtonKindLatch;
}

int RButtonDraw(RButton *b)
{
    if (!b->hasArt) return 0;
    int id = b->bitmap[b->state & 3];
    if (id == 0) return 0;
    if (b->draw) b->draw(b, id);
    b->drawn++;
    return id;
}

int RButtonHandle(RButton *b, int message, bool redraw)
{
    int before = b->state;
    switch (message) {
    case RButtonEnter:
    case RButtonPress:
        b->state = RButtonStatePressed;
        break;
    case RButtonLeave:
        b->state = RButtonStateNormal;
        break;
    case RButtonClick:
    case RButtonForceClick:
        if (b->bitmap[2] == 0 && b->bitmap[3] == 0) {
            b->state = RButtonStateNormal;
            break;
        }
        if (!b->on || message == RButtonForceClick) {
            int code;
            if (b->kind == RButtonKindLatch) {
                b->state = RButtonStateLocked;
                if (b->lockOwner) b->lockOwner(b);
                code = 0x66;
            } else {
                b->state = RButtonStateOn;
                b->on = true;
                code = 0x65;
            }
            if (b->ownerListens && b->notify) b->notify(b, code);
        } else if (b->kind == RButtonKindToggle) {
            b->state = RButtonStateNormal;
            b->on = false;
        } else {
            return b->state; // a button that is on and not a toggle keeps its state and does not redraw
        }
        break;
    case RButtonRefresh:
        b->state = b->on ? RButtonStateOn : RButtonStateNormal;
        break;
    case RButtonRelease:
    case RButtonReset:
        b->state = RButtonStateNormal;
        b->on = false;
        if (b->kind == RButtonKindPush && b->releaseOwner) b->releaseOwner(b);
        break;
    case RButtonLock:
        if (b->bitmap[3] == 0) return b->state;
        b->state = RButtonStateLocked;
        if (b->lockOwner) b->lockOwner(b);
        break;
    }
    if (b->state != before) {
        if (before == RButtonStateLocked && b->releaseOwner) b->releaseOwner(b);
        if (redraw) RButtonDraw(b);
    }
    return b->state;
}
