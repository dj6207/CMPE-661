/******************************************************************************
*
* Copyright (C) 2009 - 2014 Xilinx, Inc.  All rights reserved.
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in
* all copies or substantial portions of the Software.
*
* Use of the Software is limited solely to applications:
* (a) running on a Xilinx device, or
* (b) that interact with a Xilinx device through a bus or interconnect.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
* XILINX  BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
* WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF
* OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*
* Except as contained in this notice, the name of the Xilinx shall not be used
* in advertising or otherwise to promote the sale, use or other dealings in
* this Software without prior written authorization from Xilinx.
*
******************************************************************************/

/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

/*

#include "stdio.h"
#include "xgpio.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "platform.h"

#include "xtime_l.h"

#define TIMER_LOAD_VALUE 0xFFFFFFFF

#define printf xil_printf

#define GPIO_DEVICE_ID_LED XPAR_AXI_GPIO_0_DEVICE_ID
#define LED_CHANNEL 1

#define GPIO_DEVICE_ID_SW XPAR_AXI_GPIO_1_DEVICE_ID
#define SW_CHANNEL 1

int main(void)
{
    printf("-- Entering main() -- \r\n");

    XGpio GpioLED;
    XGpio GpioSW;
    int status, statusAll = 1;

    status = XGpio_Initialize(&GpioLED, GPIO_DEVICE_ID_LED);
    if(status != XST_SUCCESS){
        statusAll = 0;
        printf("LEDs initialization failure! \r\n");
    }
    else{
        XGpio_SetDataDirection(&GpioLED, LED_CHANNEL, 0x00);
        printf("LEDs initialization success! \r\n");
    }

    status = XGpio_Initialize(&GpioSW, GPIO_DEVICE_ID_SW);
    if(status != XST_SUCCESS){
        statusAll = 0;
        printf("Switches initialization failure! \r\n");
    }
    else{
        XGpio_SetDataDirection(&GpioSW, SW_CHANNEL, 0xff);
        printf("SWITCHES initialization success! \r\n");
    }

    int i, SW_check;
    int count = 0;
    XTime time;
    unsigned int cycles, cycles1, cycles2, cycles3;

    // Load and start the timer
    XTime_SetTime(0);
	int whole, fract;
	float xx;

	if(statusAll){
		while(1){
			XTime_SetTime(0);
			printf("--------------------------------------------------------------------------------\r\n");

			XTime_GetTime(&time);
			cycles1 = time;
			printf("Cycles loop 1 - %10d \r\n", cycles1);

			SW_check = XGpio_DiscreteRead(&GpioSW, 1);
			printf("\nDIP switches status %x \r\n", SW_check);
			XGpio_DiscreteWrite(&GpioLED, 1, count);

			for(i=0; i<99999; i++);
			XTime_GetTime(&time);
			cycles2 = time;
			printf("Cycles loop 2 - %10d \r\n", cycles2);

			for(i=0; i<99999; i++);
			count++;

			XTime_GetTime(&time);
			cycles3 = time;
			printf("Cycles loop 3 - %10d \r\n", cycles3);

			cycles = cycles1 + cycles2 + cycles3;
			printf("--------------------------------------------------------------------------------\r\n");
			printf("Profiling \r\n");

			xx = (float)cycles1/cycles;  whole = xx;  fract = (xx-whole)*1000;
			printf("Start    - cycles1 - %d.%3d\r\n", whole, fract);

			xx = (float)cycles2/cycles;  whole = xx;  fract = (xx-whole)*1000;
			printf("Start    - cycles2 - %d.%3d\r\n", whole, fract);

			xx = (float)cycles3/cycles;  whole = xx;  fract = (xx-whole)*1000;
			printf("Start    - cycles3 - %d.%3d\r\n", whole, fract);

			printf("--------------------------------------------------------------------------------\r\n");
			for(i=0; i<99999999; i++);
		}
	}

printf(" -- exiting main() -- \r\n");
return 0;
}
*/

