/*
 * match_random.c
 *
 * Asks the user how many attempts to make, picks a random target in
 * [0, 137000], then makes up to that many random guesses in the same
 * inclusive range, stopping early if one matches. Afterwards it reports the
 * statistical probability of a match for that number of attempts.
 *
 * Math: each guess matches with probability p = 1 / 137001, independently.
 *   P(at least one match in N tries) = 1 - (1 - p)^N
 * computed as -expm1(N * log1p(-p)) so it stays accurate even when the
 * result is tiny (e.g. N = 5) or extremely close to 1 (huge N).
 *
 * Design notes:
 *  - PCG32 instead of rand(): rand() may only give 15 bits (RAND_MAX = 32767
 *    on some platforms), which cannot cover 137001 values.
 *  - Lemire's unbiased bounded-random method: no modulo bias, and the
 *    division is only needed on the rare rejection path.
 *  - The target is fixed once; only the guess is regenerated each iteration
 *    (statistically identical to regenerating both, but less work).
 *
 * Build: gcc -O2 -Wall -Wextra -std=c99 match_random.c -o match_random -lm
 */

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RANGE_MAX 137000u
#define RANGE_SIZE (RANGE_MAX + 1u) /* inclusive: 0..137000 -> 137001 values */

/* ---------- PCG32 generator ---------- */

typedef struct
{
    uint64_t state;
    uint64_t inc;
} pcg32_t;

static inline uint32_t pcg32_next(pcg32_t *rng)
{
    uint64_t old = rng->state;
    rng->state = old * 6364136223846793005ULL + rng->inc;
    uint32_t xorshifted = (uint32_t)(((old >> 18u) ^ old) >> 27u);
    uint32_t rot = (uint32_t)(old >> 59u);
    return (xorshifted >> rot) | (xorshifted << ((32u - rot) & 31u));
}

static void pcg32_seed(pcg32_t *rng, uint64_t initstate, uint64_t initseq)
{
    rng->state = 0u;
    rng->inc = (initseq << 1u) | 1u;
    pcg32_next(rng);
    rng->state += initstate;
    pcg32_next(rng);
}

/* SplitMix64: scrambles weak seed inputs (time, clock, address) into good bits */
static uint64_t splitmix64(uint64_t x)
{
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}

/* ---------- Unbiased random integer in [0, RANGE_SIZE) ---------- */

static inline uint32_t random_in_range(pcg32_t *rng, uint32_t threshold)
{
    uint64_t m = (uint64_t)pcg32_next(rng) * RANGE_SIZE;
    uint32_t low = (uint32_t)m;

    while (low < threshold)
    { /* rare rejection to remove bias */
        m = (uint64_t)pcg32_next(rng) * RANGE_SIZE;
        low = (uint32_t)m;
    }
    return (uint32_t)(m >> 32);
}

/* ---------- Input ---------- */

/* Reads a positive whole number from stdin. Returns 1 on success, 0 on EOF. */
static int read_attempts(uint64_t *out)
{
    char buf[64];

    for (;;)
    {
        printf("How many attempts do you want to try? ");
        fflush(stdout);

        if (fgets(buf, sizeof buf, stdin) == NULL)
            return 0; /* EOF / read error */

        if (strchr(buf, '\n') == NULL && !feof(stdin))
        {
            int c; /* line too long: discard rest */
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
            puts("Invalid input: please enter a positive whole number.");
            continue;
        }

        const char *s = buf;
        while (isspace((unsigned char)*s))
            s++;

        /* Must start with a digit (also rejects '-' and '+') */
        if (!isdigit((unsigned char)*s))
        {
            puts("Invalid input: please enter a positive whole number.");
            continue;
        }

        char *end;
        errno = 0;
        unsigned long long v = strtoull(s, &end, 10);

        if (errno == ERANGE || v > UINT64_MAX)
        {
            puts("That number is too large.");
            continue;
        }
        while (isspace((unsigned char)*end))
            end++;
        if (*end != '\0')
        {
            puts("Invalid input: please enter a positive whole number.");
            continue;
        }
        if (v == 0)
        {
            puts("Please enter at least 1 attempt.");
            continue;
        }

        *out = (uint64_t)v;
        return 1;
    }
}

/* Attempts needed to reach a given confidence of at least one match */
static unsigned long long attempts_for_confidence(double conf, double log_q)
{
    return (unsigned long long)ceil(log1p(-conf) / log_q);
}

int main(void)
{
    uint64_t n;
    if (!read_attempts(&n))
    {
        fputs("\nNo input received.\n", stderr);
        return 1;
    }

    /* Seed from several independent sources */
    uint64_t seed1 = splitmix64((uint64_t)time(NULL));
    uint64_t seed2 = splitmix64((uint64_t)clock() ^ (uint64_t)(uintptr_t)&seed1);

    pcg32_t rng;
    pcg32_seed(&rng, seed1, seed2);

    /* Rejection threshold, computed once: (2^32 mod RANGE_SIZE) */
    const uint32_t threshold = (uint32_t)(-RANGE_SIZE) % RANGE_SIZE;

    /* ---- Simulation ---- */
    const uint32_t target = random_in_range(&rng, threshold);
    uint64_t attempt = 0;
    uint32_t guess = 0;
    int matched = 0;

    clock_t start = clock();

    while (attempt < n)
    {
        guess = random_in_range(&rng, threshold);
        attempt++;
        if (guess == target)
        {
            matched = 1;
            break;
        }
    }

    double elapsed = (double)(clock() - start) / (double)CLOCKS_PER_SEC;

    printf("\n=== Result ===\n");
    printf("Target number : %u\n", (unsigned)target);
    if (matched)
        printf("Outcome       : MATCH on attempt %llu (guess = %u)\n",
               (unsigned long long)attempt, (unsigned)guess);
    else
        printf("Outcome       : NO MATCH in %llu attempts (last guess = %u)\n",
               (unsigned long long)attempt, (unsigned)guess);
    printf("Time elapsed  : %.6f seconds\n", elapsed);

    /* ---- Statistics ---- */
    const double p = 1.0 / (double)RANGE_SIZE; /* chance of one guess matching */
    const double log_q = log1p(-p);            /* ln(1 - p) */
    const double ln_none = (double)n * log_q;  /* ln of P(no match in n tries) */
    const double p_none = exp(ln_none);        /* P(no match) */
    const double p_any = -expm1(ln_none);      /* P(at least one match) */

    printf("\n=== Statistics for %llu attempt(s) ===\n", (unsigned long long)n);
    printf("Possible values            : %u (0 to %u)\n", RANGE_SIZE, RANGE_MAX);
    printf("Chance per single attempt  : 1 in %u  (%.6e)\n", RANGE_SIZE, p);
    printf("P(at least one match)      : %.6e  =  %.6g%%\n", p_any, p_any * 100.0);
    printf("P(no match at all)         : %.6e  =  %.6g%%\n", p_none, p_none * 100.0);
    if (p_any > 0.0)
        printf("Odds of matching           : about 1 in %.2f\n", 1.0 / p_any);

    printf("\nAverage attempts until a match : %u\n", RANGE_SIZE);
    printf("Attempts for 50%% chance        : %llu\n", attempts_for_confidence(0.50, log_q));
    printf("Attempts for 90%% chance        : %llu\n", attempts_for_confidence(0.90, log_q));
    printf("Attempts for 99%% chance        : %llu\n", attempts_for_confidence(0.99, log_q));

    printf("\nNote: the probability above describes the long-run chance for %llu\n"
           "attempt(s); a single run can still match or miss by luck.\n",
           (unsigned long long)n);

    return 0;
}