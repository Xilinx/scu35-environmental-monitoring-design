#*****************************************************************************
#
# Copyright (C) 2019 - 2021 Xilinx, Inc.  All rights reserved.
# Copyright (c) 2025 - 2026 Advanced Micro Devices Inc.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
# THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
#******************************************************************************
#
# Makefile to build software components of SCU35 Environmental Monitoring TRD project
#

_PWD := $(shell readlink -f .)

# Default parameter optioins for local build if not passed from TOP makefile
BOARD := scu35
SIL := prod
DESIGN := base
BUILD_DIR := $(_PWD)/build
DEPLOY_DIR :=  $(_PWD)/output

DEPLOY_REF_DIR = $(DEPLOY_DIR)/reference_images
VIT_ELF = $(_PWD)/../build/vitis_workspace/mbv_app/build/mbv_app.elf
VIT_WS = $(_PWD)/../build/vitis_workspace
# commands
COPY := cp -rf
REMOVE := rm -rf

.PHONY: elf build
elf:
	cd scripts && tclsh run_vitis.tcl

build: elf
 
.PHONY: clean
clean:
	-@$(REMOVE) $(BUILD_DIR) $(VIT_WS)

