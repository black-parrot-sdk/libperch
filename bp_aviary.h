#ifndef AVIARY_H
#define AVIARY_H

//
// Generated from bp_proc_param_s in black-parrot/bp_common/src/include/bp_common_aviary_cfg_pkgdef.svh
//   by aviary_header.py. Do not edit; regenerate it instead.
// It defines a software interface to the hardware parameters available in a BP processor:
//   a ROM in each tile's config block. These addresses are tile 0's.
//

#define PARAM_ROM_BASE_ADDR 0x201000

// Pointers in C, numbers in assembly
#ifdef __ASSEMBLER__
#define PARAM_ADDR(offset) (PARAM_ROM_BASE_ADDR | (offset))
#else
#define PARAM_ADDR(offset) ((char *)(PARAM_ROM_BASE_ADDR | (offset)))
#endif

#define PARAM_CC_X_DIM                            PARAM_ADDR(0x0000)
#define PARAM_CC_Y_DIM                            PARAM_ADDR(0x0004)
#define PARAM_IC_Y_DIM                            PARAM_ADDR(0x0008)
#define PARAM_MC_Y_DIM                            PARAM_ADDR(0x000c)
#define PARAM_CAC_X_DIM                           PARAM_ADDR(0x0010)
#define PARAM_SAC_X_DIM                           PARAM_ADDR(0x0014)
#define PARAM_CACC_TYPE                           PARAM_ADDR(0x0018)
#define PARAM_SACC_TYPE                           PARAM_ADDR(0x001c)
#define PARAM_NUM_CCE                             PARAM_ADDR(0x0020)
#define PARAM_NUM_LCE                             PARAM_ADDR(0x0024)
#define PARAM_VADDR_WIDTH                         PARAM_ADDR(0x0028)
#define PARAM_PADDR_WIDTH                         PARAM_ADDR(0x002c)
#define PARAM_DADDR_WIDTH                         PARAM_ADDR(0x0030)
#define PARAM_CADDR_WIDTH                         PARAM_ADDR(0x0034)
#define PARAM_ASID_WIDTH                          PARAM_ADDR(0x0038)
#define PARAM_NUM_PMP                             PARAM_ADDR(0x003c)
#define PARAM_BRANCH_METADATA_FWD_WIDTH           PARAM_ADDR(0x0040)
#define PARAM_RAS_IDX_WIDTH                       PARAM_ADDR(0x0044)
#define PARAM_BTB_TAG_WIDTH                       PARAM_ADDR(0x0048)
#define PARAM_BTB_IDX_WIDTH                       PARAM_ADDR(0x004c)
#define PARAM_BHT_IDX_WIDTH                       PARAM_ADDR(0x0050)
#define PARAM_BHT_ROW_ELS                         PARAM_ADDR(0x0054)
#define PARAM_GHIST_WIDTH                         PARAM_ADDR(0x0058)
#define PARAM_ITLB_ELS_4K                         PARAM_ADDR(0x005c)
#define PARAM_ITLB_ELS_2M                         PARAM_ADDR(0x0060)
#define PARAM_ITLB_ELS_1G                         PARAM_ADDR(0x0064)
#define PARAM_DTLB_ELS_4K                         PARAM_ADDR(0x0068)
#define PARAM_DTLB_ELS_2M                         PARAM_ADDR(0x006c)
#define PARAM_DTLB_ELS_1G                         PARAM_ADDR(0x0070)
#define PARAM_ICACHE_FEATURES                     PARAM_ADDR(0x0074)
#define PARAM_ICACHE_SETS                         PARAM_ADDR(0x0078)
#define PARAM_ICACHE_ASSOC                        PARAM_ADDR(0x007c)
#define PARAM_ICACHE_BLOCK_WIDTH                  PARAM_ADDR(0x0080)
#define PARAM_ICACHE_FILL_WIDTH                   PARAM_ADDR(0x0084)
#define PARAM_ICACHE_DATA_WIDTH                   PARAM_ADDR(0x0088)
#define PARAM_ICACHE_MSHR                         PARAM_ADDR(0x008c)
#define PARAM_DCACHE_FEATURES                     PARAM_ADDR(0x0090)
#define PARAM_DCACHE_SETS                         PARAM_ADDR(0x0094)
#define PARAM_DCACHE_ASSOC                        PARAM_ADDR(0x0098)
#define PARAM_DCACHE_BLOCK_WIDTH                  PARAM_ADDR(0x009c)
#define PARAM_DCACHE_FILL_WIDTH                   PARAM_ADDR(0x00a0)
#define PARAM_DCACHE_DATA_WIDTH                   PARAM_ADDR(0x00a4)
#define PARAM_DCACHE_MSHR                         PARAM_ADDR(0x00a8)
#define PARAM_ACACHE_FEATURES                     PARAM_ADDR(0x00ac)
#define PARAM_ACACHE_SETS                         PARAM_ADDR(0x00b0)
#define PARAM_ACACHE_ASSOC                        PARAM_ADDR(0x00b4)
#define PARAM_ACACHE_BLOCK_WIDTH                  PARAM_ADDR(0x00b8)
#define PARAM_ACACHE_FILL_WIDTH                   PARAM_ADDR(0x00bc)
#define PARAM_ACACHE_DATA_WIDTH                   PARAM_ADDR(0x00c0)
#define PARAM_ACACHE_MSHR                         PARAM_ADDR(0x00c4)
#define PARAM_CCE_TYPE                            PARAM_ADDR(0x00c8)
#define PARAM_CCE_PC_WIDTH                        PARAM_ADDR(0x00cc)
#define PARAM_BEDROCK_BLOCK_WIDTH                 PARAM_ADDR(0x00d0)
#define PARAM_BEDROCK_FILL_WIDTH                  PARAM_ADDR(0x00d4)
#define PARAM_L2_FEATURES                         PARAM_ADDR(0x00d8)
#define PARAM_L2_SLICES                           PARAM_ADDR(0x00dc)
#define PARAM_L2_BANKS                            PARAM_ADDR(0x00e0)
#define PARAM_L2_DATA_WIDTH                       PARAM_ADDR(0x00e4)
#define PARAM_L2_SETS                             PARAM_ADDR(0x00e8)
#define PARAM_L2_ASSOC                            PARAM_ADDR(0x00ec)
#define PARAM_L2_BLOCK_WIDTH                      PARAM_ADDR(0x00f0)
#define PARAM_L2_FILL_WIDTH                       PARAM_ADDR(0x00f4)
#define PARAM_FE_QUEUE_FIFO_ELS                   PARAM_ADDR(0x00f8)
#define PARAM_FE_CMD_FIFO_ELS                     PARAM_ADDR(0x00fc)
#define PARAM_INTEGER_SUPPORT                     PARAM_ADDR(0x0100)
#define PARAM_MULDIV_SUPPORT                      PARAM_ADDR(0x0104)
#define PARAM_FPU_SUPPORT                         PARAM_ADDR(0x0108)
#define PARAM_COMPRESSED_SUPPORT                  PARAM_ADDR(0x010c)
#define PARAM_BITMANIP_SUPPORT                    PARAM_ADDR(0x0110)
#define PARAM_ASYNC_COH_CLK                       PARAM_ADDR(0x0114)
#define PARAM_COH_NOC_FLIT_WIDTH                  PARAM_ADDR(0x0118)
#define PARAM_COH_NOC_CID_WIDTH                   PARAM_ADDR(0x011c)
#define PARAM_COH_NOC_LEN_WIDTH                   PARAM_ADDR(0x0120)
#define PARAM_COH_NOC_MAX_CREDITS                 PARAM_ADDR(0x0124)
#define PARAM_ASYNC_MEM_CLK                       PARAM_ADDR(0x0128)
#define PARAM_MEM_NOC_FLIT_WIDTH                  PARAM_ADDR(0x012c)
#define PARAM_MEM_NOC_CID_WIDTH                   PARAM_ADDR(0x0130)
#define PARAM_MEM_NOC_DID_WIDTH                   PARAM_ADDR(0x0134)
#define PARAM_MEM_NOC_LEN_WIDTH                   PARAM_ADDR(0x0138)
#define PARAM_MEM_NOC_MAX_CREDITS                 PARAM_ADDR(0x013c)
#define PARAM_ASYNC_DMA_CLK                       PARAM_ADDR(0x0140)
#define PARAM_DMA_NOC_FLIT_WIDTH                  PARAM_ADDR(0x0144)
#define PARAM_DMA_NOC_CID_WIDTH                   PARAM_ADDR(0x0148)
#define PARAM_DMA_NOC_LEN_WIDTH                   PARAM_ADDR(0x014c)
#define PARAM_DMA_NOC_MAX_CREDITS                 PARAM_ADDR(0x0150)
#define PARAM_SENTINEL                            PARAM_ADDR(0x0154)

