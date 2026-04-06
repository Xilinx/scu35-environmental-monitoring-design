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

import os
import shutil
import vitis


# ==== USER CONFIGURATION ====
workspace = "../../build/vitis_workspace"
xsa_path = "../../output/scu35-prod-base/reference_images/environmental_monitoring.xsa"  # Exported from Vivado
plat_name = "mbv_plat"
domain_name = "standalone_domain"
project_name = "mbv_app"
source_dir = "../standalone-srcs/mbv"
cpu_name = "microblaze_riscv_0"  # Must match CPU name in the hardware design
app_type = "empty_application"  # Or use 'hello_world', etc.
# ============================

# Create a Vitis client object
client = vitis.create_client()

# Set Vitis Workspace
client.set_workspace(path=workspace)

# Create and build platform component for vck190 for standalone_psv_cortexa72
platform_obj=client.create_platform_component(name=plat_name, hw_design=xsa_path, cpu=cpu_name, os="standalone")
platform_obj.build()

# This returns the platform xpfm path
platform_xpfm=client.find_platform_in_repos(plat_name)

# Create and build application component
comp = client.create_app_component(name=project_name, platform = platform_xpfm, domain = "standalone", template = "hello_world")
comp.remove_files(files = ["src/helloworld.c"])
comp.import_files(from_loc=source_dir,dest_dir_in_cmp = 'src')


comp.build()
vitis.dispose()
