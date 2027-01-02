
#include <bp_utils.h>
#include <bp_aviary.h>
#include <bp_l2_cache.h>

// Reads the parameter ROM in tile 0's config block once, at boot, into what the
//   rest of libperch uses. Without the ROM, they keep their defaults

#define PARAM_SENTINEL_VALUE 0x4c415354 // "LAST"

// The boot hart runs this in M mode, before main and before the other harts start
__attribute__((constructor))
static void bp_param_rom_read(void) {
  // 0 or -1 where there's no ROM; anything else is a ROM with another layout
  if (bp_param_get(PARAM_SENTINEL) != PARAM_SENTINEL_VALUE) return;

  uint32_t lce_sets = bp_param_get(PARAM_ICACHE_SETS);
  if (bp_param_get(PARAM_DCACHE_SETS) > lce_sets) lce_sets = bp_param_get(PARAM_DCACHE_SETS);
  if (bp_param_get(PARAM_ACACHE_SETS) > lce_sets) lce_sets = bp_param_get(PARAM_ACACHE_SETS);

  bp_l2_params.num_cce     = bp_param_get(PARAM_NUM_CCE);
  bp_l2_params.lce_sets    = lce_sets;
  bp_l2_params.block_width = bp_param_get(PARAM_BEDROCK_BLOCK_WIDTH);
  bp_l2_params.l2_slices   = bp_param_get(PARAM_L2_SLICES);
  bp_l2_params.l2_banks    = bp_param_get(PARAM_L2_BANKS);
  bp_l2_params.l2_sets     = bp_param_get(PARAM_L2_SETS);
  bp_l2_params.l2_assoc    = bp_param_get(PARAM_L2_ASSOC);
}
