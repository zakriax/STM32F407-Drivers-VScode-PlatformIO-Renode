#include "gpio_driver.h"

/* Configuration masks */

#define GPIO_MODE_MASK             (0x03UL << 0U)
#define GPIO_OUTPUT_TYPE_MASK      (0x01UL << 2U)
#define GPIO_EXTI_MODE_MASK        (0x03UL << 3U)
#define GPIO_EXTI_TRIGGER_MASK     (0x07UL << 5U)

#define GPIO_CONFIG_MASK           (0xFFUL)

/* Enable GPIO peripheral clock */

static uint8_t GPIO_EnableClock(GPIO_TypeDef *port)
{
    if (port == GPIOA)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    else if (port == GPIOB)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    else if (port == GPIOC)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    else if (port == GPIOD)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

    else if (port == GPIOE)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;

    else if (port == GPIOF)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOFEN;

    else if (port == GPIOG)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

    else if (port == GPIOH)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;

    else if (port == GPIOI)
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOIEN;

    else
        return 0U;

    (void)RCC->AHB1ENR;

    return 1U;
}

/* Configure GPIO mode */

static void GPIO_ConfigureMode(GPIO_Config_t *config)
{
    uint32_t position;

    position = (uint32_t)config->pin * 2U;

    config->port->MODER &= ~(GPIO_MODE_MASK << position);

    config->port->MODER |= ((config->mode & GPIO_MODE_MASK) << position);
}

/* Configure output type */

static void GPIO_ConfigureOutputType(GPIO_Config_t *config)
{
    uint32_t position;

    position = config->pin;

    config->port->OTYPER &= ~(1U << position);

    config->port->OTYPER |= (((config->mode & GPIO_OUTPUT_TYPE_MASK) >> 2U) << position);
}

/* Configure GPIO speed */

static void GPIO_ConfigureSpeed(GPIO_Config_t *config)
{
    uint32_t position;

    position = (uint32_t)config->pin * 2U;

    config->port->OSPEEDR &= ~(3U << position);

    config->port->OSPEEDR |= ((uint32_t)config->speed << position);
}

/* Configure pull-up / pull-down */

static void GPIO_ConfigurePull(GPIO_Config_t *config)
{
    uint32_t position;

    position = (uint32_t)config->pin * 2U;

    config->port->PUPDR &= ~(3U << position);

    config->port->PUPDR |= ((uint32_t)config->pull << position);
}

/* Configure alternate function */

static void GPIO_ConfigureAF(GPIO_Config_t *config)
{
    uint32_t index;
    uint32_t position;

    index = config->pin / 8U;

    position = (uint32_t)(config->pin % 8U) * 4U;

    config->port->AFR[index] &= ~(0x0FU << position);

    config->port->AFR[index] |= ((uint32_t)config->alternate_function << position);
}

/* Configure EXTI */

static void GPIO_ConfigureEXTI(GPIO_Config_t *config)
{
    uint32_t pin;
    uint32_t port_code;
    uint32_t mode;
    uint32_t trigger;

    pin = config->pin;

    mode = (config->mode & GPIO_EXTI_MODE_MASK) >> 3U;

    trigger = (config->mode & GPIO_EXTI_TRIGGER_MASK) >> 5U;

    /* Configure SYSCFG clock */

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    (void)RCC->APB2ENR;

    /* Determine GPIO port number */

    if (config->port == GPIOA)
        port_code = 0U;

    else if (config->port == GPIOB)
        port_code = 1U;

    else if (config->port == GPIOC)
        port_code = 2U;

    else if (config->port == GPIOD)
        port_code = 3U;

    else if (config->port == GPIOE)
        port_code = 4U;

    else if (config->port == GPIOF)
        port_code = 5U;

    else if (config->port == GPIOG)
        port_code = 6U;

    else if (config->port == GPIOH)
        port_code = 7U;

    else
        port_code = 8U;

    /* Configure EXTI source port */

    SYSCFG->EXTICR[pin / 4U] &= ~(0x0FU << ((pin % 4U) * 4U));

    SYSCFG->EXTICR[pin / 4U] |= (port_code << ((pin % 4U) * 4U));

    /* Disable EXTI line before configuration */

    EXTI->IMR &= ~(1U << pin);
    EXTI->EMR &= ~(1U << pin);

    EXTI->RTSR &= ~(1U << pin);
    EXTI->FTSR &= ~(1U << pin);

    /* Configure trigger */

    if (trigger == 1U || trigger == 3U)
        EXTI->RTSR |= (1U << pin);

    if (trigger == 2U || trigger == 3U)
        EXTI->FTSR |= (1U << pin);

    /* Clear pending interrupt */

    EXTI->PR = (1U << pin);

    /* Configure interrupt/event mode */

    if (mode == 1U || mode == 3U)
        EXTI->IMR |= (1U << pin);

    if (mode == 2U || mode == 3U)
        EXTI->EMR |= (1U << pin);
}

/* Initialize GPIO */

void GPIO_Init(GPIO_Config_t *config)
{
    uint32_t mode;
    uint32_t exti_mode;
    uint32_t exti_trigger;

    if (config == 0)
        return;

    if (config->pin > 15U)
        return;

    if ((config->mode & ~GPIO_CONFIG_MASK) != 0U)
        return;

    mode = config->mode & GPIO_MODE_MASK;

    exti_mode = (config->mode & GPIO_EXTI_MODE_MASK) >> 3U;

    exti_trigger =
        (config->mode & GPIO_EXTI_TRIGGER_MASK) >> 5U;

    if (config->speed > GPIO_CFG_SPEED_VHIGH)
        return;

    if (config->pull > GPIO_PULL_DOWN)
        return;

    if (config->alternate_function > 15U)
        return;

    if ((exti_mode != 0U || exti_trigger != 0U) && mode != GPIO_CFG_MODE_INPUT)
        return;

    if ((exti_mode == 0U) != (exti_trigger == 0U))
        return;

    if (!GPIO_EnableClock(config->port))
        return;

    GPIO_ConfigureMode(config);

    if (mode == GPIO_CFG_MODE_OUTPUT || mode == GPIO_CFG_MODE_AF)
        GPIO_ConfigureOutputType(config);

    GPIO_ConfigureSpeed(config);

    GPIO_ConfigurePull(config);

    if (mode == GPIO_CFG_MODE_AF)
        GPIO_ConfigureAF(config);

    if (exti_mode != 0U)
        GPIO_ConfigureEXTI(config);
}

/* Write GPIO output */

void GPIO_WritePin(GPIO_TypeDef *port, uint8_t pin, uint8_t state)
{
    if (port == 0 || pin > 15U || state > GPIO_HIGH)
        return;

    if (state == GPIO_HIGH)
        port->BSRR = (1U << pin);

    else
        port->BSRR = (1U << (pin + 16U));
}

/* Toggle GPIO output */

void GPIO_TogglePin(GPIO_TypeDef *port, uint8_t pin)
{
    if (port == 0 || pin > 15U)
        return;

    port->ODR ^= (1U << pin);
}

/* Read GPIO input */

uint8_t GPIO_ReadPin(GPIO_TypeDef *port, uint8_t pin)
{
    if (port == 0 || pin > 15U)
        return GPIO_LOW;

    if (port->IDR & (1U << pin))
        return GPIO_HIGH;

    return GPIO_LOW;
}
