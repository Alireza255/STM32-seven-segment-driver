#include "seven_segment.h"

enum Segment_patterns
{
    Pattern_number_0 = 0b11111100, //0
    Pattern_number_1 = 0b01100000, //1
    Pattern_number_2 = 0b11011010, //2
    Pattern_number_3 = 0b11110010, //3
    Pattern_number_4 = 0b01100110, //4
    Pattern_number_5 = 0b10110110, //5
    Pattern_number_6 = 0b10111110, //6
    Pattern_number_7 = 0b11100100, //7
    Pattern_number_8 = 0b11111110, //8
    Pattern_number_9 = 0b11110110, //9
    Pattern_dot      = 0b00000001, //.
    Pattern_minus    = 0b00000010, //-
    Pattern_blank    = 0b00000000, // empty segment
    Pattern_H        = 0b01101110,
    Pattern_F        = 0b10001110,
    Pattern_P        = 0b11001110,
    Pattern_metal_far   = 0b11000100, 
    Pattern_metal_near  = 0b11010100,
    Pattern_metal_under = 0b11000110, 
};

static uint8_t get_pattern_number(uint8_t num_single_digit);




void seven_segment_update(seven_segment_t *seven_segment)
{
    if (seven_segment == NULL)
    {
        return;
    }
    const uint8_t digit_count = (sizeof(seven_segment->digit_pin) / sizeof(seven_segment->digit_pin[0]));
    
    if (seven_segment->digit_index < (SEVEN_SEGMENT_DIGITS - 1))
    {
        seven_segment->digit_index++;
    }
    else
    {
        seven_segment->digit_index = 0;
    }
    

    // turn off everything. All digits and segments
    for (uint8_t i = 0; i < digit_count; i++)
    {
        HAL_GPIO_WritePin(seven_segment->digit_gpio[i], seven_segment->digit_pin[i], GPIO_PIN_RESET);
    }
    for (uint8_t i = 0; i < 8; i++)
    {
        HAL_GPIO_WritePin(seven_segment->segment_gpio[i], seven_segment->segment_pin[i], GPIO_PIN_RESET);
    }

    for (uint8_t i = 0; i < 8; i++)
    {
        uint8_t pin_state = 0;
        pin_state = 0x1 & ((seven_segment->buffer[seven_segment->digit_index] >> (7-i)));
        HAL_GPIO_WritePin(seven_segment->segment_gpio[i], seven_segment->segment_pin[i], pin_state);
    }
    
    HAL_GPIO_WritePin(seven_segment->digit_gpio[seven_segment->digit_index], seven_segment->digit_pin[seven_segment->digit_index], GPIO_PIN_SET);
}

void seven_segment_clear(seven_segment_t *seven_segment)
{
    if (seven_segment == NULL)
    {
        return;
    }
    
    for (uint8_t i = 0; i < (sizeof(seven_segment->buffer) / sizeof(seven_segment->buffer[0])); i++)
    {
        seven_segment->buffer[i] = 0x0;
    }
}

void seven_segment_put_int(seven_segment_t *seven_segment, int32_t num)
{
    if (seven_segment == NULL)
    {
        return;
    }
    seven_segment_clear(seven_segment);
    const uint8_t digit_count = (sizeof(seven_segment->digit_pin) / sizeof(seven_segment->digit_pin[0]));
    int8_t sign;
    if (num < 0) sign = -1; else sign = +1;
    
    uint16_t num_unsigned;
    num_unsigned = num * sign;
    
    uint8_t sign_was_added = 0;
    
    for (uint8_t i = 0; i < digit_count; i++)
    {   
        if (num_unsigned == 0)
        {
            if (i == 0)
            {
                seven_segment->buffer[i] = get_pattern_number(0);
            }
            else
            {
                seven_segment->buffer[i] |= Pattern_blank;
            }
        }
        
        else if (num_unsigned > 0)
        {
            seven_segment->buffer[i] = get_pattern_number(num_unsigned % 10);
            num_unsigned /= 10;
        }
        else
        {
            if (num < 0 && sign_was_added == 0)
            {
                seven_segment->buffer[i] = Pattern_minus;
                sign_was_added = 1;
            }
            else
            {
                seven_segment->buffer[i] |= Pattern_blank;
            }
        }
    }
  
}


void seven_segment_put_symbol(seven_segment_t *seven_segment, uint8_t digit, seven_segment_symbol_t symbol)
{
    if (seven_segment == NULL)
    {
        return;
    }
    const uint8_t number_of_digits = sizeof(seven_segment->digit_pin) / sizeof(seven_segment->digit_pin[0]);
    
    if (digit < 1 || digit > number_of_digits)
    {
        return;
    }
    
    uint8_t segment_data_temp = 0;

    switch (symbol)
    {
    case Seven_segment_symbol_metal_far:
        segment_data_temp = Pattern_metal_far;
        break;
    case Seven_segment_symbol_metal_near:
        segment_data_temp = Pattern_metal_near;
        break;
    case Seven_segment_symbol_metal_under:
        
        segment_data_temp = Pattern_metal_under;
        break;
    
    default:

        break;
    }
    seven_segment->buffer[number_of_digits - digit] = segment_data_temp;
}

void seven_segment_put_float(seven_segment_t *seven_segment, float num);

void seven_segment_put_string(seven_segment_t *seven_segment, char string);

void seven_segment_fill_buffer(seven_segment_t *seven_segment)
{
    if (seven_segment == NULL)
    {
        return;
    }
    
    for (uint8_t i = 0; i < (sizeof(seven_segment->buffer) / sizeof(seven_segment->buffer[0])); i++)
    {
        seven_segment->buffer[i] = 0xff;
    }
    
}



static uint8_t get_pattern_number(uint8_t num_single_digit)
{
    switch (num_single_digit)
    {
    case 0:
        return Pattern_number_0;
        break;
    case 1:
        return Pattern_number_1;
        break;
    case 2:
        return Pattern_number_2;
        break;
    case 3:
        return Pattern_number_3;
        break;
    case 4:
        return Pattern_number_4;
        break;
    case 5:
        return Pattern_number_5;
        break;
    case 6:
        return Pattern_number_6;
        break;
    case 7:
        return Pattern_number_7;
        break;
    case 8:
        return Pattern_number_8;
        break;
    case 9:
        return Pattern_number_9;
        break;
        
    default:
        return Pattern_blank;
        break;
    }
}

void seven_segment_put_letter(seven_segment_t *seven_segment, uint8_t digit, seven_segment_letter_t letter)
{
    if (seven_segment == NULL)
    {
        return;
    }
    const uint8_t number_of_digits = sizeof(seven_segment->digit_pin) / sizeof(seven_segment->digit_pin[0]);
    
    if (digit < 1 || digit > number_of_digits)
    {
        return;
    }
    uint8_t temp_segment_data = 0;
    switch (letter)
    {
    case Seven_segment_letter_H:
        temp_segment_data = Pattern_H;
        break;
    case Seven_segment_letter_F:
        temp_segment_data = Pattern_F;
        break;
    case Seven_segment_letter_P:
        temp_segment_data = Pattern_P;
        break;
    default:
        break;
    }
    seven_segment->buffer[number_of_digits - digit] = temp_segment_data;

}