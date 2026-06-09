#ifndef __LCD_H__
#define __LCD_H__

typedef struct {
    int file_descriptor; // file descriptor for the framebuffer device
    int width;
    int height;
    int bpp; // bits per pixel
    void *framebuffer; // pointer to the framebuffer memory
} LCD_t;

void lcd_init(LCD_t *lcd);
void lcd_clear(LCD_t *lcd);
void lcd_put_pixel(LCD_t *lcd, int x, int y, unsigned int color);

#endif /* __LCD_H__ */
