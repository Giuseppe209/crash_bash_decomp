# Crash Bash Port 1.6.0

The European disc plays too, in its five languages. Saves come over from an emulator's memory card and go back to one, there's an
unlimited frame rate, and a crash in Manic Panic is fixed.

**These downloads have no game data.** You need your own copy of Crash Bash, the USA release or the European one. On Windows and
Linux, put your disc image (a .cue with its .bin, a raw .bin or an .iso) next to the program and run it: it copies what it needs once.
On Android it asks for the disc image the first time. Your saves and settings carry over from earlier versions.

## The European disc

Crash Bash (Europe), SCES-02834, plays as well as the USA disc, with its own art and logos. The game itself is the same: the European
version's changes are in its words, pictures and speech, so everything plays alike on either disc.

## Five languages

With the European disc the game can be in English, French, German, Italian or Spanish: its text, the speech, the word pictures
(PAUSED, RULES, LOADING and the countdown) and the hero select. Pick it on the main menu's Options page, as in the European game, or
on the Game page under Settings in the menu the game opens with; in RecompLauncher it's a launch option. It starts in English. The
menus' panels grow to fit the longer words of some languages, so nothing runs over their borders. What the European game itself
left in English stays so: the names of the games and arenas, the credits and the warp rooms' challenge lines.

The language is your own and changes nothing in the game, so players in different languages can play online together.
## Saves from a memory card

The DATA page, under Settings in the menu the game opens with, has IMPORT FROM A CARD and EXPORT TO A CARD. Import takes an
emulator's PS1 memory card (RetroArch's .srm, or a .mcd or .mcr) and brings its Crash Bash saves into the game's save slots, from the
USA game or the European one; the saves it replaces are copied to a `before-import` folder first. Export puts your saves on a card,
for the USA game or the European one (it asks which), onto a card you already have, keeping its other games' saves, or a new one.
Both were tried with the real European game in RetroArch: it loads a card the port exported, and a save it made imports exactly.

The DATA page is tidier too, with one row for each folder and a line between them and the memory card.

## Unlimited frame rate

FRAME RATE has UNLIMITED after 30, 60 and 120. With VSYNC on it draws as many pictures as your screen shows (144 on a 144 Hz screen,
240 on a 240 Hz one), and with VSYNC off as many as the PC can, up to 500 a second. The game plays exactly the same at any frame rate.

## Fixes

- A crash in Manic Panic (in 1.5.2, a player's report): a check for a bad pointer could be fooled by one near the top of memory.
- Hero packs read every texture of a model, not just the first 8, and models saved in the specular-glossiness form.

## Online

Everyone in an online game needs this same version: 1.6.0 and 1.5.2 can't play together, and the game says so if they try. Everyone
also needs the same disc's data, USA or European, as their data differs; the game says so too. With the European disc, players can
each have their own language.

## How it's been tested

On each of the three, the release build plays every game mode, and Bobby loads and plays from his hero pack. On Windows and Linux it
also goes through the launcher's menus and its CONTROLS page. On Windows the European disc plays every mode and online, and a game
played in English, French and German comes out the same, step by step.

No Mac version. The Japanese version's data isn't supported.

## Licence

The port's own code is MIT. Crash Bash's code and data belong to their respective owners, and nothing here grants any right to the
game. See `LICENSE.txt` in the Windows and Linux downloads, or the repository: it includes SDL3's, zlib's, miniupnpc's, libnatpmp's,
Kenney's, Recomp Achievements', rcheevos', cJSON's and cgltf's licences, and the hero tool's Dear ImGui and Fredoka font licences.
