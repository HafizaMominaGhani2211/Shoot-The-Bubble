#include "scoring.h"
#include "constants.h"

int scoring_calculate(int bubbles_removed) {
    if (bubbles_removed <= 0) return 0;
    return bubbles_removed * SCORE_PER_BUBBLE;
}
