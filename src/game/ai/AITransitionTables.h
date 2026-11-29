#ifndef WCH_AI_AI_TRANSITION_TABLES_H
#define WCH_AI_AI_TRANSITION_TABLES_H

/*
 * The AI state machine transition tables. Each row is one transition:
 * {current StateID, TransitionCondition, next StateID}. The original names of
 * most states and conditions are unknown, so the values stay numeric, as in
 * the reconstructed switches.
 *
 * Retail defines these as internal-linkage constants in a header: every
 * translation unit that includes it emits its own copy (GCC 4.2 keeps
 * unreferenced statics under -fno-toplevel-reorder), in this order.
 * LocalTransitionList takes the number of words, three per row.
 */

namespace gameloft { namespace ai {

typedef unsigned int TransitionWord;

static const TransitionWord civPassive_trans[75] = {
    0, 6, 5,
    0, 7, 5,
    0, 9, 5,
    0, 8, 5,
    0, 2, 4,
    0, 3, 4,
    0, 21, 5,
    1, 1, 1,
    1, 6, 5,
    1, 7, 5,
    1, 9, 5,
    1, 8, 5,
    1, 2, 4,
    1, 3, 4,
    1, 21, 5,
    4, 9, 5,
    4, 8, 5,
    4, 4, 5,
    4, 21, 5,
    6, 1, 8,
    8, 11, 1,
    5, 13, 1,
    5, 21, 5,
    5, 9, 5,
    9, 22, 5,
};

static const TransitionWord scriptedNpc_trans[12] = {
    1, 1, 1,
    1, 21, 1,
    8, 11, 8,
    8, 12, 8,
};

static const TransitionWord civAggressive_trans[57] = {
    0, 6, 0,
    0, 7, 0,
    0, 9, 8,
    0, 8, 6,
    0, 21, 8,
    1, 1, 1,
    1, 6, 2,
    1, 7, 2,
    1, 9, 8,
    1, 8, 6,
    1, 21, 8,
    2, 5, 1,
    6, 1, 8,
    6, 21, 6,
    8, 11, 8,
    8, 12, 8,
    8, 21, 8,
    8, 13, 1,
    9, 22, 8,
};

static const TransitionWord gangMember_trans[3] = {
    1, 1, 1,
};

static const TransitionWord cop_trans[78] = {
    0, 6, 8,
    0, 7, 8,
    0, 9, 8,
    0, 8, 8,
    0, 2, 8,
    0, 3, 8,
    0, 18, 8,
    0, 21, 8,
    1, 1, 1,
    1, 6, 8,
    1, 7, 8,
    1, 9, 8,
    1, 8, 8,
    1, 2, 8,
    1, 3, 8,
    1, 18, 8,
    1, 21, 8,
    8, 11, 1,
    8, 19, 10,
    8, 21, 8,
    8, 18, 8,
    10, 1, 2,
    10, 18, 8,
    2, 18, 8,
    2, 5, 1,
    9, 22, 8,
};

static const TransitionWord swat_trans[3] = {
    1, 1, 1,
};

static const TransitionWord civ_vehicle_trans[36] = {
    0, 3, 5,
    0, 9, 5,
    0, 7, 5,
    0, 6, 5,
    0, 10, 4,
    1, 1, 1,
    1, 3, 5,
    1, 9, 5,
    1, 7, 5,
    1, 6, 5,
    1, 10, 4,
    5, 13, 1,
};

static const TransitionWord cop_vehicle_trans[45] = {
    1, 1, 1,
    1, 21, 8,
    1, 9, 8,
    1, 7, 8,
    1, 6, 8,
    1, 10, 8,
    1, 18, 8,
    8, 19, 10,
    8, 24, 4,
    4, 25, 8,
    4, 19, 2,
    10, 18, 8,
    10, 1, 2,
    2, 18, 8,
    2, 5, 1,
};

static const TransitionWord guard_trans[42] = {
    3, 18, 8,
    3, 9, 8,
    8, 11, 1,
    8, 19, 10,
    8, 26, 2,
    10, 18, 8,
    10, 1, 2,
    10, 9, 8,
    2, 5, 1,
    2, 18, 8,
    2, 9, 8,
    1, 18, 8,
    1, 1, 3,
    1, 9, 8,
};

static const TransitionWord scripted_vehicle_trans[21] = {
    1, 1, 1,
    1, 10, 1,
    8, 1, 8,
    8, 24, 4,
    4, 25, 8,
    4, 23, 11,
    11, 16, 8,
};

} }

#endif