/*
#include "stdio.h"
#include "xgpio.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "platform.h"

#include "xscutimer.h"

#define TIMER_LOAD_VALUE 0xFFFFFFFF

#define printf xil_printf

#define GPIO_DEVICE_ID_LED XPAR_AXI_GPIO_0_DEVICE_ID
#define LED_CHANNEL 1

#define GPIO_DEVICE_ID_SW XPAR_AXI_GPIO_1_DEVICE_ID
#define SW_CHANNEL 1

int main(void)
{
    printf("-- Entering main() -- \r\n");

    XGpio GpioLED;
    XGpio GpioSW;
    int status, statusAll = 1;

    int count = 0;
    XScuTimer Timer;
    XScuTimer_Config *TMRConfigPtr;

    unsigned int cycles, cycles1, cycles2, cycles3;

    // Timer initialization
    TMRConfigPtr = XScuTimer_LookupConfig(XPAR_XSCUTIMER_0_DEVICE_ID);
    XScuTimer_CfgInitialize(&Timer, TMRConfigPtr, TMRConfigPtr->BaseAddr);
    XScuTimer_SelfTest(&Timer);

    // Load the timer
    XScuTimer_LoadTimer(&Timer, TIMER_LOAD_VALUE);

    // Start the timer
    XScuTimer_Start(&Timer);

    status = XGpio_Initialize(&GpioLED, GPIO_DEVICE_ID_LED);
    if(status != XST_SUCCESS){
        statusAll = 0;
        printf("LEDs initialization failure! \r\n");
    }
    else{
        XGpio_SetDataDirection(&GpioLED, LED_CHANNEL, 0x00);
        printf("LEDs initialization success! \r\n");
    }

    status = XGpio_Initialize(&GpioSW, GPIO_DEVICE_ID_SW);
    if(status != XST_SUCCESS){
        statusAll = 0;
        printf("Switches initialization failure! \r\n");
    }
    else{
        XGpio_SetDataDirection(&GpioSW, SW_CHANNEL, 0xff);
        printf("SWITCHES initialization success! \r\n");
    }

    int i, SW_check;

    int whole, fract;
    float xx;

    if(statusAll){
        while(1){
            XScuTimer_LoadTimer(&Timer, TIMER_LOAD_VALUE);
            XScuTimer_Start(&Timer);

            printf("--------------------------------------------------------------------------------\r\n");

            cycles1 = TIMER_LOAD_VALUE - XScuTimer_GetCounterValue(&Timer);
            printf("Cycles loop 1 - %10d \r\n", cycles1);

            SW_check = XGpio_DiscreteRead(&GpioSW, 1);
            printf("\nDIP switches status %x \r\n", SW_check);
            XGpio_DiscreteWrite(&GpioLED, 1, count);

            for(i=0; i<99999999; i++);
            cycles2 = TIMER_LOAD_VALUE - XScuTimer_GetCounterValue(&Timer);
            printf("Cycles loop 2 - %10d\r\n", cycles2);

            for(i=0; i<99999999; i++);
            count++;

            cycles3 = TIMER_LOAD_VALUE - XScuTimer_GetCounterValue(&Timer);
            printf("Cycles loop 3 - %10d \r\n", cycles3);

            cycles = cycles1 + cycles2 + cycles3;
            printf("--------------------------------------------------------------------------------\r\n");
            printf("Profiling\r\n");

            xx = (float)cycles1/cycles;  whole = xx;  fract = (xx-whole)*1000;
            printf("Start    - cycles1 - %d.%3d\r\n", whole, fract);

            xx = (float)cycles2/cycles;  whole = xx;  fract = (xx-whole)*1000;
            printf("Start    - cycles2 - %d.%3d\r\n", whole, fract);

            xx = (float)cycles3/cycles;  whole = xx;  fract = (xx-whole)*1000;
            printf("Start    - cycles3 - %d.%3d\r\n", whole, fract);

            printf("Start    - cycles3 - %d.%3d\r\n", whole, fract);
            printf("--------------------------------------------------------------------------------\r\n");

            for(i=0; i<99999999; i++);
        }
    }

printf(" -- exiting main() -- \r\n");
return 0;
}
*/

#include "stdio.h"
#include "platform.h"
#include "xil_printf.h"
#include <stdint.h>

#define printf xil_printf

static uint8_t lfsr8_step(uint8_t state)
{
    uint8_t fb = (state >> 7) & 0x1;

    uint8_t s0 = (state >> 0) & 0x1;
    uint8_t s1 = (state >> 1) & 0x1;
    uint8_t s2 = (state >> 2) & 0x1;
    uint8_t s3 = (state >> 3) & 0x1;
    uint8_t s4 = (state >> 4) & 0x1;
    uint8_t s5 = (state >> 5) & 0x1;
    uint8_t s6 = (state >> 6) & 0x1;

    uint8_t n0 = fb;
    uint8_t n1 = s0 ^ fb;
    uint8_t n2 = s1 ^ fb;
    uint8_t n3 = s2;
    uint8_t n4 = s3;
    uint8_t n5 = s4;
    uint8_t n6 = s5 ^ fb;
    uint8_t n7 = s6;

    return (uint8_t)((n0 << 0) | (n1 << 1) | (n2 << 2) | (n3 << 3) |
                     (n4 << 4) | (n5 << 5) | (n6 << 6) | (n7 << 7));
}

static void print_state_bin(uint8_t state)
{
    for (int i = 0; i < 8; i++) {
        printf("%d", (state >> i) & 0x1);
    }
}

int main(void)
{
    init_platform();

    uint8_t seed  = 0xB2;
    uint8_t state = seed;

    if (state == 0) {
        printf("Seed must be non-zero (all-zero state locks an LFSR).\r\n");
        cleanup_platform();
        return 0;
    }

    printf("8-bit LFSR sequence (state shown as s0..s7):\r\n");
    printf("index  state      hex   fb(out)\r\n");
    printf("-----  --------  ------ --------\r\n");

    unsigned int k = 0;
    do {
        uint8_t fb = (state >> 7) & 0x1;

        printf("%5u  ", k);
        print_state_bin(state);
        printf("  0x%02X    %d\r\n", state, fb);

        state = lfsr8_step(state);
        k++;

        if (k > 255) break;

    } while (state != seed);

    printf("\r\nPeriod length (excluding repeated seed) = %u\r\n", k);

    cleanup_platform();
    return 0;
}




