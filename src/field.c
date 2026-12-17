#include <gb/cgb.h>
#include <gb/metasprites.h>
#include "field.h"
#include "cars/scarlet.h"
#include "cars/cobalt.h"
#include "cars/sunburst.h"
#include "cars/mint.h"

/* Four banked sprite sheets. Direction 0 faces north, 4 east, 8 south. */
#define DRIVER(n) \
static uint8_t n##_first_tile, n##_first_palette; \
void load_##n(uint16_t first_tile, uint16_t first_palette) NONBANKED { \
    uint8_t saved = CURRENT_BANK; SWITCH_ROM(BANK(n)); \
    if (first_tile <= 256u - n##_TILE_COUNT && first_palette <= 7) { \
        n##_first_tile = first_tile; n##_first_palette = first_palette; \
        set_sprite_palette(first_palette, n##_PALETTE_COUNT, n##_palettes); \
        set_sprite_data(first_tile, n##_TILE_COUNT, n##_tiles); SPRITES_8x16; \
    } SWITCH_ROM(saved); \
} \
void show_##n(uint16_t frame, uint8_t first, uint8_t x, uint8_t y) NONBANKED { \
    uint8_t saved = CURRENT_BANK; SWITCH_ROM(BANK(n)); \
    if (first <= 38) hide_sprites_range(first + move_metasprite_ex(n##_metasprites[frame & 15], n##_first_tile, n##_first_palette, first, x, y), first + 2); \
    SWITCH_ROM(saved); \
}
DRIVER(scarlet)
DRIVER(cobalt)
DRIVER(sunburst)
DRIVER(mint)

#define BLUE_BASE scarlet_TILE_COUNT
#define GOLD_BASE (BLUE_BASE+cobalt_TILE_COUNT)
#define GREEN_BASE (GOLD_BASE+sunburst_TILE_COUNT)
#if GREEN_BASE + mint_TILE_COUNT > 128
#error Car patterns would overlap background data
#endif
void load_field(void) {
    load_scarlet(0,0);
    load_cobalt(BLUE_BASE,1);
    load_sunburst(GOLD_BASE,2);
    load_mint(GREEN_BASE,3);
}
