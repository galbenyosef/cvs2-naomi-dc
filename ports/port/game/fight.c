/*
 * fight.c  The fight's state copied from the running program's works, for the OSC output (port/sdl/osc.c).
 * Built into each game program with its own headers, so the Dreamcast's larger PLAYER_WORK is read right.
 * Written for this port.
 */

#include "naomi_host.h"
#include "work.h"

void host_fight(HOST_FIGHT* f) {
    int i;
    for (i = 0; i < 2; i++) {
        const PLAYER_WORK* w = &pl_work[i];
        HOST_FIGHTER* p = &f->pl[i];
        p->vitality = w->vitality;
        p->vital_max = w->vital_max;
        p->gauge = w->gauge;
        p->be_flag = w->be_flag;
        p->pl_type = w->pl_type;
        p->groove_no = w->groove_no;
        p->groove_type = w->groove_type;
        p->cpu_flag = w->cpu_flag;
        p->round_win_cnt = w->round_win_cnt;
        p->guard_point = w->guard_point;
        p->stun_point = w->stun_point;
        p->stun_max = w->stun_max;
        p->ko_flag = w->ko_flag;
        p->max_timer = w->max_timer;
        p->orig_combo_timer = w->orig_combo_timer;
    }
    f->round_time = sys_work.round_time;
    f->round_no = sys_work.round_no;
    f->round_over = sys_work.round_over;
    f->time_over = sys_work.time_over;
    f->winner = sys_work.winner;
    f->round_result = sys_work.round_result;
    f->battle_type = sys_work.battle_type;
}
