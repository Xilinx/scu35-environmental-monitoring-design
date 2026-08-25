# Copyright (c) 2025-2026 Advanced Micro Devices Inc.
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
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
#******************************************************************************
#
# Makefile for SCU35 precision robotics project
#
#Makefile location
_PWD := $(shell readlink -f .)

# You can set these variable from the command line
BOARD		:= scu35
SIL			:= prod
DESIGN		:= base
BUILD_DIR	:= $(_PWD)/build
#
# Make Following variables available for sub makes
export BOARD SIL DESIGN

# Internal Variables
# Valid Option Lists
_BOARD_LIST		:= scu35
_SIL_LIST		:= prod
_DESIGN_LIST	:= base


# Workspaces
DOC_WORKSPACE := $(BUILD_DIR)/docs
WORKSPACE_DIR := $(BUILD_DIR)/$(BOARD)-$(SIL)-$(DESIGN)

# Deploy Area
DEPLOY_TOP := $(_PWD)/output
DEPLOY_DIR := $(_PWD)/output/$(BOARD)-$(SIL)-$(DESIGN)

# XSA file
XSA_FILE := $(DEPLOY_DIR)/reference_images/environmental_monitoring.xsa

# Application ELF (built by sw); embedded into the device image by 'make pdi'
ELF_FILE := $(BUILD_DIR)/vitis_workspace/mbv_app/build/mbv_app.elf

# Commands
DEPLOY = cp -r
REMOVE = rm -rf

# dependency tracking
_HW_SRCS_DEP := $(shell find hw -type f)
_SW_SRCS_DEP := $(shell find sw -type f)

#define newline
define nl

endef

# Check if the correct options are set.
#Check for valid board
ifeq ($(filter $(BOARD),$(_BOARD_LIST)),)
$(error Invalid parameter BOARD=$(BOARD).$(nl)Valid Options: $(_BOARD_LIST).$(nl)Use 'make help' to see all options)
endif
#Check for valid silicon
ifeq ($(filter $(SIL),$(_SIL_LIST)),)
$(error Invalid parameter SIL=$(SIL).$(nl)Valid Options: $(_SIL_LIST).$(nl)Use 'make help' to see all options)
endif
#Check for valid design
ifeq ($(filter $(DESIGN),$(_DESIGN_LIST)),)
$(error Invalid parameter DESIGN=$(DESIGN).$(nl)Valid Options: $(_DESIGN_LIST).$(nl)Use 'make help' to see all options)
endif


.PHONY: help
help:
	@echo ''
	@echo 'Usage: make [<target>] [<Option1>=<val1> [<Option2>=<val2>]...]'
	@echo ''
	@echo ''
	@echo 'Builds various design artifacts and deploy it in ./output directory'
	@echo ''
	@echo 'Each run is specific to the given build-config. The config is represented by'
	@echo 'combination of <board-silicon-design>'
	@echo ''
	@echo 'Target:'
	@echo '    build_xsa             Partially builds hardware and exports platform for software.'
	@echo '    build_sw              Builds the software images.'
	@echo '    pdi                   Builds hw + sw and embeds the app ELF into the deployable device image (PDI).'
	@echo '    build_docs            Generate html documentation using sphinx.'
	@echo '    clean                 Clean the build area for sw and hw for the given build-config (use clean_hw or clean_sw for partial cleanup).'
	@echo '    nuke                  Remove build and deploy(output) area completely for given config.'
	@echo '    nuke_all              Remove build and deploy(output) area completely for all config.'
	@echo ''
	@echo 'Options:'
	@echo '    BOARD=<val>           Choose board variant. Impacts all targets except build_docs.'
	@echo '                          Possible Values: ${_BOARD_LIST} (default: ${BOARD})'
	@echo ''
	@echo '    SIL=<val>             Choose silicon variant. Impacts all targets except build_docs.'
	@echo '                          Possible Values: ${_SIL_LIST} (default: ${SIL})'
	@echo ''
	@echo '    DESIGN=<val>          Choose design variant. Impacts all targets except build_docs.'
	@echo '                          Possible Values: ${_DESIGN_LIST} (default: ${DESIGN})'
	@echo ''
	@echo "    BUILD_DIR=<path>      Build directory path (default: ./build). Impacts all targets."
	@echo ''
	@echo '    XSA_FILE=<file>       Custom XSA file (with full path) to be used for sw build. Impacts only build_sw target.'
	@echo '                          (default: ./output/<build-config>/reference_images/environmental_monitoring.xsa)'
	@echo '                          If default xsa file does not exist and no XSA_FILE is provided,'
	@echo '                          build_xsa target is automatically invoked to build hardware.'
	@echo ''
	@echo 'Examples:'
	@echo ''
	@echo '    Generates hw and sw images for the ${BOARD}-${SIL}-${DESIGN} build config if hw not built yet, else just sw'
	@echo '           make build_sw'
	@echo ''
	@echo '    Generates hardware images only'
	@echo '           make build_xsa'
	@echo ''
	@echo '    Generates sphinx documentation'
	@echo '           make build_docs'
	@echo ''
	@echo '    Build using a custom build directory'
	@echo '           make BUILD_DIR=/tmp/build-area'
	@echo ''
	@echo '    Build sw using a pre-generated custom XSA file'
	@echo '           make XSA_FILE=/scratch/build-area/hw/new.xsa'
	@echo ''
	@echo ''

.PHONY: all
all: pdi

.PHONY: build_sw
build_sw: $(XSA_FILE)
	$(MAKE) -C sw build

.PHONY: build_xsa
build_xsa: $(XSA_FILE)
$(XSA_FILE): $(_HW_SRCS_DEP) | hw
	$(MAKE) -C hw build_design BUILD_DIR=$(WORKSPACE_DIR)/hw
	@mkdir -p $(dir $@)
	$(DEPLOY) $(WORKSPACE_DIR)/hw/environmental_monitoring.xsa $@

.PHONY: pdi
pdi: build_sw
	$(MAKE) -C hw pdi BUILD_DIR=$(WORKSPACE_DIR)/hw DEPLOY_DIR=$(DEPLOY_DIR) ELF_FILE=$(ELF_FILE)

.PHONY: build_docs
build_docs: | docs $(DEPLOY_TOP)
	$(MAKE) -C docs clean BUILDDIR=$(DOC_WORKSPACE)
	$(MAKE) -C docs html BUILDDIR=$(DOC_WORKSPACE)
	-@$(REMOVE) $(DEPLOY_TOP)/docs
	@$(DEPLOY) $(DOC_WORKSPACE)/html $(DEPLOY_TOP)/docs



$(DEPLOY_TOP):
	@mkdir -p $@

.PHONY: clean
clean: clean_sw clean_hw
	$(MAKE) -C docs clean BUILDDIR=$(DOC_WORKSPACE)

clean_%: %
	$(MAKE) -C $< clean BUILD_DIR=$(WORKSPACE_DIR)/$<

.PHONY: nuke
nuke:
	-@$(REMOVE) $(DOC_WORKSPACE) $(WORKSPACE_DIR) $(BUILD_DIR)/vitis_workspace $(DEPLOY_DIR) $(DEPLOY_TOP)/docs

.PHONY: nuke_all
nuke_all:
	-@$(REMOVE) $(BUILD_DIR) $(DEPLOY_TOP)
