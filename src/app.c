#include "app.h"
#include "config.h"
#include "gpio.h"
#include "pins.h"
#include "uart.h"
#include "millis.h"
#include "spi.h"
#include "buzzer.h"
#include "servo.h"
#include <string.h>
#include <util/delay.h>

#define CMD_BUFFER_SIZE 32

static char cmd_buffer[CMD_BUFFER_SIZE];
static unsigned char cmd_index = 0;

static void process_command(const char *cmd)
{
    if (strcmp(cmd, "led on") == 0)
    {
        gpio_pin_high(&LED_PORT, LED_PIN);
        uart_write_string("LED is ON\n");
    }
    else if (strcmp(cmd, "led off") == 0)
    {
        gpio_pin_low(&LED_PORT, LED_PIN);
        uart_write_string("LED is OFF\n");
    }
    else if (strcmp(cmd, "led toggle") == 0)
    {
        gpio_pin_toggle(&LED_PORT, LED_PIN);
        uart_write_string("LED toggled\n");
    }
    else if (strcmp(cmd, "help") == 0)
    {
        uart_write_string("Commands: help, led on, led off, led toggle\n");
    }
    else
    {
        uart_write_string("Unknown command\n");
    }
}

void app_init(void)
{
    gpio_pin_output(&LED_DDR, LED_PIN);
    gpio_pin_low(&LED_PORT, LED_PIN);

    // millis_init();

    uart_init(UART_BAUDRATE);
    uart_write_string("System ready\n");
    uart_write_string("Type: help\n");

    spi_init();

    servo_init();
    buzzer_init();

    
}

void app_run(void)
{
    DDRD |= (1<<PD2);
    PORTD &= ~(1<<PD2);

    while (1)
    {
        // spi_transfer(0b00000001);
        // PORTD |= (1<<PD2);
        // _delay_us(50);
        // PORTD &= ~(1<<PD2);
        // uart_write_string("Sent 00000001 as value!\n");

        // _delay_ms(1000);

        // spi_transfer(0b10000000);
        // PORTD |= (1<<PD2);
        // _delay_us(50);
        // PORTD &= ~(1<<PD2);
        // uart_write_string("Sent 10000000 as value!\n");

        // _delay_ms(1000);

        buzzer_scream();
        servo_close();
        _delay_ms(500);

        servo_open();
        buzzer_quiet();
        _delay_ms(500);
    }
    

    // char c;

    // while (uart_read_char(&c))
    // {
    //     uart_write_char(c);

    //     if (c == '\r' || c == '\n')
    //     {
    //         uart_write_string("\n");

    //         if (cmd_index > 0)
    //         {
    //             cmd_buffer[cmd_index] = '\0';
    //             process_command(cmd_buffer);
    //             cmd_index = 0;
    //         }
    //     }
    //     else
    //     {
    //         if (cmd_index < (CMD_BUFFER_SIZE - 1))
    //         {
    //             cmd_buffer[cmd_index++] = c;
    //         }
    //         else
    //         {
    //             cmd_index = 0;
    //             uart_write_string("\nCommand too long\n");
    //         }
    //     }
    // }
}