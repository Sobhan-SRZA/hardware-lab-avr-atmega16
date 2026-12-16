
#include <mega16.h>
#include <delay.h>

// =================================
// ATmega16 - HC05 Configuration
// F_CPU = 8MHz
// Baud Rate = 9600
// =================================

// UART Initialization
void UART_Init(void)
{
    UBRRH = 0;
    UBRRL = 51;

    // Enable UART Transmitter and Receiver
    UCSRB = (1 << TXEN) | (1 << RXEN);

    // 8 Data Bits, 1 Stop Bit, No Parity
    UCSRC = (1 << URSEL) |
            (1 << UCSZ1) |
            (1 << UCSZ0);
}

// Send one character
void UART_SendChar(char data)
{
    while (!(UCSRA & (1 << UDRE)));

    UDR = data;
}

// Send text
void UART_SendString(char *text)
{
    while (*text)
    {
        UART_SendChar(*text);
        text++;
    }
}

// Send AT command
void HC05_SendCommand(char *command)
{
    UART_SendString(command);

    UART_SendChar('\r');
    UART_SendChar('\n');

    // Wait for module response
    delay_ms(500);
}

// HC05 Configuration
void HC05_Configure(void)
{
    // Enter AT Command Mode
    PORTB.0 = 1;

    delay_ms(1000);

    // Test module
    HC05_SendCommand("AT");

    // Set device name
    HC05_SendCommand("AT+NAME=HC05");

    // Set Slave role
    HC05_SendCommand("AT+ROLE=0");

    // Set connection mode
    HC05_SendCommand("AT+CMODE=1");

    // Set Bluetooth password
    HC05_SendCommand("AT+PSWD=1234");

    // Set UART baud rate
    HC05_SendCommand("AT+UART=9600,0,0");

    delay_ms(1000);

    // Exit AT Command Mode
    PORTB.0 = 0;

    delay_ms(1000);
}

// Main Program
void main(void)
{
    // KEY pin = Output
    DDRB.0 = 1;

    // Set KEY HIGH
    PORTB.0 = 1;

    // Initialize UART
    UART_Init();

    delay_ms(1000);

    // Configure HC05
    HC05_Configure();

    // Normal Bluetooth Data Mode
    while (1)
    {
        UART_SendString("Hello from ATmega16!\r\n");

        delay_ms(1000);

        UART_SendString("HC05 is ready.\r\n");

        delay_ms(1000);
    }
}
