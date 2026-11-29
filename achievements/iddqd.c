/*
 * iddqd.c -- degreelessness mode for your terminal.
 *
 * Build:  gcc -Wall -Wextra -o iddqd iddqd.c
 * Run:    ./iddqd            (god mode)
 *         ./iddqd idkfa      (very happy ammo added)
 *
 * Tested on: a laptop. Should also run on a fridge, a calculator, a
 * smart thermostat and, eventually, a potato. That is the rule.
 *
 * Wolfenstein 3D note: there are no Nazis in this file, only one very
 * stubborn segfault, and we already shot it with the chaingun.
 */

#include <stdio.h>
#include <string.h>

#define HEALTH_GOD 100 /* the marine's face is now golden-eyed */
#define AMMO_MAX   200 /* doubled by the backpack you found on E1M1 */

struct marine {
    const char *name;
    int health;
    int armor;
    int ammo;
    int keys; /* bitmask: 1 = blue, 2 = yellow, 4 = red */
};

static void status_bar(const struct marine *m)
{
    printf("[ %-8s | HEALTH %3d%% | ARMOR %3d%% | AMMO %3d | KEYS %s%s%s ]\n",
           m->name, m->health, m->armor, m->ammo,
           (m->keys & 1) ? "B" : "-",
           (m->keys & 2) ? "Y" : "-",
           (m->keys & 4) ? "R" : "-");
}

static void cheat(struct marine *m, const char *code)
{
    if (strcmp(code, "iddqd") == 0) {
        m->health = HEALTH_GOD;
        puts("Degreelessness Mode On. Bugs can no longer hurt you.");
    } else if (strcmp(code, "idkfa") == 0) {
        m->armor = 200;
        m->ammo = AMMO_MAX;
        m->keys = 1 | 2 | 4;
        puts("Very Happy Ammo Added. All keys, all weapons, all tests green.");
    } else if (strcmp(code, "idclip") == 0) {
        puts("No Clipping Mode On. You walk straight through the code review.");
    } else {
        printf("'%s'? That is not a cheat. That is a typo. Rip and tear anyway.\n",
               code);
    }
}

int main(int argc, char **argv)
{
    struct marine you = { "DOOMGUY", 42, 0, 50, 0 };

    puts("=== E1M1: HANGAR ===");
    status_bar(&you);

    cheat(&you, "iddqd");
    for (int i = 1; i < argc; i++)
        cheat(&you, argv[i]);

    status_bar(&you);
    puts("Rip and tear, until it is compiled.");
    return 0;
}
