#include <xc.h>

// PIC16F628A CONFIGURATION BITS
#pragma config FOSC = XT
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config MCLRE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config CP = OFF

#define _XTAL_FREQ 4000000

// Digit select lines
#define digit1 RA0
#define digit2 RA1

// Segment output port (a,b,c,d,e,f,g,dp)
#define seg_port PORTB

const unsigned char seg_code[10] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

volatile unsigned char count = 1;
volatile unsigned char units = 1;
volatile unsigned char tens = 0;
volatile unsigned char active_digit = 0;
volatile unsigned int ms_tick = 0;

void __interrupt() ISR(void)
{
    if (T0IF)
    {
        T0IF = 0;
        TMR0 = 6; // ~1ms tick at 4MHz with 1:32 prescaler

        // Turn both digits off before switching segments
        digit1 = 0;
        digit2 = 0;

        // Multiplex one digit per interrupt
        if (active_digit == 0)
        {
            seg_port = seg_code[units];
            digit1 = 1;
            active_digit = 1;
        }
        else
        {
            seg_port = (tens == 0) ? 0x00 : seg_code[tens];
            digit2 = 1;
            active_digit = 0;
        }

        ms_tick++;

        if (ms_tick >= 1000)
        {
            ms_tick = 0;
            count++;

            if (count > 99)
                count = 1;

            units = count % 10;
            tens = count / 10;
        }
    }
}

void main(void)
{
    CMCON = 0x07; // Disable comparators on PIC16F628A

    TRISA = 0x00;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    // Timer0 setup: internal clock, prescaler 1:32
    OPTION_REGbits.T0CS = 0;
    OPTION_REGbits.PSA = 0;
    OPTION_REGbits.PS2 = 1;
    OPTION_REGbits.PS1 = 0;
    OPTION_REGbits.PS0 = 0;

    TMR0 = 6;

    T0IF = 0;
    T0IE = 1;
    GIE = 1;

    while (1)
    {
        // ISR handles multiplexing + counting
    }
}
