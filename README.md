# libTFmini

A lightweight C library for encoding distance and signal strength measurements into standard 9-byte TFmini LiDAR UART frames. The library is intended for embedded applications, including emulating a TFmini rangefinder for Betaflight firmware.

## Files

- `libTFmini.h` — Function declaration.
- `libTFmini.c` — Packet construction and checksum calculation.

## Function

```c
uint8_t build_tfmini_data(uint16_t distance, 
                          uint16_t strength, 
                          uint8_t *buff, 
                          uint8_t buff_size);
```

Constructs a TFmini data frame in a caller-provided buffer.

### Parameters

| Parameter | Description |
| --- | --- |
| `distance` | Distance in centimeters. |
| `strength` | Signal strength measurement. |
| `buff` | Pointer to the output buffer. |
| `buff_size` | Size of the output buffer in bytes (minimum 9). |

### Return Value

- `9` — Frame successfully constructed.
- `0` — Buffer is NULL or insufficient in size.

## Frame Structure

The generated data frame follows the standard TFmini UART protocol.

| Byte Index | Field | Description |
| --- | --- | --- |
| 0 | Header | `0x59` |
| 1 | Header | `0x59` |
| 2 | Dist_L | Distance, low 8 bits |
| 3 | Dist_H | Distance, high 8 bits |
| 4 | Strength_L | Signal strength, low 8 bits |
| 5 | Strength_H | Signal strength, high 8 bits |
| 6 | Int. Time | Integration time (set to `0x00`) |
| 7 | Reserved | Reserved byte (set to `0x00`) |
| 8 | Checksum | Sum of bytes 0–7, modulo 256 |

Distance and signal strength are encoded in little-endian byte order.

## Usage

Include the library header in your application:

```c
#include "libTFmini.h"
```

Allocate an output buffer and construct the data frame:

```c
uint8_t tx_buff[9];

uint8_t len = build_tfmini_data(
    1000, 300, tx_buff, sizeof(tx_buff)
);

if (len > 0) {
    // Transmit len bytes from tx_buff over UART
}
```

For a distance of 1000 cm and a signal strength of 300, the generated hexadecimal data frame is:

```text
59 59 E8 03 2C 01 00 00 CA
```

## UART Configuration

| Parameter | Value |
| --- | --- |
| Baud Rate | 115200 |
| Data Bits | 8 |
| Stop Bits | 1 |
| Parity | None |
| Logic Level | 3.3 V |
| Nominal Update Frequency | 100 Hz |

## Notes

- The library only handles data frame construction.
- UART initialization, transmission, measurement validation, and transmission timing must be handled by the calling application.
- Data frames must be transmitted as raw binary bytes, not hexadecimal ASCII strings.
- Compatibility with the target Betaflight firmware should be verified before flight.

## Reference

[Benewake TFmini Datasheet — Section 5.1: Standard Data Format of Serial Port](https://files.seeedstudio.com/wiki/Grove-TF_Mini_LiDAR/res/DE-LiDAR%20TFmini%20Datasheet-V1.6-EN.pdf)