// The fields and the sentinel, one 32-bit word each
#define PARAM_ROM_WORDS 86
// The sentinel's value
#define PARAM_SENTINEL_VALUE 0x4c415354

// bp_cache_features_e: bit positions in a bp_cache_features_t
#define PARAM_E_CFG_ENABLED                       0
#define PARAM_E_CFG_COHERENT                      1
#define PARAM_E_CFG_WRITEBACK                     2
#define PARAM_E_CFG_WORD_TRACKING                 3
#define PARAM_E_CFG_LR_SC                         4
#define PARAM_E_CFG_AMO_SWAP                      5
#define PARAM_E_CFG_AMO_FETCH_LOGIC               6
#define PARAM_E_CFG_AMO_FETCH_ARITHMETIC          7
#define PARAM_E_CFG_HIT_UNDER_MISS                8
#define PARAM_E_CFG_MISALIGNED                    9

// bp_integer_support_e: bit positions in a bp_integer_support_t
#define PARAM_E_BASIC                             0
#define PARAM_E_CATCHUP                           1

// bp_muldiv_support_e: bit positions in a bp_muldiv_support_t
#define PARAM_E_IDIV                              0
#define PARAM_E_IMUL                              1
#define PARAM_E_IMULH                             2
#define PARAM_E_IDIV2B                            3

// bp_fpu_support_e: bit positions in a bp_fpu_support_t
#define PARAM_E_FMA                               0
#define PARAM_E_FDIVSQRT                          1
#define PARAM_E_FDIVSQRT2B                        2

// bp_bitmanip_support_e: bit positions in a bp_bitmanip_support_t
#define PARAM_E_ZBA                               0
#define PARAM_E_ZBB                               1
#define PARAM_E_ZBC                               2
#define PARAM_E_ZBS                               3

// bp_compressed_support_e: bit positions in a bp_compressed_support_t
#define PARAM_E_COMPRESSED                        0

// bp_sacc_type_e
#define PARAM_E_SACC_NONE                         0
#define PARAM_E_SACC_VDP                          1
#define PARAM_E_SACC_SCRATCHPAD                   2

// bp_cacc_type_e
#define PARAM_E_CACC_NONE                         0
#define PARAM_E_CACC_VDP                          1

// bp_cce_type_e
#define PARAM_E_CCE_UCE                           0
#define PARAM_E_CCE_FSM                           1
#define PARAM_E_CCE_UCODE                         2
#define PARAM_E_CCE_HYBRID                        3

#endif

