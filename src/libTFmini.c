#include "libTFmini.h"

uint8_t build_tfmini_data(uint16_t distance, uint16_t strength, uint8_t *buff, uint8_t buff_size)
{
    uint8_t dist_L, dist_H, strength_L, strength_H, checksum;

    if(buff_size < 9){
        fprintf(stderr, "Error: Buffer size insufficient.\n");
        return -1;
    }


    buff[0] = 0x59;                         // frame header pt1
    buff[1] = 0x59;                         // frame header pt2
    buff[2] = (uint8_t)(distance & 0xFF);   // distance low 8 bits
    buff[3] = (uint8_t)(distance >> 8);     // distance high 8 bits 
    buff[4] = (uint8_t)(strength & 0xFF);   // strength low 8 bits
    buff[5] = (uint8_t)(strength >> 8);     // strength high 8 bits

    buff[6] = 0x00;                         // integration time
    buff[7] = 0x00                          // reserved byte
    
    // checksum parity bit
    for (uint8_t i=0; i<8; i++){
        checksum += buff[i];
    }
    buff[8] = (uint8_t)(checksum & 0xFF);   // checksum low 8 bits
    
}