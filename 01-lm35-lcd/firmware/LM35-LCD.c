
/*******************************************************
 * Digital Thermometer
 * Sensor: LM35
 * Microcontroller: ATmega16
 * Display: LCD 16x2
 * Compiler: CodeVisionAVR
 *
 * LM35 -> PA0 / ADC0
 * LCD  -> PORTD
 * ADC Reference -> AVCC (5V)
 *******************************************************/

#include <mega16.h>
#include <delay.h>
#include <alcd.h>
#include <stdio.h>

/* LCD connected to PORTD */
#asm
    .equ __lcd_port = 0x12
#endasm

/* ADC reference: AVCC = 5V */
#define ADC_VREF_TYPE ((1<<REFS0))

/* Read ADC channel */
unsigned int read_adc(unsigned char channel)
{
    /* Select ADC channel and reference voltage */
    ADMUX = (channel & 0x07) | ADC_VREF_TYPE;

    /* Allow input voltage to stabilize */
    delay_us(10);

    /* Clear previous ADC interrupt flag */
    ADCSRA |= (1<<ADIF);

    /* Start ADC conversion */
    ADCSRA |= (1<<ADSC);

    /* Wait for conversion to complete */
    while (!(ADCSRA & (1<<ADIF)))
    {
        ;
    }

    /* Return 10-bit ADC result */
    return ADCW;
}

/* Convert ADC value to Celsius */
unsigned int adc_to_temperature(unsigned int adc_value)
{
    unsigned long result;

    /*
       ADC resolution = 10 bits
       Reference voltage = 5V
       LM35 sensitivity = 10mV / Celsius

       Temperature = ADC * 500 / 1024
    */

    result = ((unsigned long)adc_value * 500UL + 512UL) / 1024UL;

    return (unsigned int)result;
}

void main(void)
{
    unsigned int adc_value;
    unsigned int temperature;

    char lcd_buffer[17];

    /* Configure PORTA as input */
    DDRA = 0x00;
    PORTA = 0x00;

    /* Configure PORTD as output for LCD */
    DDRD = 0xFF;
    PORTD = 0x00;

    /* Initialize ADC */
    ADMUX = ADC_VREF_TYPE;

    ADCSRA =
        (1<<ADEN)  |  /* Enable ADC */
        (0<<ADSC)  |
        (0<<ADATE) |
        (0<<ADIF)  |
        (0<<ADIE)  |
        (1<<ADPS2) |
        (1<<ADPS1) |
        (0<<ADPS0);   /* Prescaler = 64 */

    /* Disable automatic triggering */
    SFIOR = 0x00;

    /* Initialize LCD */
    lcd_init(16);
    lcd_clear();

    /* Initial LCD message */
    lcd_gotoxy(0,0);
    lcd_putsf("Digital Therm.");

    lcd_gotoxy(0,1);
    lcd_putsf("LM35 Sensor");

    delay_ms(1500);
    lcd_clear();

    /* Main program loop */
    while (1)
    {
        /* Read temperature sensor from ADC0 */
        adc_value = read_adc(0);

        /* Convert ADC value to Celsius */
        temperature = adc_to_temperature(adc_value);

        /* Format temperature */
        sprintf(lcd_buffer, "Temp: %3u C", temperature);

        /* Display temperature */
        lcd_gotoxy(0,0);
        lcd_puts(lcd_buffer);

        /* Display sensor information */
        lcd_gotoxy(0,1);
        lcd_putsf("LM35 on ADC0");

        /* Update every 500 milliseconds */
        delay_ms(500);
    }
}
