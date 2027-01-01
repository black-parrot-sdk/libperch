
#ifndef BP_L2_CACHE_H
#define BP_L2_CACHE_H

#include <stdio.h>
#include <stdint.h>

// L2 commands are accesses to device CACHE_DEV + slice of the tile (CCE) that
//   holds the L2: tile [30:24], device [23:20], bank [19:17], way [16:14],
//   index [13:6], op [5:3]
#define CACHE_DEV_BASE_ADDR 0x00400000
#define CACHE_DEV           4

// Address ops store the line address; ALOCK locks with bit 0 set, unlocks without
#define AFL_OP        0b000000
#define AFLINV_OP     0b001000
#define AINV_OP       0b010000
#define ALOCK_OP      0b011000

// Tag ops: TAGFL and TAGST store, TAGLV and TAGLA load
#define TAGFL_OP      0b100000
#define TAGLV_OP      0b101000
#define TAGLA_OP      0b110000
#define TAGST_OP      0b111000

#define L2_INDEX_OFFSET 6
#define L2_INDEX_MASK   0xff
#define L2_WAY_OFFSET   14
#define L2_WAY_MASK     0x7
#define L2_BANK_OFFSET  17
#define L2_BANK_MASK    0x7
#define L2_DEV_OFFSET   20
#define L2_DEV_MASK     0xf

#define L2_CCE_OFFSET   24
#define L2_CCE_MASK     0x7f

// What the L2 ops need to know about the configuration. The defaults are one
//   CCE, slice, bank, set and way. The parameter ROM is slow and needs M mode,
//   so the L2 ops don't read it: a program linked with
//   --specs=perch_tethered.specs reads it once, at boot, into these fields, and
//   any program can set them
typedef struct {
  uint32_t num_cce;
  uint32_t lce_sets;      // the most sets of any L1; the home CCE hash uses it
  uint32_t block_width;   // BedRock's block width, in bits
  uint32_t l2_slices;
  uint32_t l2_banks;
  uint32_t l2_sets;
  uint32_t l2_assoc;
} bp_l2_params_s;

extern bp_l2_params_s bp_l2_params;

  void l2cache_afl(uintptr_t address);

  void l2cache_aflinv(uintptr_t address);

  void l2cache_ainv(uintptr_t address);

  void l2cache_alock(uintptr_t address);

  void l2cache_aunlock(uintptr_t address);

  void l2cache_tagfl(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index);

  uint64_t l2cache_taglv(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index);

  uint64_t l2cache_tagla(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index);

  void l2cache_tagst(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index, uint64_t tag);

#endif

