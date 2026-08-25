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

#ifndef W5500_H
#define W5500_H

#include <stdint.h>
#include <stddef.h>
#include "xspi.h"

#ifdef __cplusplus
extern "C" {
#endif

// --- W5500 constants (from datasheet) ---
// Common register block addresses
#define W5K_MR          0x0000  // Mode register
#define W5K_GAR         0x0001  // Gateway 4B
#define W5K_SUBR        0x0005  // Subnet 4B
#define W5K_SHAR        0x0009  // MAC 6B
#define W5K_SIPR        0x000F  // Source IP 4B
#define W5K_IR          0x0015  // Interrupt
#define W5K_IMR         0x0016  // Interrupt mask
#define W5K_RTR         0x0019  // Retry time (2B, unit 100us)
#define W5K_RCR         0x001B  // Retry count (1B)
#define W5K_PHYCFGR     0x002E  // PHY config
#define W5K_VERSIONR    0x0039  // Chip version (should be 0x04 for W5500)

// PHYCFGR bits
#define PHYCFGR_LINK    (1u << 0)

// Block Select (BSB) encodings in control byte [7:3]
#define W5K_BSB_COMMON      0x00
#define W5K_BSB_Sn_REG(n)   (0x01 + ((n) << 2))
#define W5K_BSB_Sn_TX(n)    (0x02 + ((n) << 2))
#define W5K_BSB_Sn_RX(n)    (0x03 + ((n) << 2))

// Socket n register offsets
#define W5K_Sn_MR       0x0000
#define W5K_Sn_CR       0x0001
#define W5K_Sn_IR       0x0002
#define W5K_Sn_SR       0x0003
#define W5K_Sn_PORT     0x0004  // 2B
#define W5K_Sn_DHAR     0x0006  // 6B
#define W5K_Sn_DIPR     0x000C  // 4B
#define W5K_Sn_DPORT    0x0010  // 2B
#define W5K_Sn_MSSR     0x0012  // 2B (TCP)
#define W5K_Sn_TOS      0x0015
#define W5K_Sn_TTL      0x0016
#define W5K_Sn_RXBUF_SIZE 0x001E
#define W5K_Sn_TXBUF_SIZE 0x001F
#define W5K_Sn_TX_FSR   0x0020  // 2B
#define W5K_Sn_TX_RD    0x0022  // 2B
#define W5K_Sn_TX_WR    0x0024  // 2B
#define W5K_Sn_RX_RSR   0x0026  // 2B
#define W5K_Sn_RX_RD    0x0028  // 2B
#define W5K_Sn_RX_WR    0x002A  // 2B
#define W5K_Sn_IMR      0x002C
#define W5K_Sn_FRAG     0x002D  // 2B
#define W5K_Sn_KPALVTR  0x002F

// Sn_MR protocol bits
#define W5K_SnMR_CLOSE  0x00
#define W5K_SnMR_TCP    0x01
#define W5K_SnMR_UDP    0x02
#define W5K_SnMR_MACRAW 0x04  // S0 only
#define W5K_SnMR_MULTI  0x80  // multicast enable (UDP)

// Sn_CR commands
#define W5K_SnCR_OPEN       0x01
#define W5K_SnCR_LISTEN     0x02
#define W5K_SnCR_CONNECT    0x04
#define W5K_SnCR_DISCON     0x08
#define W5K_SnCR_CLOSE      0x10
#define W5K_SnCR_SEND       0x20
#define W5K_SnCR_SEND_MAC   0x21
#define W5K_SnCR_SEND_KEEP  0x22
#define W5K_SnCR_RECV       0x40

// Sn_SR states
#define W5K_SOCK_CLOSED     0x00
#define W5K_SOCK_INIT       0x13
#define W5K_SOCK_LISTEN     0x14
#define W5K_SOCK_ESTABLISHED 0x17
#define W5K_SOCK_UDP        0x22
#define W5K_SOCK_MACRAW     0x42

// Sn_IR bits (write-1-to-clear)
#define W5K_SnIR_CON        (1u << 0)
#define W5K_SnIR_DISCON     (1u << 1)
#define W5K_SnIR_RECV       (1u << 2)
#define W5K_SnIR_TIMEOUT    (1u << 3)
#define W5K_SnIR_SENDOK     (1u << 4)

// Driver struct
typedef struct {
    XSpi *Spi;             // Pointer to initialized XSpi instance (AXI Quad SPI)
    uint8_t SlaveSelMask;  // Chip-select mask to select the W5500 (e.g., 0x01 for SS0)
} W5500;

// --- API ---
int w5500_attach(W5500 *dev, XSpi *spi, uint8_t slave_sel_mask);

// Low-level R/W helpers
int w5500_write(W5500 *dev, uint8_t bsb, uint16_t addr, const uint8_t *data, size_t len);
int w5500_read(W5500 *dev, uint8_t bsb, uint16_t addr, uint8_t *data, size_t len);

// Convenience single-byte/word accessors
static inline int w5500_write8(W5500 *dev, uint8_t bsb, uint16_t addr, uint8_t v) {
    return w5500_write(dev, bsb, addr, &v, 1);
}
static inline int w5500_write16(W5500 *dev, uint8_t bsb, uint16_t addr, uint16_t v) {
    uint8_t b[2] = { (uint8_t)(v >> 8), (uint8_t)(v & 0xFF) }; return w5500_write(dev, bsb, addr, b, 2);
}
static inline int w5500_read8(W5500 *dev, uint8_t bsb, uint16_t addr, uint8_t *v) {
    return w5500_read(dev, bsb, addr, v, 1);
}
static inline int w5500_read16(W5500 *dev, uint8_t bsb, uint16_t addr, uint16_t *v) {
    uint8_t b[2]; int s = w5500_read(dev, bsb, addr, b, 2); *v = ((uint16_t)b[0] << 8) | b[1]; return s;
}

// Chip-level setup
int w5500_sw_reset(W5500 *dev);
int w5500_config_network(W5500 *dev, const uint8_t mac[6], const uint8_t ip[4], const uint8_t sub[4], const uint8_t gw[4]);
int w5500_wait_link(W5500 *dev, uint32_t timeout_ms);

// Socket helpers (UDP)
int w5500_udp_open(W5500 *dev, uint8_t sn, uint16_t src_port);
int w5500_udp_set_dest(W5500 *dev, uint8_t sn, const uint8_t dest_ip[4], uint16_t dest_port);
int w5500_udp_send(W5500 *dev, uint8_t sn, const uint8_t *buf, uint16_t len, uint32_t timeout_ms);

// Your requested helper: send 16-bit temperature & humidity (big-endian order)
static inline int w5500_udp_send_temp_humidity(W5500 *dev, uint8_t sn, uint16_t temp, uint16_t humidity, uint32_t timeout_ms) {
    uint8_t payload[4] = { (uint8_t)(temp >> 8), (uint8_t)temp, (uint8_t)(humidity >> 8), (uint8_t)humidity };
    return w5500_udp_send(dev, sn, payload, sizeof(payload), timeout_ms);
}

// --- New: send extended sensor packet ---
// Payload layout (big-endian / network order, IEEE-754):
//   float temp_degc
//   float hum_perrh
//   float temp_degf
//   float hygro_temp
//   double celsius
int w5500_udp_send_sensors(W5500 *dev, uint8_t sn,
                           float temp_degc, float hum_perrh,
                           float temp_degf, float hygro_temp,
                           double celsius, uint8_t als_u8,
                           uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif // W5500_H
