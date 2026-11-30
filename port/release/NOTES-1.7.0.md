# Crash Bash Port 1.7.0

Save states, as a cheat. Up to 50 hero packs, with a scrolling row to pick from. The computer players play as they did on the PS1. The
European disc's warp rooms are in your language. UNLIMITED stays smooth under a frame limiter.

**These downloads have no game data.** You need your own copy of Crash Bash, the USA release or the European one. On Windows and
Linux, put your disc image (a .cue with its .bin, a raw .bin or an .iso) next to the program and run it: it copies what it needs once.
On Android it asks for the disc image the first time. Your saves and settings carry over from earlier versions.

## Save states

SAVE STATES, on the Game page under Settings in the menu the game opens with (in RecompLauncher, a launch option), is a cheat and off
by default. With it on, F1 saves the game where you are in a level and F2 puts it back. A state is for the level it was made in, and
goes when another level loads. A game played with save states on earns no achievements, and they're never used online.

## Hero packs

The character select's third row holds the heroes of up to 50 hero packs. It shows four at a time and scrolls, with arrows that say
how many more heroes are that way, which the mouse can press too. Every hero is made as the game starts, so the row never stops to
make one. They're kept made between runs, so the game starts quickly with many packs, in half the memory it took before. Scrolling
the row back, or with heroes already picked, no longer crashes.

The hero tool no longer makes a model that's all flat swatches of colour come out black.

## Computer players

Two differences from the PS1, found by playing the port and the original side by side:

- In the ball games (Crashball, Beach Ball, N.Ballism, Sky Balls) the computer players aimed their returns badly, and in N.Ballism
  they never went for the orbs. They play as on the PS1 now, which makes them harder.
- In every game the computer players acted again at once, where on the PS1 they wait a moment first. They wait now.

## The European disc's words

With the European disc in French, German, Italian or Spanish, much more of the game is in your language, and in the European game's
own words (a Spanish player's report, checked line by line against their shots of the PS1 game). 22 more of the game's lines are
translated than in 1.6.0, and more show the right translation.

**The warp rooms**, whose text is on the disc but scrambled, which 1.6.0 didn't know:

- At a challenge's door: PRESS LEFT - RIGHT TO SELECT CHALLENGE and PRESS X BUTTON TO START.
- On the warp pad: PRESS LEFT - RIGHT TO SELECT WARP ROOM and PRESS X BUTTON TO ENTER.
- YOU MUST DEFEAT PAPU PAPU BEFORE YOU CAN GO TO THE NEXT WARP ROOM.
- What each boss needs: YOU NEED 4 TROPHIES TO FACE PAPU PAPU, and the Bearminator's, the tank boss's and N. Oxide's.
- What each bonus level needs: Dragon Drop, Mallet Mash, Keg Kaboom, Dante's Dash, Splash Dash and Swamp Fox.
- At the computer: PRESS X BUTTON TO SAVE, in the warp rooms' own wording.
- The name screen: ENTER NAME, DONE and CANCEL. Its letter keys were partly wrong in other languages (bytes of the disc read as words),
  and are plain A to Z again, as in the European game.
- COMPLETE ALL CHALLENGES TO UNLOCK THIS LEVEL, in French and German (the European disc's own table for it is broken, so Italian and
  Spanish stay in English).

**The warp rooms' pictures:**

- The Save Game sign is in your language: Guardar Juego in Spanish.
- The warp room selection screen shows each room in your language (SALA GUERRA 2), where with the European disc it was empty.

**Elsewhere:**

- **Each place's own wording.** A line the game uses in two places gets each place's translation: a challenge's PULSA X PARA EMPEZAR,
  not the battle menu's PULSA X PARA INICIAR COMBATE.
- **Questions.** QUIT GAME?, RETURN TO WARP ROOM?, CHANGE ARENA? and EXIT ARENA? show as questions, as ¿SALIR DEL JUEGO?, not as the
  menu rows without the question mark.
- **The main menu's description**, COMPLETE EACH WARP ROOM TO UNLOCK FURTHER LEVELS, which the European English words otherwise.
- **The memory card screens.** PRESS O BUTTON TO UNLOCK LOCKED LEVELS USING MEMORY CARD IN MEMORY CARD SLOT 1, and the warning for a
  card that isn't formatted.
- **PRESS X BUTTON TO FORCE VICTORY**, worded otherwise in the European English too.

With the Adventure played in each of the four languages up to its second warp room, nothing was left in English that the European game
has in your language. What the European game itself leaves in English stays so: the level signs, the names of the games and arenas,
the credits and YOU ALREADY HAVE A TROPHY....

## Frame rate

- **A frame limiter outside the game no longer makes it stutter.** With UNLIMITED and VSYNC off, capping the frame rate with RivaTuner
  or the like made the game stutter (a player's report). The pictures now follow the game's own clock and the moment each will show:
  at a 60 cap, the game's movement is off by 1.4 ms a picture where it was 16.5 ms, and every picture moves.
- **The falling wumpa fruit fall smoothly.** Above 30 FPS, the bash modes' falling wumpa fruit (and anything else that turns by
  swapping models) jumped back and forth as it fell.

Above 30 FPS, what's on screen is one game frame (about 33 ms) behind the game, as it's drawn between two frames. At 30 each frame is
shown as it's made, so 30 answers quickest; under a frame limiter the delay is kept as small as it can be.

## Fixes

- A crash in the race games (Dot Dash, Toxic Dash, Splash Dash, Dante's Dash): a cart's shield could go on moving its glow after the
  glow had ended, writing over whatever had taken its place, and in Toxic Dash that crashed the game.

## Online

Everyone in an online game needs this same version: 1.7.0 and 1.6.0 can't play together, and the game says so if they try. Everyone
also needs the same disc's data, USA or European. Hero packs have to match, as before.

## How it's been tested

On each of the three, the release build plays every game mode, and Bobby loads and plays from his hero pack. On Windows and Linux it
also goes through the launcher's menus and its CONTROLS page. On Windows a whole Adventure plays through to 200% and loads back the same,
the bosses are beaten, save states, achievements and online play pass, and the game comes out the same step by step under every picture
setting. The European disc's warp rooms, name screen and warp screen were checked in Spanish against a player's shots of the PS1 game,
and an Adventure in French, German, Italian and Spanish left nothing in English that the European game translates. UNLIMITED was
measured against a frame limiter.

No Mac version. The Japanese version's data isn't supported.

## Licence

The port's own code is MIT. Crash Bash's code and data belong to their respective owners, and nothing here grants any right to the
game. See `LICENSE.txt` in the Windows and Linux downloads, or the repository: it includes SDL3's, zlib's, miniupnpc's, libnatpmp's,
Kenney's, Recomp Achievements', rcheevos', cJSON's and cgltf's licences, and the hero tool's Dear ImGui and Fredoka font licences.
