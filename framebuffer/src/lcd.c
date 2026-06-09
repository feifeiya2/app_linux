#include "lcd.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <sys/mman.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <string.h>

void lcd_init(LCD_t *lcd)
{
    lcd->file_descriptor = open("/dev/fb0", O_RDWR);
    if (lcd->file_descriptor < 0) {
        perror("open");
        return;
    }

    static struct fb_var_screeninfo var;

    if (ioctl(lcd->file_descriptor, FBIOGET_VSCREENINFO, &var) < 0) {
        perror("ioctl");
        close(lcd->file_descriptor);
        return;
    }
    lcd->bpp = var.bits_per_pixel;
    lcd->width = var.xres;
    lcd->height = var.yres;
    lcd->framebuffer = mmap(NULL, var.xres * var.yres * var.bits_per_pixel / 8, PROT_READ | PROT_WRITE, MAP_SHARED, lcd->file_descriptor, 0);
}

void lcd_clear(LCD_t *lcd)
{
    memset(lcd->framebuffer, 0, lcd->width * lcd->height * lcd->bpp / 8);
}

void lcd_put_pixel(LCD_t *lcd, int x, int y, unsigned int color)
{
    unsigned char *pen_8 = lcd->framebuffer + y * lcd->width * lcd->bpp / 8 + x * lcd->bpp / 8;
    unsigned short *pen_16;
    unsigned int *pen_32;
    unsigned int red, green, blue;
    pen_16 = (unsigned short *)pen_8;
    pen_32 = (unsigned int *)pen_8;
    switch (lcd->bpp)
    {
        case 8:
        {
            *pen_8 = color;
            break;
        }
        case 16:
        {
            /* 565 */
            red = (color >> 16) & 0xff;
            green = (color >> 8) & 0xff;
            blue = (color >> 0) & 0xff;
            color = ((red >> 3) << 11) | ((green >> 2) << 5) | (blue >> 3);
            *pen_16 = color;
            break;
        }
        case 32:
        {
            *pen_32 = color;
            break;
        }
        default:
        {
            printf("can't surport %dbpp\n",lcd->bpp);
            break;
        }
    }
}

