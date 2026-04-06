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

#include "w5500.h"
#include "xil_types.h"
#include "sleep.h"     // usleep()
#include <string.h>

// Compose the control byte: [7:3] BSB, [2] RWB (1=write), [1:0] OM (00=VDM)
static inline uint8_t ctrl_byte(uint8_t bsb, int write) {
    return (uint8_t)((bsb << 3) | (write ? 0x04 : 0x00));
}

static int spi_transfer(W5500 *dev, const uint8_t *tx, uint8_t *rx, size_t len) {
    int status;
    XSpi_SetSlaveSelect(dev->Spi, dev->SlaveSelMask);  // assert SS for this transfer
    status = XSpi_Transfer(dev->Spi, (uint8_t*)tx, rx, (unsigned)len);
    return status == XST_SUCCESS ? XST_SUCCESS : XST_FAILURE;
}

int w5500_attach(W5500 *dev, XSpi *spi, uint8_t slave_sel_mask) {
    if (!dev || !spi) return XST_FAILURE;
    dev->Spi = spi;
    dev->SlaveSelMask = slave_sel_mask;
    return XST_SUCCESS;
}

int w5500_write(W5500 *dev, uint8_t bsb, uint16_t addr, const uint8_t *data, size_t len) {
    if (!dev || !data || len == 0) return XST_FAILURE;
    uint8_t hdr[3] = { (uint8_t)(addr >> 8), (uint8_t)(addr & 0xFF), ctrl_byte(bsb, 1) };
    // Build TX buffer: header + data
    // For small writes we can stack-allocate; for larger, split transfers.
    uint8_t temp[3 + 256];
    if (len <= 256) {
        memcpy(temp, hdr, 3);
        memcpy(temp + 3, data, len);
        return spi_transfer(dev, temp, NULL, 3 + len);
    }
    // Split large payloads
    int s = spi_transfer(dev, hdr, NULL, 3);
    if (s != XST_SUCCESS) return s;
    return spi_transfer(dev, data, NULL, len);
}

int w5500_read(W5500 *dev, uint8_t bsb, uint16_t addr, uint8_t *data, size_t len) {
    if (!dev || !data || len == 0) return XST_FAILURE;
    uint8_t hdr[3] = { (uint8_t)(addr >> 8), (uint8_t)(addr & 0xFF), ctrl_byte(bsb, 0) };
    // TX: header + dummy bytes, RX: throw away 3 header bytes then capture data
    uint8_t temp_tx[3 + 256];
    uint8_t temp_rx[3 + 256];
    if (len <= 256) {
        memcpy(temp_tx, hdr, 3);
        memset(temp_tx + 3, 0, len);
        int s = spi_transfer(dev, temp_tx, temp_rx, 3 + len);
        if (s != XST_SUCCESS) return s;
        memcpy(data, temp_rx + 3, len);
        return XST_SUCCESS;
    }
    int s = spi_transfer(dev, hdr, NULL, 3);
    if (s != XST_SUCCESS) return s;
    memset(temp_tx, 0, sizeof(temp_tx));
    // For larger reads, chunk
    size_t remain = len;
    uint8_t *out = data;
    while (remain) {
        size_t chunk = remain > 256 ? 256 : remain;
        s = spi_transfer(dev, temp_tx, temp_rx, chunk);
        if (s != XST_SUCCESS) return s;
        memcpy(out, temp_rx, chunk);
        out += chunk;
        remain -= chunk;
    }
    return XST_SUCCESS;
}

int w5500_sw_reset(W5500 *dev) {
    // Software reset via MR.RST=1 then wait; MR auto-clears
    uint8_t rst = 0x80;
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_MR, &rst, 1) != XST_SUCCESS) return XST_FAILURE;
    usleep(1000); // 1ms
    return XST_SUCCESS;
}

