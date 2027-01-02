
#include <bp_utils.h>
#include <bp_aviary.h>

// Copies the parameter ROM into RAM once, at boot. The ROM is slow and needs
//   M mode, so bp_param_get reads the copy. Without a ROM, the copy stays zero

#define PARAM_SENTINEL_VALUE 0x4c415354 // "LAST"

static uint32_t bp_param_rom[PARAM_ROM_WORDS];

uint32_t bp_param_get(char *addr) {
  uintptr_t word = ((uintptr_t)addr - PARAM_ROM_BASE_ADDR) / 4;
  return (word < PARAM_ROM_WORDS) ? bp_param_rom[word] : 0;
}

// The boot hart runs this in M mode, before main and before the other harts
//   start, and before constructors without a priority
__attribute__((constructor(101)))
static void bp_param_rom_read(void) {
  volatile uint32_t *rom = (volatile uint32_t *)PARAM_ROM_BASE_ADDR;
  // 0 or -1 where there's no ROM; anything else is a ROM with another layout
  if (rom[PARAM_ROM_WORDS-1] != PARAM_SENTINEL_VALUE) return;
  for (int i = 0; i < PARAM_ROM_WORDS; i++) bp_param_rom[i] = rom[i];
}
