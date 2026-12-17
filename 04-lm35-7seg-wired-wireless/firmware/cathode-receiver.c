#include <mega16.h>
#include <delay.h>

// ==========================================
// ATmega16 - Wireless Thermometer Transmitter
// Compiler: CodeVisionAVR
// Clock: 8 MHz
// ==========================================

// تنظیمات UART برای ارسال
void uart_init(void) {
    UCSRA = 0x00;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0); // 8 bit data
    UBRRH = 0x00;
    UBRRL = 51; // 9600 Baud @ 8MHz
    UCSRB = (1 << TXEN); // فقط فرستنده فعال است
}

// ارسال یک بایت از طریق UART
void uart_tx(unsigned char data) {
    while (!(UCSRA & (1 << UDRE))); // منتظر خالی شدن بافر می‌مانیم
    UDR = data;
}

// تنظیمات ADC برای خواندن LM35
void adc_init(void) {
    // انتخاب ولتاژ مرجع داخلی 2.56 ولت
    ADMUX = (1 << REFS1) | (1 << REFS0) | (0 << MUX0); // کانال ADC0
    // فعال کردن ADC و تنظیم فرکانس (Prescaler = 64 -> 125KHz)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); 
}

// خواندن مقدار ADC
unsigned int adc_read(void) {
    ADCSRA |= (1 << ADSC); // شروع تبدیل
    while (ADCSRA & (1 << ADSC)); // منتظر پایان تبدیل
    return ADCW; // برگرداندن مقدار 10 بیتی
}

void main(void) {
    unsigned int adc_value;
    unsigned char temperature;

    // تنظیم پورت‌ها
    DDRA &= ~(1 << 0); // PA0 به عنوان ورودی (سنسور LM35)
    
    adc_init();
    uart_init();

    while (1) {
        adc_value = adc_read();
        
        // محاسبه دما:
        // ولتاژ مرجع 2.56V و رزولوشن 10 بیت (1024)
        // هر درجه سانتی‌گراد = 10 میلی‌ولت
        // فرمول: (adc_value * 2560mV) / 1024 / 10mV = adc_value / 4
        temperature = adc_value / 4;

        // ارسال دما به گیرنده
        uart_tx(temperature);

        // تاخیر 200 میلی ثانیه (برای اینکه نمایشگر گیرنده پرش نداشته باشد)
        delay_ms(200);
    }
}