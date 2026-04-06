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

set_property PACKAGE_PIN F23 [get_ports CLK_IN1_D_0_clk_p]
set_property IOSTANDARD LVDS [get_ports CLK_IN1_D_0_clk_p]

set_property PACKAGE_PIN V22 [get_ports locked]
set_property IOSTANDARD LVCMOS33 [get_ports locked]

#pmod0
set_property PACKAGE_PIN R4 [get_ports ja_pin1_io]
set_property PACKAGE_PIN R3 [get_ports ja_pin2_io]
set_property PACKAGE_PIN W3 [get_ports ja_pin3_io]
set_property PACKAGE_PIN V3 [get_ports ja_pin4_io]
set_property PACKAGE_PIN U3 [get_ports ja_pin7_io]
set_property PACKAGE_PIN U4 [get_ports ja_pin8_io]
set_property PACKAGE_PIN T6 [get_ports ja_pin9_io]
set_property PACKAGE_PIN R6 [get_ports ja_pin10_io]


set_property IOSTANDARD LVCMOS33 [get_ports ja_pin1_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin2_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin3_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin4_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin7_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin8_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin9_io]
set_property IOSTANDARD LVCMOS33 [get_ports ja_pin10_io]

#pmod1
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin1_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin2_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin3_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin4_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin7_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin8_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin9_io]
set_property IOSTANDARD LVCMOS33 [get_ports jc_pin10_io]

set_property PACKAGE_PIN U1 [get_ports jc_pin1_io]
set_property PACKAGE_PIN T1 [get_ports jc_pin2_io]
set_property PACKAGE_PIN P4 [get_ports jc_pin3_io]
set_property PACKAGE_PIN P5 [get_ports jc_pin4_io]
set_property PACKAGE_PIN P2 [get_ports jc_pin7_io]
set_property PACKAGE_PIN P3 [get_ports jc_pin8_io]
set_property PACKAGE_PIN R1 [get_ports jc_pin9_io]
set_property PACKAGE_PIN P1 [get_ports jc_pin10_io]

#pmod2
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin1_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin2_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin3_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin4_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin7_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin8_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin9_io]
set_property IOSTANDARD LVCMOS33 [get_ports jb_pin10_io]

set_property PACKAGE_PIN AA3 [get_ports jb_pin1_io]
set_property PACKAGE_PIN V2 [get_ports jb_pin2_io]
set_property PACKAGE_PIN U2 [get_ports jb_pin3_io]
set_property PACKAGE_PIN AA1 [get_ports jb_pin4_io]
set_property PACKAGE_PIN Y1 [get_ports jb_pin7_io]
set_property PACKAGE_PIN P6 [get_ports jb_pin8_io]
set_property PACKAGE_PIN N6 [get_ports jb_pin9_io]
set_property PACKAGE_PIN V5 [get_ports jb_pin10_io]

#pmod3
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin1_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin2_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin3_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin4_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin7_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin8_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin9_io]
set_property IOSTANDARD LVCMOS33 [get_ports jd_pin10_io]

set_property PACKAGE_PIN V6 [get_ports jd_pin1_io]
set_property PACKAGE_PIN AD1 [get_ports jd_pin2_io]
set_property PACKAGE_PIN AC1 [get_ports jd_pin3_io]
set_property PACKAGE_PIN AA2 [get_ports jd_pin4_io]
set_property PACKAGE_PIN Y3 [get_ports jd_pin7_io]
set_property PACKAGE_PIN AB1 [get_ports jd_pin8_io]
set_property PACKAGE_PIN AB2 [get_ports jd_pin9_io]
set_property PACKAGE_PIN T4 [get_ports jd_pin10_io]


set_property PACKAGE_PIN AC6 [get_ports usb_uart_rxd]
set_property PACKAGE_PIN AB6 [get_ports usb_uart_txd]
set_property IOSTANDARD LVCMOS33 [get_ports usb_uart_rxd]
set_property IOSTANDARD LVCMOS33 [get_ports usb_uart_txd]

