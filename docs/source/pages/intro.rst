.. _intro:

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
  


Introduction
============

The SCU35 Environmental Monitoring design demonstrates how to create a system that monitors and records the
environment it operates within.

The design consists of a baseline Vivado design, Vitis software, and Python scripts.

Features
********

* Subsystem definitions

  * MicroBlaze V RISC-V microcontroller solution

  * Several Pmod Interfaces connected to different environmental sensors

* Python scripts to log output from the SCU35 Board

* Vitis standalone application development to provide remote control of the applications

* Supports platforms:

  * `SCU35 Evaluation Board <https://www.amd.com/en/products/adaptive-socs-and-fpgas/evaluation-boards/scu35.html>`__


Hardware Design
***************

The base design uses a MicroBlaze RISC-V configured as a microcontroller, connected to an AXI UART. This UART is used to
receive commands from the host PC running the Python applications. Connected to the MicroBlaze V processor system using AXI
are several Pmods and an Ethernet Wizard Click.

* `Pmod Hygro <https://digilent.com/shop/pmod-hygro-digital-humidity-and-temperature-sensor>`__ - Humidity and temperature sensing
* `Pmod RTCC <https://digilent.com/shop/pmod-rtcc-real-time-clock-calendar>`__ - Real-time clock
* `Pmod TC1 <https://digilent.com/shop/pmod-tc1-k-type-thermocouple-module-with-wire>`__ - Thermocouple temperature sensor
* `Pmod ALS <https://digilent.com/shop/pmod-als-ambient-light-sensor/>`__ - Ambient light sensor
* `ETH WIZ Click <https://www.mikroe.com/eth-wiz-click>`__ - SPI-to-Ethernet click board

.. figure:: images/intro/overall_design.PNG
    :width: 75%
    :align: center
    :alt: System Design Block Diagram


Software Stack
**************

This section lists the software pieces involved in demonstrating the design features.

+----------------------+----------------+------------------------------------------------------------------+
|  Software            |  Processor     | Function with respect to design use cases                        |
+======================+================+==================================================================+
|  Standalone App      |  MicroBlaze V  | Application software to communicate with the host PC             |
|                      |                | to collect environmental sensor data                             |
+----------------------+----------------+------------------------------------------------------------------+

.. note:: The MicroBlaze V application is designed to execute from BRAM contained within the SCU35.

Package
*******

The reference design package contains two parts:

* Binaries

  * Pre-built binary: This is a BIN file that can be programmed into the QSPI memory.


* Sources

  * Sources and build scripts to build hardware, software and documentation.

  * Available in the `scu35-environmental-monitoring-design v2025.2 repository <https://github.com/Xilinx/scu35-environmental-monitoring-design/tree/v2025.2>`__


Binaries
--------
The design provides a precompiled binary.

It has the following contents:

* BIN file for QSPI programming.

Sources
-------

Sources for the design are available in the git repository.
It provides:

* Sources for the hardware design

* Sources for the standalone MicroBlaze application

* Sources for the documentation

* Makefiles and scripts to build all the sources

Clone the git repository for the current release tag.

::

  # Create and move to directory where the source repository is to be cloned
  mkdir -p <target directory>
  cd <target directory>

  # clone and switch to current release tag (v2025.2)
  git clone https://github.com/Xilinx/scu35-environmental-monitoring-design.git
  cd scu35-environmental-monitoring-design
  git checkout v2025.2

From the cloned area, run ``make help`` to see various build options.

The repository directory structure is as follows::

 scu35-environmental-monitoring-design
 ├── docs                   # Documentation sources
 ├── hw
 │   ├── ip_repo
 │   ├── Makefile           # Hardware Makefile
 │   ├── scu35_prod_base    # sources for each variants
 ├── LICENSE
 ├── Makefile               # Top level Makefile
 ├── README.md
 ├── prebuilt               # QSPI Programming file
 ├── script                 # Build and configure scripts
 └── sw
     ├── Makefile           # Software Makefile
     ├── scripts            # Script to configure or build
     ├── standalone-srcs    # Rpu application sources



Licenses
********

The design includes files licensed by AMD and third parties under the terms
of the GNU General Public License, GNU Lesser General Public License,
BSD License, MIT License, and other licenses.

You are solely responsible for checking any files you
use for notices and licenses and for complying with any terms applicable to your
use of the design or any third-party files supplied with the design.


