
#include <bp_utils.h>
#include <bp_aviary.h>
#include <bp_l2_cache.h>

// libperch_tethered.a, which --specs=perch_tethered.specs links, is for
//   BlackParrot's tethered testbench, whose host has the parameter ROM. This
//   reads the ROM once, at boot, into what the rest of libperch uses. Programs
//   without it don't touch the ROM, which other systems may not have

#define PARAM_SENTINEL_VALUE 0x4c415354 // "LAST"

// The boot hart runs this in M mode, before main and before the other harts start
__attribute__((constructor))
static void bp_param_rom_read(void) {
  // -1 where nothing answers; anything else is a ROM with another layout
  uint32_t sentinel = bp_param_get(PARAM_SENTINEL);
  if (sentinel != PARAM_SENTINEL_VALUE) {
    bp_print_string("libperch: no parameter ROM (sentinel ");
    bp_hprint_uint64(sentinel);
    bp_print_string("), so the L2 ops assume one CCE, slice, bank, set and way\n");
    return;
  }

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
