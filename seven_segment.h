#ifndef SEVEN_SEGMENT_H
#define SEVEN_SEGMENT_H

#include "main.h"

#define SEVEN_SEGMENT_DIGITS 4


typedef struct
{
    GPIO_TypeDef *digit_gpio[SEVEN_SEGMENT_DIGITS];
    uint16_t      digit_pin[SEVEN_SEGMENT_DIGITS];
    GPIO_TypeDef *segment_gpio[8];
    uint16_t      segment_pin[8];

    uint8_t       buffer[SEVEN_SEGMENT_DIGITS];
    uint8_t       digit_index;
} seven_segment_t;

typedef enum
{
    Seven_segment_symbol_metal_far,
    Seven_segment_symbol_metal_near,
    Seven_segment_symbol_metal_under,
} seven_segment_symbol_t;

typedef enum
{
    Seven_segment_letter_H,
    Seven_segment_letter_F,
    Seven_segment_letter_P,
} seven_segment_letter_t;

void seven_segment_init(seven_segment_t *seven_segment);

void seven_segment_update(seven_segment_t *seven_segment);

void seven_segment_clear(seven_segment_t *seven_segment);

void seven_segment_fill_buffer(seven_segment_t *seven_segment);

void seven_segment_put_int(seven_segment_t *seven_segment, int32_t num);

void seven_segment_put_symbol(seven_segment_t *seven_segment, uint8_t digit, seven_segment_symbol_t symbol);

void seven_segment_put_float(seven_segment_t *seven_segment, float num);

void seven_segment_put_string(seven_segment_t *seven_segment, char string);

void seven_segment_put_letter(seven_segment_t *seven_segment, uint8_t digit, seven_segment_letter_t letter);


#endif