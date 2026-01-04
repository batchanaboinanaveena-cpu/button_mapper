//button mapper.c
#include <LPC214x.h>
#include <stdint.h>

/* LED pins */
#define LED1 (1 << 4)   // P0.4
#define LED2 (1 << 5)   // P0.5
#define LED3 (1 << 6)   // P0.6

/* Button pins */
#define BTN1 (1 << 16)  // P1.16
#define BTN2 (1 << 17)  // P1.17
#define BTN3 (1 << 18)  // P1.18
#define MAP_SIZE (sizeof(button_map) / sizeof(ButtonMapEntry))
void action_toggle_led1(void);
void action_blink_led2(void);
void action_all_leds_off(void);
void button_mapper_poll(void);
typedef void (*action_func_t)(void);

typedef struct
{
    uint32_t button_pin;
    action_func_t action;
} ButtonMapEntry;
ButtonMapEntry button_map[] =
         {{ BTN1, action_toggle_led1 },
          { BTN2, action_blink_led2 },
          { BTN3, action_all_leds_off }};

//#define MAP_SIZE (sizeof(button_map) / sizeof(ButtonMapEntry))
int main(void)
{
    /* Configure LEDs as output */
    IODIR0 |= LED1 | LED2 | LED3;

    /* Configure buttons as input */
    IODIR1 &= ~(BTN1 | BTN2 | BTN3);

    /* Turn OFF all LEDs initially */
    IO0SET = LED1 | LED2 | LED3;

    while (1)
    {
        button_mapper_poll();
    }
}
void delay(void)
{
    for (volatile int i = 0; i < 500000; i++);
}
void action_toggle_led1(void)
{
    IO0PIN ^= LED1;   // Toggle LED1
}
void action_blink_led2(void)
{
    for (int i = 0; i < 5; i++)
    {
        IO0CLR = LED2;  // LED ON
        delay();
        IO0SET = LED2;  // LED OFF
        delay();
    }
}
void action_all_leds_off(void)
{
    IO0SET = LED1 | LED2 | LED3;
}

void button_mapper_poll(void)
{
    for (int i = 0; i < MAP_SIZE; i++)
    {
        if ((IO1PIN & button_map[i].button_pin) == 0) // Active LOW
        {
            button_map[i].action();  // Call mapped function
            delay();                 // Debounce delay
        }
    }
}

