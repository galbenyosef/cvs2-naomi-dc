/*
 * dc_team.c  The characters each side's team fights with, from the game's works, for the disc's read-ahead of their
 * data (dc_gd.c, through dc_program's team)
 * Written for this port.
 */

#include "work.h"

/* side's member at its place in the order plus after (0 the one fighting, or about to): its character, or -1 */
int dc_team_member(int side, int after) {
    const PLAYER_WORK* w;
    int at, m;
    if (side < 0 || side > 1 || after < 0) {
        return -1;
    }
    w = &player_work[side];
    at = w->team_no + after;
    if (w->team_no < 0 || at >= w->team_cnt || at >= 4) {
        return -1;
    }
    m = w->team_order[at];
    if (m < 0 || m >= 4 || w->team_pl_type[m] < 0 || w->team_pl_type[m] >= PL_MAX) {
        return -1;
    }
    return w->team_pl_type[m];
}
