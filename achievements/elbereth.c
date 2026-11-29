/*
 * elbereth.c -- a tiny dungeon of death messages and one magic number.
 *
 * Build:  gcc -Wall -Wextra -o elbereth elbereth.c
 * Run:    ./elbereth [seed]
 *
 * NetHack tip: engrave Elbereth in the dust and most bugs will flee.
 * Compiler warnings, sadly, cannot read.
 *
 * Quake III tip: if you need 1/sqrt(x) fast, there is a famous constant
 * for that. We reimplement the idea in our own (well-defined) way below.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAGIC 0x5f3759dfu /* the constant that launched a thousand blog posts */

/* One Newton step past a bit-level guess. memcpy keeps it legal C. */
static float rsqrt_ish(float x)
{
    float half = 0.5f * x, y = x;
    uint32_t i;

    memcpy(&i, &y, sizeof i);
    i = MAGIC - (i >> 1); /* the "what the...?" line, in spirit */
    memcpy(&y, &i, sizeof y);
    return y * (1.5f - half * y * y);
}

static const char *const killers[] = {
    "a newt",                      /* the newt bites! */
    "a falling rock trap",
    "quaffing from a fountain",    /* classic YASD */
    "a cockatrice corpse, wielded without gloves",
    "an off-by-one error",
    "a segfault in the Build engine",
    "a train in OpenTTD that was, for once, on time",
    "the llamas of SimCity 2000 (reticulating splines)",
};

#define NKILLERS (sizeof killers / sizeof killers[0])

int main(int argc, char **argv)
{
    unsigned seed = (argc > 1) ? (unsigned)strtoul(argv[1], NULL, 10) : 42u;
    srand(seed);

    printf("You engrave \"Elbereth\" in the dust with your fingertip.\n");
    printf("1/sqrt(4) is about %.4f (magic: 0x%08x)\n",
           (double)rsqrt_ish(4.0f), (unsigned)MAGIC);

    printf("You die... --More--\n");
    printf("Killed by %s, while helpless.\n", killers[(size_t)rand() % NKILLERS]);
    printf("YASD #%u. Do you want your possessions identified? [ynq] (n)\n", seed);
    printf("(Rogue sends its regards: REST IN PEACE, killed on level 1.)\n");
    return 0;
}
