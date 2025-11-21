#include <stdint.h>
#include "tm4c123gh6pm.h"

// Function Prototypes
void UART0_Init(void);
void UART1_Init(void);
void UART2_Init(void);

void UART0_SendChar(char c);
void UART0_SendString(char *s);

void UART1_SendString(char *s);

void UART2_SendChar(char c);
void UART2_SendString(char *s);

int main(void)
{
    UART0_Init();  // PC terminal
    UART1_Init();  // GSM (SIM900)
    UART2_Init();  // ESP32

    UART0_SendString("System Started\r\n");
    UART0_SendString("Initializing GSM...\r\n");

    // GSM AT Commands
    UART1_SendString("AT\r\n");
    UART1_SendString("AT+CMGF=1\r\n");
    UART1_SendString("AT+CNMI=1,2,0,0,0\r\n");

    UART0_SendString("Waiting for SMS...\r\n");

    while(1)
    {
        // Read from GSM (UART1)
        if(!(UART1_FR_R & 0x10))   // RXFE = 0 => data available
        {
            char c = UART1_DR_R;  // read GSM data

            UART0_SendChar(c);   // send to PC
            UART2_SendChar(c);   // send to ESP32
        }
    }
}


//-------------------------------------------
// UART0: PA0 = RX, PA1 = TX
//-------------------------------------------
void UART0_Init(void)
{
    SYSCTL_RCGCUART_R |= 0x01;
    SYSCTL_RCGCGPIO_R |= 0x01;

    GPIO_PORTA_AFSEL_R |= 0x03;
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & ~0xFF) | 0x11;
    GPIO_PORTA_DEN_R |= 0x03;

    UART0_CTL_R &= ~0x01;
    UART0_IBRD_R = 104;
    UART0_FBRD_R = 11;
    UART0_LCRH_R = 0x70;
    UART0_CTL_R = 0x301;
}

void UART0_SendChar(char c)
{
    while(UART0_FR_R & 0x20);
    UART0_DR_R = c;
}

void UART0_SendString(char *s)
{
    while(*s) UART0_SendChar(*s++);
}


//-------------------------------------------
// UART1: PB0 = RX, PB1 = TX  (GSM)
//-------------------------------------------
void UART1_Init(void)
{
    SYSCTL_RCGCUART_R |= 0x02;
    SYSCTL_RCGCGPIO_R |= 0x02;

    GPIO_PORTB_AFSEL_R |= 0x03;
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & ~0xFF) | 0x11;
    GPIO_PORTB_DEN_R |= 0x03;

    UART1_CTL_R &= ~1;
    UART1_IBRD_R = 104;
    UART1_FBRD_R = 11;
    UART1_LCRH_R = 0x70;
    UART1_CTL_R = 0x301;
}

void UART1_SendString(char *s)
{
    while(*s)
    {
        while(UART1_FR_R & 0x20);
        UART1_DR_R = *s++;
    }
}


//-------------------------------------------
// UART2: PD6 = RX, PD7 = TX   (ESP32)
//-------------------------------------------
void UART2_Init(void)
{
    SYSCTL_RCGCUART_R |= (1 << 2);    // Enable UART2
    SYSCTL_RCGCGPIO_R |= (1 << 3);    // Enable Port D

    // Unlock PD7
    GPIO_PORTD_LOCK_R = 0x4C4F434B;
    GPIO_PORTD_CR_R |= (1 << 7);

    GPIO_PORTD_AFSEL_R |= (1 << 6) | (1 << 7);
    GPIO_PORTD_PCTL_R = (GPIO_PORTD_PCTL_R & ~0xFF000000) | 0x11000000;
    GPIO_PORTD_DEN_R |= (1 << 6) | (1 << 7);

    UART2_CTL_R &= ~1;
    UART2_IBRD_R = 104;
    UART2_FBRD_R = 11;
    UART2_LCRH_R = 0x70;
    UART2_CTL_R = 0x301;
}

void UART2_SendChar(char c)
{
    while(UART2_FR_R & 0x20);
    UART2_DR_R = c;
}

void UART2_SendString(char *s)
{
    while(*s) UART2_SendChar(*s++);
}
