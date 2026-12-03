// sandpile - pour sand on one spot and watch it spill into a pattern
//
// every spot that gets 4 grains tips over and gives one grain to each side.
// keep pouring and the pile spreads out into a weird fractal mandala.
//
// build:  g++ -O2 -o sandpile sandpile.cpp
// run:    ./sandpile 5000
//         ./sandpile 200000 pile.ppm   (saves a picture instead)

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char** argv) {
    long grains = argc > 1 ? std::atol(argv[1]) : 5000;
    if (grains < 1) {
        std::printf("give it a number of grains, like ./sandpile 5000\n");
        return 1;
    }

    // the pile ends up roughly round, this is big enough to hold it
    int size = (int)(std::sqrt((double)grains) * 0.9) + 21;
    if (size % 2 == 0) size++;
    std::vector<long> pile(size * size, 0);
    int mid = size / 2;
    pile[mid * size + mid] = grains;

    // keep tipping over anything with 4 or more until it all settles
    long tips = 0;
    bool moving = true;
    while (moving) {
        moving = false;
        for (int y = 1; y < size - 1; y++) {
            for (int x = 1; x < size - 1; x++) {
                long& here = pile[y * size + x];
                if (here < 4) continue;
                long give = here / 4;
                here %= 4;
                pile[(y - 1) * size + x] += give;
                pile[(y + 1) * size + x] += give;
                pile[y * size + x - 1] += give;
                pile[y * size + x + 1] += give;
                tips += give;
                moving = true;
            }
        }
    }

    // find where the sand actually is so we don't print a bunch of empty space
    int top = size, bottom = 0, left = size, right = 0;
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
            if (pile[y * size + x] > 0) {
                if (y < top) top = y;
                if (y > bottom) bottom = y;
                if (x < left) left = x;
                if (x > right) right = x;
            }

    int w = right - left + 1, h = bottom - top + 1;

    if (argc > 2) {
        // save a picture instead. ppm is the simplest image format there is,
        // most image viewers open it (or convert it to png online)
        const unsigned char colors[4][3] = {
            {20, 18, 40},     // 0 grains - night blue
            {40, 160, 150},   // 1 - teal
            {240, 190, 70},   // 2 - gold
            {230, 90, 80},    // 3 - coral
        };
        int zoom = w < 300 ? 4 : (w < 800 ? 2 : 1);  // small piles get blown up so you can see them
        FILE* out = std::fopen(argv[2], "wb");
        if (!out) {
            std::printf("couldn't open %s for writing\n", argv[2]);
            return 1;
        }
        std::fprintf(out, "P6\n%d %d\n255\n", w * zoom, h * zoom);
        for (int y = top; y <= bottom; y++)
            for (int zy = 0; zy < zoom; zy++)
                for (int x = left; x <= right; x++)
                    for (int zx = 0; zx < zoom; zx++)
                        std::fwrite(colors[std::min(pile[y * size + x], 3L)], 1, 3, out);
        std::fclose(out);
        std::printf("saved %s (%dx%d)\n", argv[2], w * zoom, h * zoom);
    } else {
        const char* look = " .o#";  // 0, 1, 2, 3 grains
        for (int y = top; y <= bottom; y++) {
            for (int x = left; x <= right; x++)
                std::putchar(look[std::min(pile[y * size + x], 3L)]);
            std::putchar('\n');
        }
    }
    std::printf("%ld grains, tipped over %ld times\n", grains, tips);
    return 0;
}
