#include <stdio.h>
#include "led.h"

int main(int argc, char *argv[])
{
    led_init();
    while(1) {
        led_on();
        sleep(1);
        led_off();
        sleep(1);
    }
    return 0;
}
