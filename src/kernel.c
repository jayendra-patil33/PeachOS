#include <stddef.h>
#include"kernel.h"
#include"idt/idt.h"

uint16_t* video_mem = (uint16_t*)0xB8000;
int terminal_row = 0;
int terminal_col = 0;


uint16_t make_colour_char(char c, uint8_t color)
{
    return color << 8 | c;
}

void put_character(int x, int y, char c, uint8_t color)
{
    video_mem[y*VGA_WIDTH + x] = make_colour_char(c, color);
}

void initialize_terminal()
{
    for(int y=0; y<VGA_HEIGHT; y++)
    {
        for(int x=0; x<VGA_WIDTH; x++)
            put_character(x, y, ' ', 0);
    }
}

void terminal_writechar(char c, uint8_t color)
{
    if(c=='\n')
    {
        terminal_col = 0;
        terminal_row++;
        return;
    }
    put_character(terminal_col++, terminal_row, c, color);
    if(terminal_col>VGA_WIDTH)
    {
        terminal_row += 1;
        terminal_col = 0;
    }
}

size_t strlen(const char* str)
{
    size_t len = 0;
    while(str[len])
        len++;
        
    return len;
}

void print(char* str)
{
    size_t len = strlen(str);
    for(int i=0; i<len; i++)
    {
        terminal_writechar(str[i], 15);
    }
}

extern void problem();

void kernel_main()
{
    initialize_terminal();
    print("Hello world!\n");
    
    idt_init();
}