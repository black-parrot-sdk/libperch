#!/usr/bin/env python3
#
#   aviary_header.py
#
#   Generates bp_aviary.h from bp_proc_param_s in black-parrot, which it reads
#   with slang (pip install pyslang==12.3.0).
#
#   Each tile's config block (bp_me_cfg_slice) has the parameter ROM at 0x1000:
#   bp_proc_param_s, one 32-bit word per field in declaration order, and then
#   a fixed word, the sentinel. The header gives tile 0's addresses, and the
#   values of the enums declared with bp_proc_param_s, which its fields use.
#
#   aviary_header.py <black-parrot> -o bp_aviary.h       writes the header
#   aviary_header.py <black-parrot> --check bp_aviary.h  exits with 1 if it is out of date
#

import argparse
import os
import sys

from pyslang import Diags
from pyslang.ast import SymbolKind
from pyslang.driver import Driver

include_dir = "bp_common/src/include"
rom_base_addr = 0x201000 # tile 0's config block, 0x200000, + 0x1000

preamble = """\
#ifndef AVIARY_H
#define AVIARY_H

//
// Generated from bp_proc_param_s in black-parrot/bp_common/src/include/bp_common_aviary_cfg_pkgdef.svh
//   by aviary_header.py. Do not edit; regenerate it instead.
// It defines a software interface to the hardware parameters available in a BP processor:
//   a ROM in each tile's config block. These addresses are tile 0's.
//

#define PARAM_ROM_BASE_ADDR 0x%x

// Pointers in C, numbers in assembly
#ifdef __ASSEMBLER__
#define PARAM_ADDR(offset) (PARAM_ROM_BASE_ADDR | (offset))
#else
#define PARAM_ADDR(offset) ((char *)(PARAM_ROM_BASE_ADDR | (offset)))
#endif

"""

def rom_layout(bp_dir):
  """Returns the field names of bp_proc_param_s, in ROM order, the sentinel, and
  the enums declared in the same file: (name, is a bitmask, [(member, value)])."""
  inc = os.path.join(os.path.abspath(bp_dir), include_dir)
  driver = Driver()
  driver.addStandardArgs()
  args = 'slang -I "%s" "%s"' % (inc, os.path.join(inc, "bp_common_pkg.sv"))
  if not (driver.parseCommandLine(args) and driver.processOptions() and driver.parseAllSources()):
    raise ValueError("slang can't read bp_common_pkg.sv in %s" % inc)

  # slang recovers from syntax errors, which could drop a field. BaseJump STL's
  # headers aren't on the include path, because the struct doesn't need them
  for tree in driver.syntaxTrees:
    for d in tree.diagnostics:
      if d.isError() and d.code != Diags.CouldNotOpenIncludeFile:
        raise ValueError("syntax error at %s:%d" % (driver.sourceManager.getFileName(d.location),
                                                    driver.sourceManager.getLineNumber(d.location)))

  package = driver.createCompilation().getPackage("bp_common_pkg")
  typedef = package.find("bp_proc_param_s") if package else None
  if typedef is None or not typedef.targetType.type.isStruct:
    raise ValueError("no valid bp_proc_param_s in bp_common_pkg")

  fields = list(typedef.targetType.type)
  # Anything else doesn't line up with the ROM's words
  odd = [f.name for f in fields if f.type.bitWidth != 32]
  if odd:
    raise ValueError("bp_proc_param_s fields that aren't 32 bits: %s" % ", ".join(odd))

  sentinel = package.find("param_rom_sentinel_gp")
  if sentinel is None or sentinel.value.hasUnknown():
    raise ValueError("no valid param_rom_sentinel_gp in bp_common_pkg")

  # A bp_<x>_t next to bp_<x>_e makes the enum's values bit positions in a mask
  source = driver.sourceManager.getFileName
  enums = []
  for m in package:
    if m.kind != SymbolKind.TypeAlias or not m.targetType.type.isEnum:
      continue
    if source(m.location) != source(typedef.location):
      continue
    values = [v for v in m.targetType.type if v.kind == SymbolKind.EnumValue]
    if any(v.value.hasUnknown() for v in values):
      raise ValueError("%s has a value with x or z bits" % m.name)
    is_mask = m.name.endswith("_e") and package.find(m.name[:-2] + "_t") is not None
    enums.append((m.name, is_mask, [(v.name, int(v.value.value)) for v in values]))

  return [f.name for f in fields], int(sentinel.value.value), enums

def header(fields, sentinel, enums):
  names = ["PARAM_" + f.upper() for f in fields + ["sentinel"]]
  names += ["PARAM_" + v.upper() for _, _, values in enums for v, _ in values]
  clashes = sorted(set(n for n in names if names.count(n) > 1))
  if clashes:
    raise ValueError("names generated twice: %s" % ", ".join(clashes))

  lines = [preamble % rom_base_addr]
  for i, f in enumerate(fields + ["sentinel"]):
    name = "PARAM_" + f.upper()
    lines.append("#define %-42sPARAM_ADDR(0x%04x)\n" % (name, 4*i))
  lines.append("\n// The fields and the sentinel, one 32-bit word each\n")
  lines.append("#define PARAM_ROM_WORDS %d\n" % (len(fields) + 1))
  lines.append("// The sentinel's value\n")
  lines.append("#define PARAM_SENTINEL_VALUE 0x%08x\n" % sentinel)
  for name, is_mask, values in enums:
    lines.append("\n// %s%s\n" % (name, ": bit positions in a %s_t" % name[:-2] if is_mask else ""))
    for v, value in values:
      lines.append("#define %-42s%d\n" % ("PARAM_" + v.upper(), value))
  lines.append("\n#endif\n\n")
  return "".join(lines)

if __name__ == "__main__":
  parser = argparse.ArgumentParser(description="Generates bp_aviary.h from bp_proc_param_s")
  parser.add_argument("bp_dir", metavar="black-parrot", help="path of a black-parrot checkout")
  group = parser.add_mutually_exclusive_group()
  group.add_argument("-o", "--output", help="file to write (default: stdout)")
  group.add_argument("--check", metavar="bp_aviary.h", help="exit with 1 if this file is out of date")
  args = parser.parse_args()

  try:
    text = header(*rom_layout(args.bp_dir))
  except ValueError as e:
    sys.exit("aviary_header.py: %s" % e)

  if args.check:
    with open(args.check) as f:
      if f.read() != text:
        sys.exit("%s is out of date: regenerate it with aviary_header.py" % args.check)
  elif args.output:
    with open(args.output, "w") as f:
      f.write(text)
  else:
    sys.stdout.write(text)
