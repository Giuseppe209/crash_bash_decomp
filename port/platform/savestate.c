/* Save states, a cheat (docs/PORT.md, Save states). The game's whole state is its data, in the sections the program saves at startup
 * (overlays.c), and its heap arena, as an online game's start already counts on (platform_restart): so a state is a copy of those, and of
 * the sound (audio.c), made at the end of a step of the game, where it has nothing of its own on the stack (RunModules only calls its
 * update and render). Putting the copy back at the end of a later step is the game as it was then.
 *
 * What the game's data points to outside those has to be the same at the load as at the save: the port's own copies of the level's
 * files and what it makes of them (the wide view's sand, the language's text and models, the custom heroes' models). They're made as a
 * level loads, and the state's dropped then, and wherever the port frees one of them (savestate_drop). So a state is for the level it
 * was made in, till that level ends.
 *
 * Never online, nor in a replay: a machine's own settings mustn't reach the game's state there (net.c). And a run that's had the option
 * on earns no achievements (game/main/achievements.c). */
#include <stdio.h>
#include <stdlib.h>
#include "audio.h"
#include "gfx.h"
#include "net.h"
#include "platform.h"
#include "savestate.h"
#include "settings.h"

size_t overlays_state_size(void);
void overlays_state_save(unsigned char *to);
void overlays_state_load(const unsigned char *from);
void pad_restart(void);
int platform_replaying(void);

#define MESSAGE_VBLANKS 120

static int Asked;
static unsigned char *Game;
static AudioState *Sound;
static int EverOn;
static const char *Message;
static int MessageAt;

static void say(const char *message) {
    Message = message;
    MessageAt = platform_vblanks();
    printf("save state: %s at vblank %d\n", message, platform_vblanks());
}

void savestate_key(int which) {
    if (settings()->save_states) {
        Asked = which;
    }
}

void savestate_drop(void) {
    free(Game);
    Game = NULL;
    audio_state_free(Sound);
    Sound = NULL;
}

int savestate_ever_on(void) {
    EverOn |= settings()->save_states;
    return EverOn;
}

const char *savestate_message(void) {
    if (Message != NULL && (unsigned)(platform_vblanks() - MessageAt) >= MESSAGE_VBLANKS) {
        Message = NULL;
    }
    return Message;
}

static void save(void) {
    savestate_drop();
    if ((Game = malloc(overlays_state_size())) == NULL || (Sound = audio_state_save()) == NULL) {
        savestate_drop();
        say("NO ROOM TO SAVE THE STATE");
        return;
    }
    overlays_state_save(Game);
    say("STATE SAVED");
}

static void load(void) {
    if (Game == NULL) {
        say("NO STATE SAVED IN THIS LEVEL");
        return;
    }
    overlays_state_load(Game);
    audio_state_load(Sound);
    /* the renderer looks at the game's textures again, and a rumble the state didn't have stops */
    gfx_forget_textures();
    pad_restart();
    say("STATE LOADED");
}

void savestate_step(int in_level) {
    int asked = Asked;

    if (settings()->save_states) {
        EverOn = 1;
    }
    Asked = 0;
    if (asked == 0 || !settings()->save_states) {
        return;
    }
    if (net_on() || platform_replaying()) {
        /* only the log: nothing on this machine's screen that the others' haven't */
        printf("save state: none %s\n", net_on() ? "online" : "in a replay");
    } else if (!in_level) {
        say("SAVE STATES ARE FOR LEVELS");
    } else if (asked == SAVESTATE_SAVE) {
        save();
    } else {
        load();
    }
}
