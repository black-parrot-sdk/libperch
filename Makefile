# Defaults for building in this directory of black-parrot-sdk. The SDK's
# top-level Makefile exports its own settings, which win over these.
BP_DIR         ?= $(abspath $(CURDIR)/..)
BP_INSTALL_DIR ?= $(BP_DIR)/install
export PATH    := $(BP_INSTALL_DIR)/bin:$(PATH)

# The sizes are the SDK's for its default platform, dromajo_cosim
WITH_PREFIX     ?= $(BP_INSTALL_DIR)
WITH_TRIPLE     ?= riscv64-unknown-elf
WITH_MARCH      ?= rv64gc
WITH_MABI       ?= lp64d
WITH_DRAM_BASE  ?= 0x80000000
WITH_STACK_SIZE ?= 24K
WITH_HEAP_SIZE  ?= 128K
WITH_BOOT_HART  ?= 0

# envsubst reads these from the environment
export WITH_MARCH WITH_MABI WITH_DRAM_BASE WITH_STACK_SIZE WITH_HEAP_SIZE WITH_BOOT_HART

.DEFAULT_GOAL := all
.PHONY: all install install_data install_hdrs clean FORCE

ENVSUBST ?= envsubst
RM ?= rm
INSTALL ?= install

libperch_specs := perch.specs
# For BlackParrot's tethered testbench, whose host has the parameter ROM: reads
#   it at boot into libperch's copies. A program links it with
#   --specs=perch_tethered.specs, after perch.specs
libperch_tethered_specs := perch_tethered.specs

libperch_c_srcs := \
	bp_trap.c \
	bp_l2_cache.c \
	emulation.c \
	bsg_newlib_intf.c \
	bp_utils.c

libperch_tethered_c_srcs := \
	bp_param_rom.c

libperch_asm_srcs := \
	atomics.S \
	exception.S \
	muldiv.S

libperch_hdrs := \
	bp_asm.h \
	bp_aviary.h \
	bp_config.h \
	bp_emulation.h \
	bp_host.h \
	bp_l2_cache.h \
	bp_trap.h \
	bp_utils.h

libperch_lib := libperch.a
libperch_tethered_lib := libperch_tethered.a
libperch_data := $(libperch_specs) $(libperch_tethered_specs)

libperch_c_objs := $(libperch_c_srcs:.c=.o)
libperch_tethered_c_objs := $(libperch_tethered_c_srcs:.c=.o)
libperch_asm_objs := $(libperch_asm_srcs:.S=.o)

PERCH_PREFIX := $(WITH_PREFIX)/$(WITH_TRIPLE)
PERCH_CC  := $(WITH_TRIPLE)-gcc
PERCH_CXX := $(WITH_TRIPLE)-g++
# Not the host's ar: macOS's leaves the RISC-V objects out of the archive
PERCH_AR  := $(WITH_TRIPLE)-ar
PERCH_CFLAGS := -march=$(WITH_MARCH) -mabi=$(WITH_MABI)
PERCH_CFLAGS += -mcmodel=medany -mstrict-align -nostartfiles -nostdlib
PERCH_CFLAGS += -I.

$(libperch_asm_objs): %.o: %.S
	$(PERCH_CC) $(PERCH_CFLAGS) -o $@ -c $<

$(libperch_c_objs) $(libperch_tethered_c_objs): %.o: %.c
	$(PERCH_CC) $(PERCH_CFLAGS) -o $@ -c $<

# Always regenerated: it depends on the WITH_* settings, not only the template
$(libperch_specs): %.specs: %.specs.template FORCE
	$(ENVSUBST) < $< > $@

$(libperch_lib): $(libperch_c_objs) $(libperch_asm_objs)
	$(PERCH_AR) rcs $@ $^

$(libperch_tethered_lib): $(libperch_tethered_c_objs)
	$(PERCH_AR) rcs $@ $^

install_data: $(libperch_lib) $(libperch_tethered_lib) $(libperch_data)
	mkdir -p $(PERCH_PREFIX)/lib
	$(INSTALL) -m644 -p $^ $(PERCH_PREFIX)/lib

install_hdrs: $(libperch_hdrs)
	mkdir -p $(PERCH_PREFIX)/include
	$(INSTALL) -m644 -p $^ $(PERCH_PREFIX)/include

all: $(libperch_lib) $(libperch_tethered_lib) $(libperch_data)

install: install_hdrs install_data

clean:
	$(RM) -f $(libperch_c_objs) $(libperch_tethered_c_objs)
	$(RM) -f $(libperch_asm_objs)
	$(RM) -f $(libperch_lib) $(libperch_tethered_lib)
	$(RM) -f $(libperch_specs)

