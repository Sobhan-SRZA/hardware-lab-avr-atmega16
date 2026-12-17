#include <mega16.h>

// ==========================================
// ATmega16 - Wireless Thermometer Receiver
// Compiler: CodeVisionAVR
// Clock: 8 MHz
// ==========================================

// تنظیمات سخت‌افزاری طبق تصویر پروتئوس:
// PB0-PB6 = سگمنت‌های a تا g (آند مشترک)
// PC0 = انتخاب رقم دهگان (ترانزیستور BC557)
// PC1 = انتخاب رقم یکان (ترانزیستور BC557)
// RXD = PD0

// کدهای نمایش اعداد 0 تا 9 برای سگمنت آند مشترک
flash unsigned char segment_code[10] = {
    0xC0,  // 0
    0xF9,  // 1
    0xA4,  // 2
    0xB0,  // 3
    0x99,  // 4
    0x92,  // 5
    0x82,  // 6
    0xF8,  // 7
    0x80,  // 8
    0x90   // 9
};

volatile unsigned char received_temp = 0;
volatile unsigned char digit_tens = 0;
volatile unsigned char digit_units = 0;
volatile unsigned char display_position = 0;

// ==========================================
// وقفه دریافت UART
// ==========================================
interrupt [USART_RXC] void uart_receive_isr(void) {
    unsigned char status;
    unsigned char data;

    status = UCSRA;
    data = UDR;

    // اگر خطایی در دریافت وجود نداشت
    if ((status & ((1 << FE) | (1 << DOR) | (1 << PE))) == 0) {
        if (data <= 99) {
            received_temp = data;
        }
    }
}

// ==========================================
// وقفه تایمر 0 (هر 1 میلی‌ثانیه)
// برای مالتی پلکس کردن نمایشگرها
// ==========================================
interrupt [TIM0_COMP] void timer0_isr(void) {
    // خاموش کردن هر دو نمایشگر قبل از تغییر سگمنت‌ها
    PORTC |= 0x03;

    if (display_position == 0) {
        // نمایش رقم دهگان
        if (digit_tens == 0) {
            PORTB = 0xFF; // خاموش کردن صفر بی‌ارزش (Leading Zero)
        } else {
            PORTB = segment_code[digit_tens];
        }
        PORTC &= ~(1 << 0); // روشن کردن نمایشگر اول
        display_position = 1;
    } 
    else {
        // نمایش رقم یکان
        PORTB = segment_code[digit_units];
        PORTC &= ~(1 << 1); // روشن کردن نمایشگر دوم
        display_position = 0;
    }
}

// ==========================================
// تابع اصلی
// ==========================================
void main(void) {
    unsigned char temperature;
    unsigned char tens;
    unsigned char units;

    // تنظیم پورت‌ها
    DDRB = 0x7F;  // PB0-PB6 خروجی
    PORTB = 0xFF; // خاموش بودن اولیه سگمنت‌ها
    DDRC |= 0x03; // PC0, PC1 خروجی
    PORTC |= 0x03; // خاموش بودن اولیه ترانزیستورها

    // تنظیمات UART
    UCSRA = 0x00;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UBRRH = 0x00;
    UBRRL = 51; // 9600 Baud @ 8MHz
    UCSRB = (1 << RXCIE) | (1 << RXEN); // فعالسازی وقفه و دریافت

    // تنظیمات تایمر 0 (CTC Mode)
    TCCR0 = 0x00;
    TCNT0 = 0;
    OCR0 = 124; // برای 1ms با کلاک 8MHz و Prescaler 64
    TIFR = (1 << OCF0);
    TIMSK |= (1 << OCIE0);
    TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00); // CTC, Prescaler=64

    // فعالسازی وقفه‌های سراسری
    #asm("sei")

    while (1) {
        // خواندن دما (به صورت اتمیک)
        #asm("cli")
        temperature = received_temp;
        #asm("sei")

        // جدا کردن رقم دهگان و یکان
        tens = temperature / 10;
        units = temperature % 10;

        // آپدیت بافر نمایشگر
        #asm("cli")
        digit_tens = tens;
        digit_units = units;
        #asm("sei")
    }
}