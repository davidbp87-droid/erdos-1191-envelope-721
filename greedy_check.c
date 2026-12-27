/* Independent check of the greedy (Mian-Chowla / Sidon) ruler against the
 * critical envelope b_k <= k^2 * log2(2k), added 2026-12-27 after EPAD
 * review 4meh2k corrected the first envelope exit from k=681 to k=680.
 *
 * Greedy definition (as in README): b_0 = 0; b_k is the smallest integer
 * > b_{k-1} such that all pairwise differences b_j - b_i (i<j<=k) are
 * distinct (equivalently all sums b_i + b_j, i<=j, are distinct).
 *
 * Implementation: forbidden[y] is maintained exactly. When x=b_k is added,
 * a future candidate y is forbidden iff y - b_i equals an existing
 * difference for some i. The new forbidden values are therefore
 *   (b_i + d) for i<=k and d a new difference x - b_j (j<k), and
 *   (x + d)   for d an old difference.
 * Both families are marked; omitting either gives a wrong sequence
 * (the prefix control below catches that: 0,1,3,7,12,20,30, not 0,1,2,...).
 * A final explicit pass re-checks that all pairwise differences of the
 * computed prefix are distinct.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define KMAX 682
#define MAXV 8000000

static unsigned char forbidden[MAXV];
static unsigned char diffseen[MAXV];
static int b[KMAX + 1];
static int diffs[(KMAX + 1) * KMAX / 2];

int main(void) {
    int ndiffs = 0;
    b[0] = 0;
    forbidden[0] = 1;
    for (int k = 1; k <= KMAX; k++) {
        int x = b[k - 1] + 1;
        while (x < MAXV && forbidden[x]) x++;
        if (x >= MAXV) { fprintf(stderr, "MAXV exceeded at k=%d\n", k); return 1; }
        /* mark b_i + newdiff_j for i<=k, j<k */
        for (int j = 0; j < k; j++) {
            int d = x - b[j];
            for (int i = 0; i < k; i++) {
                long y = (long)b[i] + d;
                if (y < MAXV) forbidden[y] = 1;
            }
            long y = (long)x + d;
            if (y < MAXV) forbidden[y] = 1;
        }
        /* mark x + old differences */
        for (int t = 0; t < ndiffs; t++) {
            long y = (long)x + diffs[t];
            if (y < MAXV) forbidden[y] = 1;
        }
        for (int j = 0; j < k; j++) diffs[ndiffs++] = x - b[j];
        b[k] = x;
        forbidden[x] = 1;
    }

    /* prefix control (greedy Sidon from 0) */
    static const int prefix[] = {0, 1, 3, 7, 12, 20, 30, 44, 65, 80};
    for (int i = 0; i < 10; i++)
        if (b[i] != prefix[i]) {
            fprintf(stderr, "prefix mismatch b[%d]=%d expected %d\n", i, b[i], prefix[i]);
            return 1;
        }

    /* explicit distinct-difference re-check */
    long nd = 0;
    for (int i = 0; i <= KMAX; i++)
        for (int j = i + 1; j <= KMAX; j++) {
            int d = b[j] - b[i];
            if (diffseen[d]) { fprintf(stderr, "duplicate difference %d\n", d); return 1; }
            diffseen[d] = 1; nd++;
        }

    int first_exit = -1;
    for (int k = 1; k <= KMAX; k++) {
        long double env = (long double)k * k * log2l(2.0L * k);
        if ((long double)b[k] > env) { first_exit = k; break; }
    }
    for (int k = 675; k <= KMAX; k++) {
        long double env = (long double)k * k * log2l(2.0L * k);
        printf("k=%d b_k=%d env=%.3Lf b_k-env=%.3Lf %s\n",
               k, b[k], env, (long double)b[k] - env,
               (long double)b[k] > env ? "OUTSIDE" : "inside");
    }
    printf("marks=%d diffs=%ld first_exit=%d b_679=%d b_680=%d b_681=%d\n",
           KMAX + 1, nd, first_exit, b[679], b[680], b[681]);
    /* slacks at k=679 (inside, ~415) and k=680 (outside, ~5998) are far
       above long-double rounding, so the exit index is not borderline. */
    if (first_exit != 680 || b[679] != 4797762 || b[680] != 4819300) {
        fprintf(stderr, "FAIL: expected first exit k=680, b_679=4797762, b_680=4819300\n");
        return 1;
    }
    printf("GREEDY CHECK OK: greedy ruler first leaves envelope at k=680 (not 681)\n");
    return 0;
}
