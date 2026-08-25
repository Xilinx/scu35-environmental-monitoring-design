.. _build_sw:

.. Copyright (c) 2025-2026 Advanced Micro Devices Inc.

   SPDX-License-Identifier: MIT
   
   Permission is hereby granted, free of charge, to any person obtaining a copy
   of this software and associated documentation files (the "Software"), to deal
   in the Software without restriction, including without limitation the rights
   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
   copies of the Software, and to permit persons to whom the Software is
   furnished to do so, subject to the following conditions:
   
   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.
   
   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
   THE SOFTWARE.
  


Build Software
==============

Prerequisites
-------------

* Vitis Unified Software Platform 2025.2

* SCU35 Evaluation Board

* `Pmod Hygro <https://digilent.com/shop/pmod-hygro-digital-humidity-and-temperature-sensor>`__ - Humidity and temperature sensing

* `Pmod RTCC <https://digilent.com/shop/pmod-rtcc-real-time-clock-calendar>`__ - Real-time clock

* `Pmod TC1 <https://digilent.com/shop/pmod-tc1-k-type-thermocouple-module-with-wire>`__ - Thermocouple temperature sensor

* `Pmod ALS <https://digilent.com/shop/pmod-als-ambient-light-sensor/>`__ - Ambient light sensor

* `ETH WIZ Click <https://www.mikroe.com/eth-wiz-click>`__ - SPI-to-Ethernet click board


Sources
-------

Sources necessary to build hardware and software components of the design are available in the Git repository.

Clone the git repository for the current release tag.

::

  # Create and move to directory where the source repository is to be cloned
  mkdir -p <target directory>
  cd <target directory>

  # clone and switch to current release tag (v2025.2)
  git clone https://github.com/Xilinx/scu35-environmental-monitoring-design.git
  cd scu35-environmental-monitoring-design
  git checkout v2025.2

  export REPO_SRC=<target directory>/scu35-environmental-monitoring-design

.. note:: For the rest of this documentation, the path to the root of this repository is referred to as ``$REPO_SRC``.

The ``$REPO_SRC/sw`` directory provides sources to build the following components:

* MicroBlaze application

Automated Build with Makefile
-----------------------------

The repository provides Makefiles to build and copy hardware and software images to the deploy area.

Running ``make build_sw`` builds the software application (the ELF). This step compiles the application only; it does not embed it into the device image. That is done later by running ``make pdi``.

Here is an example build command::

  cd $REPO_SRC
   make build_sw

Because the XSA file is not explicitly provided in the above command, the build looks for the XSA file at ``output/scu35-prod-base/reference_images/environmental_monitoring.xsa``. If the file is not present there, the build triggers the hardware build to generate the XSA file before building the software.

Here is the output for the above build::

  build/
  └── vitis_workspace
      └── mbv_app
          └── build
              └── mbv_app.elf

Run ``make help`` in the ``$REPO_SRC`` directory to see various build options.

Build the Device Image with Integrated Software
-----------------------------------------------

To build the full device image with the integrated software application, run::

  cd $REPO_SRC
  make pdi

This associates the application ELF with the design and regenerates the device image with the application embedded. The result is deployed to::

  output/
  └── scu35-prod-base
      └── reference_images
          ├── environmental_monitoring_wrapper.pdi
          └── environmental_monitoring.xsa


Build without Makefile
----------------------

This section provides instructions to build individual software components through Vitis flow without automated Makefile.

Following components will be built:

* MicroBlaze application

Choose a workspace area with more than 50 GB of free space::

   export WORKSPACE=<target directory>

Build RPU Application
*********************

#. On Linux, set up the Vitis environment in a terminal window by sourcing ``<Vitis_install_path>/settings64.sh``.

#. Launch the Vitis Unified Software Platform::

        vitis --workspace $WORKSPACE/app_ws

#. Platform: In the Vitis welcome tab, under Embedded Development, click *Create Platform Component* and name it mbv_plat, then press *Next*.

   .. figure:: images/app_build/1.PNG
     :width: 50%
     :align: center
     :alt: create_new_platform

#. Select Hardware Design and browse to the Hardware XSA, then press *Next*.

   .. figure:: images/app_build/2.PNG
     :width: 50%
     :align: center
     :alt: browse_xsa

#. Wait for the Operating System and Processor to populate, then click *Next*.

   .. figure:: images/app_build/3.PNG
     :width: 50%
     :align: center
     :alt: pick_xsa

#. Click Finish.

   .. figure:: images/app_build/4.PNG
     :width: 50%
     :align: center
     :alt: pick_xsa

#. Click Build and ensure the platform builds successfully.

   .. figure:: images/app_build/5.PNG
     :width: 50%
     :align: center
     :alt: pick_xsa

#. In the Vitis welcome tab, under Embedded Development, click *New Application Component*.

   .. figure:: images/app_build/app-comp.PNG
     :width: 50%
     :align: center
     :alt: Template

#. Enter the component name mbv_app, and use the default location.

   .. figure:: images/app_build/7.PNG
      :width: 50%
      :align: center
      :alt: bsp_nav

#. Select the platform just created.

   .. figure:: images/app_build/8.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. Leave the domain unchanged.

   .. figure:: images/app_build/9.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. Add the sources from the ``sw/standalone-srcs/mbv`` directory.

   .. figure:: images/app_build/10.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. Click Finish.

   .. figure:: images/app_build/11.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. Open the ``UserConfig.cmake`` file located under ``MBV_APP/Compiler Settings``. Scroll down to Miscellaneous, and in the other flags dialog, enter ``-fpermissive``.

   .. figure:: images/app_build/cmake-settings.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. Build the application SW. If prompted, click *Always build platform with application*.

   .. figure:: images/app_build/12.PNG
      :width: 50%
      :align: center
      :alt: bsp_page

#. The application will be generated at::

   $WORKSPACE/mbv_app/build/mbv_app.elf


For more detailed information on how to use Vitis, see the `Vitis Documentation <https://docs.amd.com/v/u/en-US/ug1416-vitis-documentation>`__.

