/* Save states, a cheat (savestate.c; docs/PORT.md, Save states): with SAVE STATES on, F1 keeps the game as it is in a level and F2 puts
 * it back. One state, in memory, for the level it was made in. Never online, and a run that's had the option on earns no achievements. */
#ifndef SAVESTATE_H
#define SAVESTATE_H

/* F1 (SAVESTATE_SAVE) or F2 (SAVESTATE_LOAD) went down: done at the end of the game's step */
#define SAVESTATE_SAVE 1
#define SAVESTATE_LOAD 2
void savestate_key(int which);
/* At the end of each step of the game (shell_update), with whether it's in a level that's loaded and playing: a save or a load asked for
   is done here, where the game has nothing of its own on the stack */
void savestate_step(int in_level);
/* The state is no good any more: a level's loading, the game's starting again, or the port's freed something it points to */
void savestate_drop(void);
/* Whether the option's been on at any time in this run: then no achievements (game/main/achievements.c) */
int savestate_ever_on(void);
/* What to say on the screen about the last save or load, or NULL once it's been said long enough */
const char *savestate_message(void);

#endif
