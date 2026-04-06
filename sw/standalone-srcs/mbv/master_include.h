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

#ifndef _MI_H_
#define _MI_H_


extern "C" {
#include "xparameters.h"
#include "xstatus.h"
#include "xuartlite.h"
#include <string.h>
#include "xil_printf.h"
#include "xil_io.h"
#include "math.h"
#include "sleep.h"
#include <stdio.h>
#include "platform.h"
#include <xil_printf.h>
#include "PmodRTCC.h"
#include "rtcc_app.h"
#include "sleep.h"
#include "xil_cache.h"
#include "PmodTC1.h"
#include "PmodHYGRO.h" 
#include "xparameters.h"
#include "xil_cache.h"
#include "xil_types.h"
#include "PmodALS.h"


typedef uint8_t u8;

typedef struct RTCC_Time {
   u8 second;
   u8 minute;
   u8 hour;
   u8 ampm;
   u8 day;
   u8 date;
   u8 month;
   u8 year;
} RTCC_Time;

RTCC_Time GetTime( RTCC_Target src);
void SetTime( RTCC_Target dest, RTCC_Time val);
void RTCCInitialize(u8 mode);
void TCGetTemp();
void TCInitialize();
void HygroInitialize();
void ALSInitialize();
void xil_printf_float(float x);
void get_xadc();
}
#endif
