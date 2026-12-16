#include <mega16.h>
#include <delay.h>
#include <stdio.h>

#define ADC_VREF_TYPE ((0 << REFS1) | (1 << REFS0) | (0 << ADLAR))

unsigned int read_adc(unsigned char adc_input)
{
    ADMUX = adc_input | ADC_VREF_TYPE;
    delay_us(10);
    ADCSRA |= (1 << ADSC);
    while ((ADCSRA & (1 << ADSC)) != 0)
        ;
    return ADCW;
}

void main(void)
{
    unsigned int adc_val;
    unsigned int temperature;
    char str[10];

    UCSRA = 0x00;
    UCSRB = (1 << TXEN);
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UBRRH = 0x00;
    UBRRL = 0x33;

    ADMUX = ADC_VREF_TYPE;
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);

    while (1)
    {
        adc_val = read_adc(0);
        temperature = (adc_val * 500) / 1024;

        sprintf(str, "%d\r", temperature);

        {
            char i = 0;
            while (str[i] != '\0')
            {
                while ((UCSRA & (1 << UDRE)) == 0)
                    ;
                UDR = str[i];
                i++;
            }
        }

        delay_ms(1000);
    }
}