#include <stdio.h>
#include "lcd.h"

int main(int argc, char *argv[])
{
    LCD_t lcd;
    lcd_init(&lcd);
    lcd_clear(&lcd);

    for (int i = 0; i < 100; i++)
    {
        lcd_put_pixel(&lcd, lcd.width/2+i, lcd.height/2, 0xFF0000);
    }
    while (1);
    return 0;
}
