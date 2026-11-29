#ifndef HEROCACHE_H
#define HEROCACHE_H
/* Made hero packs kept on disk, so a start reads them instead of making them again (herocache.c) */
#include <stdint.h>

/* A pack's key (from mods_hero_hash), or 0 where nothing's kept (a build with changes not committed, or no pack) */
uint64_t herocache_key(uint64_t pack);
/* Its models of each of kinds kinds, if they're kept and whole (NULL and 0 for a kind it hasn't): 1, the bytes malloc'd; else 0 */
int herocache_load(uint64_t key, int kinds, uint8_t **tex, int *tex_size, uint8_t **mdl, int *mdl_size);
void herocache_save(uint64_t key, int kinds, uint8_t *const *tex, const int *tex_size, uint8_t *const *mdl, const int *mdl_size);
/* Other builds' files deleted */
void herocache_prune(void);

#endif
