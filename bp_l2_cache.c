
#include <bp_l2_cache.h>
#include <bp_utils.h>
#include <bp_aviary.h>

  // bsg_hash_bank's bank for a count of 2^n * (2^m - 1) over a width-bit input
  static uint64_t l2cache_hash_bank(uint64_t banks, uint64_t in, int width) {
    if (banks <= 1)
      return 0;

    // An even count: the top bit is the low bit of the bank
    if (!(banks & 1))
      return ((in >> (width - 1)) & 1)
        | (l2cache_hash_bank(banks >> 1, in & ((1ULL << (width - 1)) - 1), width - 1) << 1);

    // 2^m - 1: the first m-bit group from the top that isn't all ones
    int m = 0;
    while ((1ULL << m) < banks + 1)
      m++;
    while (width % m) {
      in <<= 1;
      width++;
    }
    uint64_t ones = (1ULL << m) - 1;
    for (int s = width - m; s >= 0; s -= m)
      if (((in >> s) & ones) != ones)
        return (in >> s) & ones;

    return 0;
  }

  static int l2cache_clog2(uint64_t x) {
    int lg = 0;
    while ((1ULL << lg) < x)
      lg++;
    return lg ? lg : 1;
  }

  // The CCE whose L2 holds a line, as bp_me_addr_to_cce_id finds it: the set
  //   bits of the line number, reversed, hashed across the CCEs
  static uint64_t l2cache_cce(uintptr_t address) {
    // 0 without a parameter ROM
    uint64_t num_cce = bp_param_get(PARAM_NUM_CCE);
    if (num_cce <= 1)
      return 0;

    // The most sets of any L1
    uint64_t lce_sets = bp_param_get(PARAM_ICACHE_SETS);
    if (bp_param_get(PARAM_DCACHE_SETS) > lce_sets) lce_sets = bp_param_get(PARAM_DCACHE_SETS);
    if (bp_param_get(PARAM_ACACHE_SETS) > lce_sets) lce_sets = bp_param_get(PARAM_ACACHE_SETS);

    int set_width = l2cache_clog2(lce_sets);
    int block_offset = l2cache_clog2(bp_param_get(PARAM_BEDROCK_BLOCK_WIDTH) / 8);

    uint64_t set = (address >> block_offset) & ((1ULL << set_width) - 1);
    uint64_t reversed = 0;
    for (int i = 0; i < set_width; i++)
      reversed |= ((set >> i) & 1) << (set_width - 1 - i);

    return l2cache_hash_bank(num_cce, reversed, set_width);
  }

  // The L2 takes the slice and bank of an address op from the address itself
  static void l2cache_addr_op(uintptr_t address, uint64_t op, uint64_t data) {
    uintptr_t pkt_addr = 0;

    pkt_addr |= (l2cache_cce(address) << L2_CCE_OFFSET);
    pkt_addr |= ((uintptr_t) CACHE_DEV << L2_DEV_OFFSET);
    pkt_addr |= op;

    *((volatile uint64_t *)pkt_addr) = data;
  }

  static uintptr_t l2cache_tag_addr(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index, uint64_t op) {
    uintptr_t pkt_addr = 0;

    pkt_addr |= ((cce & L2_CCE_MASK) << L2_CCE_OFFSET);
    pkt_addr |= (((CACHE_DEV + slice) & L2_DEV_MASK) << L2_DEV_OFFSET);
    pkt_addr |= ((bank & L2_BANK_MASK) << L2_BANK_OFFSET);
    pkt_addr |= ((way & L2_WAY_MASK) << L2_WAY_OFFSET);
    pkt_addr |= ((index & L2_INDEX_MASK) << L2_INDEX_OFFSET);
    pkt_addr |= op;

    return pkt_addr;
  }

  void l2cache_afl(uintptr_t address) {
    l2cache_addr_op(address, AFL_OP, address);
  }

  void l2cache_aflinv(uintptr_t address) {
    l2cache_addr_op(address, AFLINV_OP, address);
  }

  void l2cache_ainv(uintptr_t address) {
    l2cache_addr_op(address, AINV_OP, address);
  }

  void l2cache_alock(uintptr_t address) {
    l2cache_addr_op(address, ALOCK_OP, address | 1);
  }

  void l2cache_aunlock(uintptr_t address) {
    l2cache_addr_op(address, ALOCK_OP, address & ~(uintptr_t) 1);
  }

  void l2cache_tagfl(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index) {
    *((volatile uint64_t *)l2cache_tag_addr(cce, slice, bank, way, index, TAGFL_OP)) = 0;
  }

  uint64_t l2cache_taglv(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index) {
    return *((volatile uint64_t *)l2cache_tag_addr(cce, slice, bank, way, index, TAGLV_OP));
  }

  uint64_t l2cache_tagla(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index) {
    return *((volatile uint64_t *)l2cache_tag_addr(cce, slice, bank, way, index, TAGLA_OP));
  }

  void l2cache_tagst(uint64_t cce, uint64_t slice, uint64_t bank, uint64_t way, uint64_t index, uint64_t tag) {
    *((volatile uint64_t *)l2cache_tag_addr(cce, slice, bank, way, index, TAGST_OP)) = tag;
  }

