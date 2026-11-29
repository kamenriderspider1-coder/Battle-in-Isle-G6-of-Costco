#include <switch.h>
#include <stdio.h>

#define MAP_W 24
#define MAP_H 12

/* Small placeholder map for the early console prototype. */
static const char *base_map[MAP_H] = {
    "########################",
    "#....R............S....#",
    "#....R....P......S.....#",
    "#....R....P......S.....#",
    "#....R....P......S.....#",
    "#....R....P......S.....#",
    "#....R....P......S.....#",
    "#....R...........S.....#",
    "#..........B.......... #",
    "#..........B.......... #",
    "#....................  #",
    "########################"
};

static int px = 3, py = 2, tick = 0, driving = 0;
static char msg[96] = "Welcome to NorthVegasRoam!";

static void draw(void) {
    consoleClear();
    printf("NorthVegasRoam | Switch 1 Prototype\n");
    printf("D-pad: move  A: walk/drive  X: interact  +: quit\n");
    printf("Mode: %s | Time: %02d:%02d\n\n",
           driving ? "Driving" : "Walking", 8 + (tick / 60) % 12, tick % 60);

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x == px && y == py) putchar('@');
            else putchar(base_map[y][x]);
        }
        putchar('\n');
    }

    printf("\nLegend: # border  R road  P park  S shops  B business\n");
    printf("%s\n", msg);
    consoleUpdate(NULL);
}

int main(void) {
    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);

    PadState pad;
    padInitializeDefault(&pad);

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);

        if (k & HidNpadButton_Plus) break;
        if (k & HidNpadButton_A) {
            driving = !driving;
            snprintf(msg, sizeof(msg), "%s mode selected.", driving ? "Driving" : "Walking");
        }
        if (k & HidNpadButton_X)
            snprintf(msg, sizeof(msg), "Interact: nearby businesses (prototype).");
        if (k & HidNpadButton_B)
            snprintf(msg, sizeof(msg), "North Las Vegas neighborhood prototype.");

        int nx = px, ny = py;
        if (k & HidNpadButton_Up) ny--;
        if (k & HidNpadButton_Down) ny++;
        if (k & HidNpadButton_Left) nx--;
        if (k & HidNpadButton_Right) nx++;

        if (nx >= 1 && nx < MAP_W - 1 && ny >= 1 && ny < MAP_H - 1 &&
            base_map[ny][nx] && base_map[ny][nx] != '#') {
            px = nx;
            py = ny;
        }

        if (k & (HidNpadButton_Up | HidNpadButton_Down |
                  HidNpadButton_Left | HidNpadButton_Right)) tick++;
        draw();
    }

    consoleExit(NULL);
    return 0;
}
