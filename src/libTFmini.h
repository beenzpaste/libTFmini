#include <stdint.h>
#include <stdio.h>

#define TFMINI_FRAME_SIZE 9

/*
*  
*/
uint8_t build_tfmini_data(uint16_t distance, uint16_t strength, uint8_t *buff, uint8_t buff_size);