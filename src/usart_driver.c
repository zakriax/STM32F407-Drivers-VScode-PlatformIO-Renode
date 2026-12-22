#include "usart_driver.h"
#include "gpio_driver.h"

/* USART2 GPIO configuration */

#define USART2_TX_PORT              GPIOA
#define USART2_TX_PIN               2U

#define USART2_RX_PORT              GPIOA
#define USART2_RX_PIN               3U

#define USART2_GPIO_AF              7U

/* Enable USART peripheral clock */

static void USART_EnableClock(USART_TypeDef *instance)
{
    if (instance == USART2)
    {
        RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
        (void)RCC->APB1ENR;
    }
}

/* Configure USART2 GPIO pins */

static void USART_ConfigureGPIO(void)
{
    GPIO_Config_t tx;
    GPIO_Config_t rx;

    tx.port = USART2_TX_PORT;
    tx.pin = USART2_TX_PIN;
    tx.mode = GPIO_CFG_MODE_AF | GPIO_OUTPUT_PP;
    tx.speed = GPIO_CFG_SPEED_VHIGH;
    tx.pull = GPIO_NO_PULL;
    tx.alternate_function = USART2_GPIO_AF;

    rx.port = USART2_RX_PORT;
    rx.pin = USART2_RX_PIN;
    rx.mode = GPIO_CFG_MODE_AF | GPIO_OUTPUT_PP;
    rx.speed = GPIO_CFG_SPEED_VHIGH;
    rx.pull = GPIO_PULL_UP;
    rx.alternate_function = USART2_GPIO_AF;

    GPIO_Init(&tx);
    GPIO_Init(&rx);
}

/* Calculate USART baud rate register value */

static uint16_t USART_CalculateBRR(uint32_t peripheral_clock, uint32_t baud_rate)
{
    uint32_t divisor;
    uint32_t remainder;

    divisor = peripheral_clock / baud_rate;
    remainder = peripheral_clock % baud_rate;

    if (remainder >= ((baud_rate + 1U) / 2U))
        divisor++;

    if (divisor < 16U || divisor > 0xFFFFU)
        return 0U;

    return (uint16_t)divisor;
}

/* Initialize USART peripheral */

USART_Status_t USART_Init(USART_Config_t *config)
{
    uint16_t brr;

    /* Validate configuration pointer */

    if (config == 0)
        return USART_STATUS_INVALID_PARAM;

    /* Check supported USART instance */

    if (config->instance != USART2)
        return USART_STATUS_UNSUPPORTED;

    /* Validate baud rate and peripheral clock */

    if (config->baud_rate == 0U || config->peripheral_clock == 0U)
        return USART_STATUS_INVALID_PARAM;

    /* Calculate baud rate register value */

    brr = USART_CalculateBRR(config->peripheral_clock, config->baud_rate);

    if (brr == 0U)
        return USART_STATUS_INVALID_PARAM;

    /* Configure GPIO pins */

    USART_ConfigureGPIO();

    /* Enable USART2 clock */

    USART_EnableClock(config->instance);

    /* Disable USART before configuration */

    config->instance->CR1 &= ~USART_CR1_UE;

    /* Reset USART configuration registers */

    config->instance->CR1 = 0U;
    config->instance->CR2 = 0U;
    config->instance->CR3 = 0U;

    /* Configure baud rate */

    config->instance->BRR = brr;

    /* Enable transmitter and receiver */

    config->instance->CR1 |= USART_CR1_TE | USART_CR1_RE;

    /* Enable USART peripheral */

    config->instance->CR1 |= USART_CR1_UE;

    return USART_STATUS_OK;
}

/* Transmit one byte */

void USART_Transmit(USART_TypeDef *instance, uint8_t data)
{
    if (instance != USART2)
        return;

    while (!(instance->SR & USART_SR_TXE))
    {}

    instance->DR = data;
}

/* Receive one byte */

uint8_t USART_Receive(USART_TypeDef *instance)
{
    if (instance != USART2)
        return 0U;

    while (!(instance->SR & USART_SR_RXNE))
    {}

    return (uint8_t)(instance->DR & 0xFFU);
}

/* Transmit string */

void USART_TransmitString(USART_TypeDef *instance, const char *string)
{
    if (instance != USART2 || string == 0)
        return;

    while (*string != '\0')
    {
        USART_Transmit(instance, (uint8_t)*string);
        string++;
    }

    while (!(instance->SR & USART_SR_TC))
    {}
}
