#ifndef SCORING_H
#define SCORING_H

/* Given how many bubbles were just removed (either from a color
 * match, or from falling because they were disconnected), returns how
 * many points that is worth. */
int scoring_calculate(int bubbles_removed);

#endif /* SCORING_H */
