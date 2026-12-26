#ifndef OPERA_LR_DISCS_H_INCLUDED
#define OPERA_LR_DISCS_H_INCLUDED

#include "boolean.h"

/*
 * The paths of the game's discs. A game of several is a playlist (.m3u)
 * that names one a line; any other file is a game of one. No disc is
 * opened here: one the playlist names may be missing until it goes in
 * the drive.
 */

/* Reads the list anew; false when it names no disc. */
bool        opera_lr_discs_read(const char *path_);
void        opera_lr_discs_clear(void);

unsigned    opera_lr_discs_count(void);
/* NULL past the last disc, or for one added and never given a path. */
const char *opera_lr_discs_path(unsigned index_);

bool        opera_lr_discs_add(void);
bool        opera_lr_discs_replace(unsigned    index_,
                                   const char *path_);
bool        opera_lr_discs_remove(unsigned index_);

#endif