int w5500_config_network(W5500 *dev, const uint8_t mac[6], const uint8_t ip[4], const uint8_t sub[4], const uint8_t gw[4]) {
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_GAR,  gw, 4) != XST_SUCCESS) return XST_FAILURE;
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_SUBR, sub, 4) != XST_SUCCESS) return XST_FAILURE;
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_SHAR, mac, 6) != XST_SUCCESS) return XST_FAILURE;
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_SIPR, ip, 4) != XST_SUCCESS) return XST_FAILURE;
    // Reasonable retry settings: RTR=2000 (200ms), RCR=8
    if (w5500_write16(dev, W5K_BSB_COMMON, W5K_RTR, 2000) != XST_SUCCESS) return XST_FAILURE;
    uint8_t rcr = 8;
    if (w5500_write(dev, W5K_BSB_COMMON, W5K_RCR, &rcr, 1) != XST_SUCCESS) return XST_FAILURE;
    return XST_SUCCESS;
}

int w5500_wait_link(W5500 *dev, uint32_t timeout_ms) {
    uint8_t phy;
    uint32_t elapsed = 0;
    while (elapsed < timeout_ms) {
        if (w5500_read8(dev, W5K_BSB_COMMON, W5K_PHYCFGR, &phy) != XST_SUCCESS) return XST_FAILURE;
        if (phy & PHYCFGR_LINK) return XST_SUCCESS; // Link up
        usleep(1000);
        elapsed += 1;
    }
    return XST_FAILURE;
}

// Helpers to encode IEEE-754 into big-endian bytes
static inline void put_be32f(uint8_t *dst, float v) {
    union { float f; uint32_t u; } x; x.f = v;
    dst[0] = (uint8_t)(x.u >> 24);
    dst[1] = (uint8_t)(x.u >> 16);
    dst[2] = (uint8_t)(x.u >> 8);
    dst[3] = (uint8_t)(x.u);
}
static inline void put_be64d(uint8_t *dst, double v) {
    union { double d; uint64_t u; } x; x.d = v;
    dst[0] = (uint8_t)(x.u >> 56);
    dst[1] = (uint8_t)(x.u >> 48);
    dst[2] = (uint8_t)(x.u >> 40);
    dst[3] = (uint8_t)(x.u >> 32);
    dst[4] = (uint8_t)(x.u >> 24);
    dst[5] = (uint8_t)(x.u >> 16);
    dst[6] = (uint8_t)(x.u >> 8);
    dst[7] = (uint8_t)(x.u);
}

// --- Socket helpers ---
static int sn_command(W5500 *dev, uint8_t sn, uint8_t cmd) {
    if (w5500_write8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_CR, cmd) != XST_SUCCESS) return XST_FAILURE;
    // Wait for command to auto-clear
    for (int i = 0; i < 2000; ++i) {
        uint8_t v;
        if (w5500_read8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_CR, &v) != XST_SUCCESS) return XST_FAILURE;
        if (v == 0) return XST_SUCCESS;
        usleep(10);
    }
    return XST_FAILURE;
}

int w5500_udp_open(W5500 *dev, uint8_t sn, uint16_t src_port) {
    // Optional: set buffer sizes (leave defaults = 2KB)
    // Configure UDP mode and source port, then OPEN
    if (w5500_write8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_MR, W5K_SnMR_UDP) != XST_SUCCESS) return XST_FAILURE;
    if (w5500_write16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_PORT, src_port) != XST_SUCCESS) return XST_FAILURE;
    if (sn_command(dev, sn, W5K_SnCR_OPEN) != XST_SUCCESS) return XST_FAILURE;
    // Wait for SOCK_UDP
    for (int i = 0; i < 5000; ++i) {
        uint8_t sr;
        if (w5500_read8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_SR, &sr) != XST_SUCCESS) return XST_FAILURE;
        if (sr == W5K_SOCK_UDP) return XST_SUCCESS;
        usleep(1000);
    }
    return XST_FAILURE;
}

int w5500_udp_set_dest(W5500 *dev, uint8_t sn, const uint8_t dest_ip[4], uint16_t dest_port) {
    if (w5500_write(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_DIPR, dest_ip, 4) != XST_SUCCESS) return XST_FAILURE;
    if (w5500_write16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_DPORT, dest_port) != XST_SUCCESS) return XST_FAILURE;
    return XST_SUCCESS;
}

