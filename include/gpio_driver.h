#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include "stm32f4xx.h"
#include <stdint.h>

/*
 * GPIO configuration encoding:
 *
 * Bits [7:5] : EXTI trigger detection
 * Bits [4:3] : EXTI mode
 * Bit  [2]   : Output type
 * Bits [1:0] : GPIO mode
 */

/* GPIO modes: Bits [1:0] */

#define GPIO_CFG_MODE_INPUT              (0x00UL << 0U)
#define GPIO_CFG_MODE_OUTPUT             (0x01UL << 0U)
#define GPIO_CFG_MODE_AF                 (0x02UL << 0U)
#define GPIO_CFG_MODE_ANALOG             (0x03UL << 0U)

/* Output type: Bit [2] */

#define GPIO_OUTPUT_PP               (0x00UL << 2U)
#define GPIO_OUTPUT_OD               (0x01UL << 2U)

/* EXTI mode: Bits [4:3] */

#define GPIO_EXTI_DISABLE            (0x00UL << 3U)
#define GPIO_EXTI_IT                  (0x01UL << 3U)
#define GPIO_EXTI_EVENT               (0x02UL << 3U)
#define GPIO_EXTI_IT_EVENT            (0x03UL << 3U)

/* EXTI trigger: Bits [7:5] */

#define GPIO_EXTI_TRIGGER_NONE       (0x00UL << 5U)
#define GPIO_EXTI_RISING              (0x01UL << 5U)
#define GPIO_EXTI_FALLING             (0x02UL << 5U)
#define GPIO_EXTI_BOTH                (0x03UL << 5U)

/* GPIO speed */

#define GPIO_CFG_SPEED_LOW                0x00U
#define GPIO_CFG_SPEED_MEDIUM             0x01U
#define GPIO_CFG_SPEED_HIGH               0x02U
#define GPIO_CFG_SPEED_VHIGH              0x03U

/* GPIO pull configuration */

#define GPIO_NO_PULL                  0x00U
#define GPIO_PULL_UP                  0x01U
#define GPIO_PULL_DOWN                0x02U

/* GPIO output state */

#define GPIO_LOW                      0U
#define GPIO_HIGH                     1U

/* GPIO configuration structure */

typedef struct
{
    GPIO_TypeDef *port;
    uint8_t pin;

    uint32_t mode;

    uint8_t speed;
    uint8_t pull;

    uint8_t alternate_function;

} GPIO_Config_t;

/* GPIO APIs */

void GPIO_Init(GPIO_Config_t *config);

void GPIO_WritePin(GPIO_TypeDef *port, uint8_t pin, uint8_t state);

void GPIO_TogglePin(GPIO_TypeDef *port, uint8_t pin);

uint8_t GPIO_ReadPin(GPIO_TypeDef *port, uint8_t pin);

#endif
