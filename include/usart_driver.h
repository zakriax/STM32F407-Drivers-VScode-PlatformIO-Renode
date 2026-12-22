#ifndef USART_DRIVER_H
#define USART_DRIVER_H

#include "stm32f407xx.h"
#include <stdint.h>

/* Supported baud rates */

#define USART_BAUD_9600             9600U
#define USART_BAUD_19200            19200U
#define USART_BAUD_38400            38400U
#define USART_BAUD_57600            57600U
#define USART_BAUD_115200           115200U

/* USART initialization status */

typedef enum
{
    USART_STATUS_OK,
    USART_STATUS_ERROR,
    USART_STATUS_INVALID_PARAM,
    USART_STATUS_UNSUPPORTED
} USART_Status_t;

/* USART configuration structure */

typedef struct
{
    USART_TypeDef *instance;
    uint32_t baud_rate;
    uint32_t peripheral_clock;
} USART_Config_t;

/* USART driver APIs */

USART_Status_t USART_Init(USART_Config_t *config);

void USART_Transmit(USART_TypeDef *instance, uint8_t data);
uint8_t USART_Receive(USART_TypeDef *instance);
void USART_TransmitString(USART_TypeDef *instance, const char *string);

#endif
