#include <stdio.h>
#include "../src/QuickDraw/QDControl.h"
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
    QDControlList *list = QDNewControlList();
    QDRect rb, rc, rr1, rr2, rs;
    QDSetRect(&rb, 10, 10, 90, 30);
    QDSetRect(&rc, 10, 40, 90, 60);
    QDSetRect(&rr1, 10, 70, 90, 90);
    QDSetRect(&rr2, 10, 100, 90, 120);
    QDSetRect(&rs, 200, 0, 216, 200);
    QDControl *btn = QDNewControl(list, &rb, "OK", true, 0, 0, 1, QDPushButton, NULL);
    QDControl *chk = QDNewControl(list, &rc, "Sound", true, 5, 0, 1, QDCheckBox, NULL);
    QDControl *ra = QDNewControl(list, &rr1, "A", true, 1, 0, 1, QDRadioButton, NULL);
    QDControl *rb2 = QDNewControl(list, &rr2, "B", true, 0, 0, 1, QDRadioButton, NULL);
    QDControl *bar = QDNewControl(list, &rs, "", true, 50, 0, 100, QDScrollBar, NULL);
    CHECK(QDGetControlValue(chk) == 1); // clamped to the range
    QDControl *hit;
    CHECK(QDFindControl(list, (QDPoint){20, 50}, &hit) == QDInButton && hit == btn);
    CHECK(QDFindControl(list, (QDPoint){50, 50}, &hit) == QDInCheckBox && hit == chk);
    CHECK(QDFindControl(list, (QDPoint){150, 5}, &hit) == QDNoPart && hit == NULL);
    // checkbox toggles; radio buttons are exclusive
    CHECK(QDClickControl(list, chk, QDInCheckBox, 0) && QDGetControlValue(chk) == 0);
    CHECK(QDClickControl(list, rb2, QDInCheckBox, 0) && QDGetControlValue(rb2) == 1 && QDGetControlValue(ra) == 0);
    // scroll bar parts: arrows, track, thumb (value 50 of 0..100 puts the thumb mid-track)
    CHECK(QDTestControl(bar, (QDPoint){5, 205}) == QDInUpButton &&
          QDTestControl(bar, (QDPoint){195, 205}) == QDInDownButton);
    int16_t thumb = (int16_t)(16 + 152 * 50 / 100); // track = 200 - 32 - 16 = 152 -> 76 px
    CHECK(QDTestControl(bar, (QDPoint){(int16_t)(thumb + 5), 205}) == QDInThumb);
    CHECK(QDTestControl(bar, (QDPoint){30, 205}) == QDInPageUp &&
          QDTestControl(bar, (QDPoint){(int16_t)(thumb + 40), 205}) == QDInPageDown);
    CHECK(QDClickControl(list, bar, QDInDownButton, 10) && QDGetControlValue(bar) == 51);
    CHECK(QDClickControl(list, bar, QDInPageUp, 10) && QDGetControlValue(bar) == 41);
    QDSetControlValue(bar, 3);
    QDClickControl(list, bar, QDInPageUp, 10);
    CHECK(QDGetControlValue(bar) == 0 && !QDClickControl(list, bar, QDInUpButton, 10)); // clamped at the minimum
    QDSetControlRange(bar, 0, 20);
    QDSetControlValue(bar, 99);
    CHECK(QDGetControlValue(bar) == 20);
    // hidden or dimmed controls are not hit
    QDHideControl(btn);
    CHECK(QDFindControl(list, (QDPoint){20, 50}, NULL) == QDNoPart);
    QDShowControl(btn);
    QDHiliteControl(btn, 255);
    CHECK(QDFindControl(list, (QDPoint){20, 50}, NULL) == QDNoPart);
    QDHiliteControl(btn, 0);
    CHECK(QDFindControl(list, (QDPoint){20, 50}, NULL) == QDInButton);
    QDDisposeControlList(list);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
