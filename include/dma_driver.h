#ifndef DMA_DRIVER_H
#define DMA_DRIVER_H

#include "stm32f4xx.h"
#include "stm32f4xx_hal_dma.h"
#include <stdint.h>

/* DMA controller selection */

typedef enum
{
    DMA_CONTROLLER_1,
    DMA_CONTROLLER_2
} DMA_Controller_t;

/* DMA transfer direction */

typedef enum
{
    DMA_DIRECTION_PERIPHERAL_TO_MEMORY = 0U,
    DMA_DIRECTION_MEMORY_TO_PERIPHERAL = 1U,
    DMA_DIRECTION_MEMORY_TO_MEMORY = 2U
} DMA_Direction_t;

/* DMA data width */

typedef enum
{
    DMA_DATA_WIDTH_8BIT = 0U,
    DMA_DATA_WIDTH_16BIT = 1U,
    DMA_DATA_WIDTH_32BIT = 2U
} DMA_DataWidth_t;

/* DMA priority: STM32 HAL register values */

typedef uint32_t DMA_Priority_t;

/* DMA configuration */

typedef struct
{
    DMA_Controller_t controller;
    DMA_Stream_TypeDef *stream;

    uint8_t channel;

    DMA_Direction_t direction;

    DMA_DataWidth_t memory_width;
    DMA_DataWidth_t peripheral_width;

    DMA_Priority_t priority;

    uint8_t memory_increment;
    uint8_t peripheral_increment;

    uint8_t transfer_complete_interrupt;
    uint8_t transfer_error_interrupt;
    uint8_t direct_mode_error_interrupt;

} DMA_Config_t;

/* DMA status */

typedef enum
{
    DMA_STATUS_OK,
    DMA_STATUS_ERROR,
    DMA_STATUS_INVALID_PARAM,
    DMA_STATUS_BUSY,
    DMA_STATUS_TRANSFER_ERROR,
    DMA_STATUS_DIRECT_MODE_ERROR,
    DMA_STATUS_TIMEOUT
} DMA_Status_t;

/* DMA transfer flags */

typedef struct
{
    uint8_t transfer_complete;
    uint8_t transfer_error;
    uint8_t direct_mode_error;
    uint8_t half_transfer;
    uint8_t fifo_error;

} DMA_Flags_t;

/* DMA driver APIs */

DMA_Status_t DMA_Init(DMA_Config_t *config);

DMA_Status_t DMA_Start(DMA_Stream_TypeDef *stream, void *memory_address, uint32_t peripheral_address, uint16_t transfer_count);

DMA_Status_t DMA_Stop(DMA_Stream_TypeDef *stream);

DMA_Status_t DMA_GetStatus(DMA_Stream_TypeDef *stream, DMA_Flags_t *flags);

DMA_Status_t DMA_ClearFlags(DMA_Stream_TypeDef *stream);

#endif
