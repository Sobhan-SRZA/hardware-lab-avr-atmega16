#include <mega16.h>
#include <delay.h>
#include <lcd.h> // کتابخانه استاندارد ال‌سی‌دی
#include <stdlib.h>
#include <stdio.h>

// معرفی پورت C به عنوان پورت متصل به ال‌سی‌دی
#asm
.equ __lcd_port = 0x15;
تعریف PORTC برای کتابخانه alcd
#endasm

    char rx_buffer[10];
unsigned char rx_index = 0;

void main(void)
{
    unsigned int temp_val;
    char lcd_buf[16];

    // تنظیمات UART (9600 Baud Rate - 8MHz)
    UCSRA = 0x00;
    UCSRB = (1 << RXEN); // فقط گیرنده فعال باشد
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UBRRH = 0x00;
    UBRRL = 0x33;

    // راه‌اندازی ال‌سی‌دی با 16 ستون با استفاده از کتابخانه
    lcd_init(16);

    // چاپ متن اولیه روی ال‌سی‌دی
    lcd_gotoxy(0, 0);
    lcd_putsf("Temp: ");

    while (1)
    {
        // بررسی دریافت داده جدید
        if (UCSRA & (1 << RXC))
        {
            char received_char = UDR;

            // اگر کاراکتر پایان خط دریافت شد
            if (received_char == '\r' || received_char == '\n')
            {
                rx_buffer[rx_index] = '\0'; // بستن رشته
                temp_val = atoi(rx_buffer); // تبدیل رشته به عدد

                // نمایش دما روی ال‌سی‌دی
                sprintf(lcd_buf, "%d C   ", temp_val);
                lcd_gotoxy(6, 0); // رفتن به ستون 6 خط اول
                lcd_puts(lcd_buf);

                rx_index = 0; // خالی کردن بافر برای دریافت بعدی
            }
            else
            {
                // ذخیره کاراکترهای دریافتی در بافر
                if (rx_index < 9)
                {
                    rx_buffer[rx_index] = received_char;
                    rx_index++;
                }
            }
        }
    }
}