set_property PACKAGE_PIN AA21 [get_ports {led_4bits_tri_o[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {led_4bits_tri_o[0]}]
set_property PACKAGE_PIN Y20 [get_ports {led_4bits_tri_o[1]}]
set_property IOSTANDARD LVCMOS33 [get_ports {led_4bits_tri_o[1]}]
set_property PACKAGE_PIN AA18 [get_ports {led_4bits_tri_o[2]}]
set_property IOSTANDARD LVCMOS33 [get_ports {led_4bits_tri_o[2]}]
set_property PACKAGE_PIN W22 [get_ports {led_4bits_tri_o[3]}]
set_property IOSTANDARD LVCMOS33 [get_ports {led_4bits_tri_o[3]}]


set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin1_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin2_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin3_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin4_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin7_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin8_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin9_io]
set_property IOSTANDARD LVCMOS33 [get_ports Pmod_ALS_pin10_io]
set_property PACKAGE_PIN A10 [get_ports Pmod_ALS_pin1_io]
set_property PACKAGE_PIN D7 [get_ports Pmod_ALS_pin2_io]
set_property PACKAGE_PIN E7 [get_ports Pmod_ALS_pin3_io]
set_property PACKAGE_PIN F9 [get_ports Pmod_ALS_pin4_io]
set_property PACKAGE_PIN G9 [get_ports Pmod_ALS_pin7_io]
set_property PACKAGE_PIN A7 [get_ports Pmod_ALS_pin8_io]
set_property PACKAGE_PIN A8 [get_ports Pmod_ALS_pin9_io]
set_property PACKAGE_PIN H8 [get_ports Pmod_ALS_pin10_io]

set_property PULLTYPE PULLUP [get_ports jc_pin1_io]
set_property PULLTYPE PULLUP [get_ports jc_pin3_io]
set_property PULLTYPE PULLUP [get_ports jc_pin2_io]
set_property PULLTYPE PULLUP [get_ports jc_pin4_io]
set_property PULLTYPE PULLUP [get_ports jc_pin7_io]
set_property PULLTYPE PULLUP [get_ports jc_pin8_io]
set_property PULLTYPE PULLUP [get_ports jc_pin9_io]
set_property PULLTYPE PULLUP [get_ports jc_pin10_io]
set_property PULLTYPE PULLUP [get_ports ja_pin1_io]
set_property PULLTYPE PULLUP [get_ports ja_pin2_io]
set_property PULLTYPE PULLUP [get_ports ja_pin3_io]
set_property PULLTYPE PULLUP [get_ports ja_pin4_io]
set_property PULLTYPE PULLUP [get_ports ja_pin7_io]
set_property PULLTYPE PULLUP [get_ports ja_pin8_io]
set_property PULLTYPE PULLUP [get_ports ja_pin9_io]
set_property PULLTYPE PULLUP [get_ports ja_pin10_io]

set_property IOSTANDARD LVCMOS33 [get_ports {spi_rtl_ss_io[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports spi_rtl_io0_io]
set_property IOSTANDARD LVCMOS33 [get_ports spi_rtl_io1_io]
set_property IOSTANDARD LVCMOS33 [get_ports spi_rtl_sck_io]
set_property PACKAGE_PIN AA4 [get_ports {spi_rtl_ss_io[0]}]
set_property PACKAGE_PIN Y4 [get_ports spi_rtl_sck_io]
set_property PACKAGE_PIN V4 [get_ports spi_rtl_io0_io]
set_property PACKAGE_PIN W4 [get_ports spi_rtl_io1_io]
set_property C_CLK_INPUT_FREQ_HZ 300000000 [get_debug_cores dbg_hub]
set_property C_ENABLE_CLK_DIVIDER false [get_debug_cores dbg_hub]
set_property C_USER_SCAN_CHAIN 1 [get_debug_cores dbg_hub]
connect_debug_port dbg_hub/clk [get_nets clk]
