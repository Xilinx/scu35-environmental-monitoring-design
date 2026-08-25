/*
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
  # FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  # AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  # LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  # OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
  # THE SOFTWARE.
*/

#include <stdio.h>
#include "xparameters.h"
#include "xspi.h"
#include "xil_printf.h"
#include "w5500.h" 

#include "master_include.h"

#define SET_RTCC 1


// Adjust these to your HW design
#ifndef SPI_DEVICE_ID
#define SPI_DEVICE_ID XPAR_AXI_QUAD_SPI_0_BASEADDR // AXI Quad SPI instance
#endif
#define W5500_SS_MASK 0x01 // SS0


static XSpi Spi;


extern PmodRTCC rtcc;
extern PmodHYGRO HygroDevice;
extern PmodTC1 TCDevice;
extern PmodALS ALS;

static int init_spi(XSpi *spi) {
  XSpi_Config *cfg = XSpi_LookupConfig(SPI_DEVICE_ID);
  if (!cfg) return XST_FAILURE;
  if (XSpi_CfgInitialize(spi, cfg, cfg->BaseAddress) != XST_SUCCESS) return XST_FAILURE;


  // Master mode, manual chip-select; default CPOL/CPHA gives Mode 0 on AXI Quad SPI
  unsigned opts = XSP_MASTER_OPTION | XSP_MANUAL_SSELECT_OPTION;
  if (XSpi_SetOptions(spi, opts) != XST_SUCCESS) return XST_FAILURE;


  XSpi_Start(spi);
  XSpi_IntrGlobalDisable(spi); // polled mode
  return XST_SUCCESS;
}


int main(void) {
  xil_printf("W5500 UDP demo (temp+humidity)\r\n");


  if (init_spi(&Spi) != XST_SUCCESS) {
    xil_printf("SPI init failed\r\n");
    return XST_FAILURE;
  }


  W5500 eth = {0};
  w5500_attach(&eth, &Spi, W5500_SS_MASK);


  if (w5500_sw_reset(&eth) != XST_SUCCESS) {
    xil_printf("W5500 reset failed\r\n");
    return XST_FAILURE;
  }


  // --- Set your network parameters here ---
  const uint8_t MAC[6] = {0x02,0x00,0x00,0x00,0x00,0x01};
  const uint8_t IP [4] = {192,168,1,50};
  const uint8_t SUB[4] = {255,255,255,0};
  const uint8_t GW [4] = {192,168,1,1};


  if (w5500_config_network(&eth, MAC, IP, SUB, GW) != XST_SUCCESS) {
    xil_printf("Network config failed\r\n");
    return XST_FAILURE;
  }


  if (w5500_wait_link(&eth, 5000) != XST_SUCCESS) {
    xil_printf("PHY link down\r\n");
    // continue anyway; maybe link comes up later
  }


  // Open UDP socket 0 on source port 4000
  const uint8_t SN = 0;
  if (w5500_udp_open(&eth, SN, 4000) != XST_SUCCESS) {
    xil_printf("UDP open failed\r\n");
    return XST_FAILURE;
  }


  // Set destination (receiver) of the UDP datagrams
  const uint8_t DST_IP[4] = {192,168,1,100};
  const uint16_t DST_PORT = 5000;
  if (w5500_udp_set_dest(&eth, SN, DST_IP, DST_PORT) != XST_SUCCESS) {
    xil_printf("Set dest failed\r\n");
    return XST_FAILURE;
  }


  // Example: send temp/humidity every second
  uint16_t temp = 2534; // e.g. 25.34 C scaled by 100
  uint16_t humid = 4567; // e.g. 45.67 %RH scaled by 100


  TCInitialize();
  RTCCInitialize(SET_RTCC);
  HygroInitialize();
  ALSInitialize() ;

  while (1) {
    // Read your sensors
    float hum_perrh   = HYGRO_getHumidity(&HygroDevice);
    float hygro_temp  = HYGRO_getTemperature(&HygroDevice);
    double celsius    = TC1_getTemp(&TCDevice);
    float temp_degc   = (float)celsius;
    float temp_degf   = temp_degc * 9.0f/5.0f + 32.0f;
    uint8_t als = ALS_read(&ALS);

    if (w5500_udp_send_sensors(&eth, SN, temp_degc, hum_perrh, temp_degf, hygro_temp, celsius, als, 2000) == XST_SUCCESS) {
      xil_printf("Sent: TdegC=%0.3f, RH=%0.3f, TdegF=%0.3f, HygroT=%0.3f, C(double)=%0.3f",
		 temp_degc, hum_perrh, temp_degf, hygro_temp, celsius);
    } else {
      xil_printf("SEND failed (timeout or ARP fail)");
    }
    usleep(1000000); // 1s
  }


  return 0;
}
