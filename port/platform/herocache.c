/* Made hero packs kept on disk (docs/HERO_PACKS.md, The cache): a hero's models of every kind, as its make made them, in a file of its
 * own in the data folder's herocache/, so the next start reads them instead of making them again (a make is most of a pack's start).
 * A file's name is its key, a hash of all a make reads: the pack's files (mods_hero_hash), the game's own archive (its table, the
 * disc's: heroes are made before any mod's files go in, mods_apply_files) and the program (its version and commit). A build from a
 * commit with changes not in it ("+"), or none, can't say what made a file, so it keeps none, unless CRASHBASH_HERO_CACHE is set (for
 * testing the cache itself). Each file has a checksum, and one that's wrong is made again. Files of another build go as one starts.
 *
 * A file: "CBHC", its key (8 bytes), its kinds (4), each kind's texture and model sizes (4 and 4; 0 and 0 for a kind it hasn't), each
 * kind's texture and model bytes, then the checksum of all before it (8; sum(), in pieces as they're read and written). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include "folders.h"
#include "herocache.h"

#define MAGIC "CBHC"
#define FORMAT 1 /* the file's layout, and what a make makes: one more for a change to either that the commit wouldn't show */
#define MOST_KINDS 32

const void *archive_original_table(int *bytes);

static uint64_t fnv64(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    size_t i;

    for (i = 0; i < n; i++) {
        h = (h ^ b[i]) * 0x100000001B3ULL;
    }
    return h;
}

/* A checksum a word at a time (a byte at a time was most of a load's time), the last few bytes a byte at a time */
static uint64_t sum(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    size_t i;

    for (i = 0; i + 8 <= n; i += 8) {
        uint64_t w;

        memcpy(&w, b + i, 8);
        h = (h ^ w) * 0x100000001B3ULL;
        h ^= h >> 29;
    }
    return fnv64(h, b + i, n - i);
}

static int on(void) {
    const char *commit = BASH_COMMIT, *forced = SDL_getenv("CRASHBASH_HERO_CACHE");

    if (forced != NULL && forced[0] != '\0') {
        return forced[0] != '0';
    }
    return strcmp(commit, "unknown") != 0 && strchr(commit, '+') == NULL;
}

/* The program's part of every key, and its files' names' start */
static const char *build(void) {
    static char b[64];

    SDL_snprintf(b, sizeof(b), "%s-%s-%d", BASH_VERSION, BASH_COMMIT, FORMAT);
    return b;
}

static void folder_of(char *out, size_t size) {
    SDL_snprintf(out, size, "%sherocache", folders_path(FOLDER_DATA));
}

static void path_of(uint64_t key, char *out, size_t size) {
    char folder[1100];

    folder_of(folder, sizeof(folder));
    SDL_snprintf(out, size, "%s/%s-%016llx.bin", folder, build(), (unsigned long long)key);
}

uint64_t herocache_key(uint64_t pack) {
    static uint64_t game;
    uint64_t k;

    if (pack == 0 || !on()) {
        return 0;
    }
    if (game == 0) {
        int bytes = 0;
        const void *table = archive_original_table(&bytes);

        game = fnv64(0xCBF29CE484222325ULL, build(), strlen(build()) + 1);
        game = table != NULL ? fnv64(game, table, (size_t)bytes) : 0;
        herocache_prune();
    }
    if (game == 0) {
        return 0;
    }
    k = fnv64(game, &pack, sizeof(pack));
    return k != 0 ? k : 1;
}