static int sn_wait_tx_free(W5500 *dev, uint8_t sn, uint16_t need, uint32_t timeout_ms) {
    uint32_t elapsed = 0;
    while (elapsed < timeout_ms) {
        uint16_t fsr1, fsr2;
        if (w5500_read16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_TX_FSR, &fsr1) != XST_SUCCESS) return XST_FAILURE;
        usleep(1000);
        if (w5500_read16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_TX_FSR, &fsr2) != XST_SUCCESS) return XST_FAILURE;
        if (fsr1 == fsr2 && fsr2 >= need) return XST_SUCCESS;
        usleep(1000);
        elapsed += 2;
    }
    return XST_FAILURE;
}

int w5500_udp_send(W5500 *dev, uint8_t sn, const uint8_t *buf, uint16_t len, uint32_t timeout_ms) {
    if (sn_wait_tx_free(dev, sn, len, timeout_ms) != XST_SUCCESS) return XST_FAILURE;

    // Read TX write pointer
    uint16_t wr_ptr;
    if (w5500_read16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_TX_WR, &wr_ptr) != XST_SUCCESS) return XST_FAILURE;

    // Write payload into TX buffer at wr_ptr (auto-increment addressing)
    if (w5500_write(dev, W5K_BSB_Sn_TX(sn), wr_ptr, buf, len) != XST_SUCCESS) return XST_FAILURE;

    // Update write pointer
    uint16_t new_wr = wr_ptr + len;  // wrap handled by chip on 16-bit
    if (w5500_write16(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_TX_WR, new_wr) != XST_SUCCESS) return XST_FAILURE;

    // Issue SEND and wait for SENDOK or TIMEOUT
    if (sn_command(dev, sn, W5K_SnCR_SEND) != XST_SUCCESS) return XST_FAILURE;

    uint32_t elapsed = 0;
    while (elapsed < timeout_ms) {
        uint8_t ir;
        if (w5500_read8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_IR, &ir) != XST_SUCCESS) return XST_FAILURE;
        if (ir & W5K_SnIR_SENDOK) {
            // Clear SENDOK
            uint8_t clr = W5K_SnIR_SENDOK;
            (void)w5500_write8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_IR, clr);
            return XST_SUCCESS;
        }
        if (ir & W5K_SnIR_TIMEOUT) {
            // Clear TIMEOUT and fail
            uint8_t clr = W5K_SnIR_TIMEOUT;
            (void)w5500_write8(dev, W5K_BSB_Sn_REG(sn), W5K_Sn_IR, clr);
            return XST_FAILURE;
        }
        usleep(1000);
        elapsed += 1;
    }
    return XST_FAILURE;
}

// New: build & send the extended sensor packet (24 bytes)
//int w5500_udp_send_sensors(W5500 *dev, uint8_t sn,
//                           float temp_degc, float hum_perrh,
//                           float temp_degf, float hygro_temp,
//                           double celsius, uint32_t timeout_ms) {
//    uint8_t payload[24];
//    uint8_t *p = payload;
//   put_be32f(p + 0,  temp_degc);
//    put_be32f(p + 4,  hum_perrh);
//    put_be32f(p + 8,  temp_degf);
//    put_be32f(p + 12, hygro_temp);
//    put_be64d(p + 16, celsius);
//   return w5500_udp_send(dev, sn, payload, sizeof(payload), timeout_ms);
//}

// V2 packet: 24 bytes from above + 1 byte ALS (u8) = 25 bytes
int w5500_udp_send_sensors(W5500 *dev, uint8_t sn,
float temp_degc, float hum_perrh,
float temp_degf, float hygro_temp,
double celsius, uint8_t als_u8,
uint32_t timeout_ms) {
uint8_t payload[25];
put_be32f(payload + 0, temp_degc);
put_be32f(payload + 4, hum_perrh);
put_be32f(payload + 8, temp_degf);
put_be32f(payload + 12, hygro_temp);
put_be64d(payload + 16, celsius);
payload[24] = als_u8; // raw ALS byte
return w5500_udp_send(dev, sn, payload, sizeof(payload), timeout_ms);
}
