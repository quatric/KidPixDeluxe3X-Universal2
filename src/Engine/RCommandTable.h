// The command table of the tool-manager's command handler (FUN_00047dfc, 10709 bytes): a switch on the command number
// whose cases build an event record (word 0 = 0, word 1 = 0xffff, then the event number) and post it with FUN_000cff82.
// The 41 cases that post one fixed event number are extracted here mechanically from the decompilation (the case labels
// and the number stored after the 0xffff word); the other cases call helpers, look up the active tool or post computed
// values, and are not in the table. A number of 0 posts the record with no event number.
#ifndef RCOMMANDTABLE_H
#define RCOMMANDTABLE_H
#define RCOMMAND_COUNT 41
typedef struct RCommandEvent {
    int command;
    int event;
} RCommandEvent;
extern const RCommandEvent RCommandEvents[RCOMMAND_COUNT]; // sorted by command
// The event number a command posts, or -1 when the command is not a fixed one.
int RCommandEventFor(int command);
#endif