int herocache_load(uint64_t key, int kinds, uint8_t **tex, int *tex_size, uint8_t **mdl, int *mdl_size) {
    char path[1200];
    uint8_t head[16 + MOST_KINDS * 8];
    size_t hsize = 16 + (size_t)kinds * 8;
    uint64_t h = 0xCBF29CE484222325ULL, said = 0;
    SDL_IOStream *io;
    int k, ok;

    if (key == 0 || kinds <= 0 || kinds > MOST_KINDS) {
        return 0;
    }
    path_of(key, path, sizeof(path));
    if ((io = SDL_IOFromFile(path, "rb")) == NULL) {
        return 0;
    }
    ok = SDL_ReadIO(io, head, hsize) == hsize && memcmp(head, MAGIC, 4) == 0 && memcmp(head + 4, &key, 8) == 0
         && memcmp(head + 12, &kinds, 4) == 0;
    h = sum(h, head, hsize);
    for (k = 0; k < kinds; k++) {
        tex[k] = mdl[k] = NULL;
    }
    /* each kind's bytes straight into their own (no copy of the whole file) */
    for (k = 0; ok && k < kinds; k++) {
        int32_t sizes[2];

        memcpy(sizes, head + 16 + (size_t)k * 8, 8);
        tex_size[k] = sizes[0];
        mdl_size[k] = sizes[1];
        if (sizes[0] < 0 || sizes[1] < 0 || (sizes[0] == 0) != (sizes[1] == 0)) {
            ok = 0;
            break;
        }
        if (sizes[1] == 0) {
            continue;
        }
        tex[k] = malloc((size_t)sizes[0]);
        mdl[k] = malloc((size_t)sizes[1]);
        ok = tex[k] != NULL && mdl[k] != NULL && SDL_ReadIO(io, tex[k], (size_t)sizes[0]) == (size_t)sizes[0]
             && SDL_ReadIO(io, mdl[k], (size_t)sizes[1]) == (size_t)sizes[1];
        if (ok) {
            h = sum(sum(h, tex[k], (size_t)sizes[0]), mdl[k], (size_t)sizes[1]);
        }
    }
    {
        uint8_t extra;

        ok = ok && SDL_ReadIO(io, &said, 8) == 8 && said == h && SDL_ReadIO(io, &extra, 1) == 0;
    }
    SDL_CloseIO(io);
    if (!ok) {
        for (k = 0; k < kinds; k++) {
            free(tex[k]);
            free(mdl[k]);
            tex[k] = mdl[k] = NULL;
            tex_size[k] = mdl_size[k] = 0;
        }
    }
    return ok;
}

void herocache_save(uint64_t key, int kinds, uint8_t *const *tex, const int *tex_size, uint8_t *const *mdl, const int *mdl_size) {
    char folder[1100], path[1200], temp[1210];
    uint8_t head[16 + MOST_KINDS * 8];
    size_t hsize = 16 + (size_t)kinds * 8;
    uint64_t h = 0xCBF29CE484222325ULL;
    SDL_IOStream *io;
    int k, ok;

    if (key == 0 || kinds <= 0 || kinds > MOST_KINDS) {
        return;
    }
    memcpy(head, MAGIC, 4);
    memcpy(head + 4, &key, 8);
    memcpy(head + 12, &kinds, 4);
    for (k = 0; k < kinds; k++) {
        int32_t sizes[2] = { mdl[k] != NULL ? tex_size[k] : 0, mdl[k] != NULL ? mdl_size[k] : 0 };

        memcpy(head + 16 + (size_t)k * 8, sizes, 8);
    }
    folder_of(folder, sizeof(folder));
    SDL_CreateDirectory(folder);
    path_of(key, path, sizeof(path));
    SDL_snprintf(temp, sizeof(temp), "%s.new", path);
    /* to a new file, then over the old one: a start stopped halfway leaves none, not half */
    if ((io = SDL_IOFromFile(temp, "wb")) == NULL) {
        return;
    }
    ok = SDL_WriteIO(io, head, hsize) == hsize;
    h = sum(h, head, hsize);
    for (k = 0; ok && k < kinds; k++) {
        if (mdl[k] == NULL) {
            continue;
        }
        ok = SDL_WriteIO(io, tex[k], (size_t)tex_size[k]) == (size_t)tex_size[k]
             && SDL_WriteIO(io, mdl[k], (size_t)mdl_size[k]) == (size_t)mdl_size[k];
        h = sum(sum(h, tex[k], (size_t)tex_size[k]), mdl[k], (size_t)mdl_size[k]);
    }
    ok = ok && SDL_WriteIO(io, &h, 8) == 8;
    ok = SDL_CloseIO(io) && ok;
    if (!ok || !SDL_RenamePath(temp, path)) {
        SDL_RemovePath(temp);
    }
}

/* the other builds' files */
static SDL_EnumerationResult SDLCALL prune_one(void *data, const char *dir, const char *name) {
    char path[1200];
    size_t n = strlen(build());

    (void)data;
    if (strncmp(name, build(), n) != 0 || name[n] != '-') {
        SDL_snprintf(path, sizeof(path), "%s%s", dir, name);
        SDL_RemovePath(path);
    }
    return SDL_ENUM_CONTINUE;
}

void herocache_prune(void) {
    char folder[1100];

    if (!on()) {
        return;
    }
    folder_of(folder, sizeof(folder));
    SDL_EnumerateDirectory(folder, prune_one, NULL);
}
