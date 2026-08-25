.. _build_hw:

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
  


Build the Vivado Design
=======================

Prerequisites
-------------

* Vivado Design Suite 2025.2

* SCU35 Evaluation board

* `Pmod Hygro <https://digilent.com/shop/pmod-hygro-digital-humidity-and-temperature-sensor>`__ - Humidity and temperature sensing

* `Pmod RTCC <https://digilent.com/shop/pmod-rtcc-real-time-clock-calendar>`__ - Real-time clock

* `Pmod TC1 <https://digilent.com/shop/pmod-tc1-k-type-thermocouple-module-with-wire>`__ - Thermocouple temperature sensor

* `Pmod ALS <https://digilent.com/shop/pmod-als-ambient-light-sensor/>`__ - Ambient light sensor

* `ETH WIZ Click <https://www.mikroe.com/eth-wiz-click>`__ - SPI-to-Ethernet click board

Build Flow Tutorial for Baseline SCU35 Environmental Monitoring Design
----------------------------------------------------------------------

Clone Sources Repository
************************

Skip the following steps if the Git repository has already been downloaded and extracted to a working directory.

Clone the Git Repository for the current release tag.

::

  # Create and move to directory where the source repository is to be cloned
  mkdir -p <target directory>
  cd <target directory>

  # clone and switch to current release tag (v2025.2)
  git clone https://github.com/Xilinx/scu35-environmental-monitoring-design.git
  cd scu35-environmental-monitoring-design
  git checkout v2025.2

  export REPO_SRC=<target directory>/scu35-environmental-monitoring-design

.. note:: For the rest of this documentation, ``REPO_SRC`` refers to ``<target_directory>/scu35-environmental-monitoring-design``.

The ``$REPO_SRC/hw`` directory provides sources to build the following components:

* Vivado project
* Hardware XSA
* Hardware PDI

The XSA will be used later by the software instructions.

Automated Vivado Build Using Make Option
****************************************

On Linux, set up the Vivado environment in a terminal window by sourcing ``<Vivado_install_path>/settings64.sh``.

To build the Vivado project using the provided Makefile, type the following in the ``$REPO_SRC`` directory::

   make build_hw

The result of this operation will be an XSA file in ``output/scu35-prod-base/reference_images/environmental_monitoring.xsa``, which will be used by Vitis in the software section.

To build the full device image with the integrated software application, run::

   make pdi

The result of this operation will be the device image ``output/scu35-prod-base/reference_images/environmental_monitoring_wrapper.pdi`` with the software application embedded, ready to program to the board (see the Run section).

To see more Makefile options::

   make help


Using Vivado to Generate Device Image and XSA
*********************************************

To run the Vivado portion manually, follow the instructions in this section.

#. Copy the hardware sources to a filesystem with more than 15 GB of free space, called ``$ENC_WS`` in this document. Create a subdirectory for the hardware under ``$ENC_WS``, called ``hw_ws``.

   Copy the sources to this directory::

      mkdir -p $ENC_WS/hw_ws
      cp -r $REPO_SRC/hw/scu35_prod_base $ENC_WS/hw_ws
      cp -r $REPO_SRC/hw/ip_repo $ENC_WS/hw_ws

#. Open the Vivado GUI.

   Set up the Vivado environment in a terminal window by sourcing
   ``<Vivado_install_path>/settings64.sh``, then at the command prompt enter::

     cd $ENC_WS/hw_ws/scu35_prod_base
     vivado -source ./scripts/build_proj.tcl

   A Vivado GUI as shown below will open with project populated.

   .. figure:: images/base_vivado/base.PNG
     :width: 100%
     :align: center
     :alt: Vivado GUI

#. Look at the block design.

   In the Flow Navigator pane on the left-hand side under IP Integrator, click
   on *Open Block Design*. An IP Integrator (IPI) block design
   (``environmental_monitoring.bd``) becomes visible.

   .. figure:: images/base_vivado/overall_design.PNG
     :width: 100%
     :align: center
     :alt: IPI Block Design


#. At this point, choose one of the following options to write the device image and generate the XSA.

**Option 1 (recommended): Run the implementation script.**

#. To automatically run Vivado all the way through to Write Device Image
   and generate the XSA, type the following in the Tcl Console window,
   then skip to the next section::

       source ./scripts/run_impl.tcl

   When the script finishes, the file ``environmental_monitoring.xsa`` will be available in ``$ENC_WS/hw_ws/scu35_prod_base/``.

**Option 2 (alternative): Run the steps in ``run_impl.tcl`` individually.**

#. Implement the design.

   Click on *Generate Device Image* in the Flow Navigator pane on the left-hand side under Program and Debug.

   When the process finishes, a dialog box will open, offering choices of what to do next. Click Cancel. The device image (PDI) for the design will be generated and available at ``$ENC_WS/hw_ws/scu35_prod_base/vivado/environmental_monitoring.runs/impl_1/environmental_monitoring_wrapper.pdi``. However, this PDI does not have the subsystems definitions included yet.

#. When new PDI is done, click on *Open Implemented Design*.

   .. figure:: images/base_vivado/implemented.PNG
     :width: 100%
     :align: center
     :alt: Open Implemented Design

#. Create the XSA.

   * To create the XSA, click *File > Export > Export Hardware*. A window opens. Click Next.

   * Select *Include Device Image*. Click Next.

   .. figure:: images/base_vivado/export.PNG
     :width: 50%
     :align: center
     :alt: Export hardware Options

   * Change the export path to ``$ENC_WS/hw_ws/scu35_prod_base/vivado/environmental_monitoring.runs/impl_1``. Click Next.

   .. figure:: images/base_vivado/export-dir.PNG
     :width: 50%
     :align: center
     :alt: Export Hardware Path

   * Click on *Finish*.

The file ``environmental_monitoring_wrapper.xsa`` will be available in ``$ENC_WS/hw_ws/scu35_prod_base/vivado/environmental_monitoring.runs/impl_1/``.

.. note:: Along with the XSA, all artifacts used by software tools as part of handoff are available in ``$ENC_WS/hw_ws/scu35_prod_base/vivado/environmental_monitoring.runs/impl_1/``. Copy this directory as a backup if you need to regenerate the PDI and XSA files later. This directory includes the PDI file and the BIF file used to generate it.


