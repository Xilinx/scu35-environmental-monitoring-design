# Copyright (c) 2025-2026 Advanced Micro Devices Inc.
# SPDX-License-Identifier: MIT
#
# Associate the MicroBlaze V application ELF with the block design and
# regenerate the device image so the app is embedded in BRAM.
# The ELF path is passed in from the Makefile via -tclargs.

set elf_file [lindex $argv 0]

open_project ./vivado/environmental_monitoring.xpr
update_compile_order -fileset sources_1

add_files -norecurse $elf_file
set_property SCOPED_TO_REF environmental_monitoring [get_files -all -of_objects [get_fileset sources_1] $elf_file]
set_property SCOPED_TO_CELLS { microblaze_riscv_0 } [get_files -all -of_objects [get_fileset sources_1] $elf_file]

reset_run impl_1
launch_runs impl_1 -to_step write_bitstream -jobs 8
wait_on_run impl_1
