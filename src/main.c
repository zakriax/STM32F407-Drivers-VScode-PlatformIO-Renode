#include "stm32f407xx.h"
#include "gpio_driver.h"
#include "usart_driver.h"
#include "dma_driver.h"

#define LED_PORT                    GPIOD
#define LED_PIN                     12U

#define DELAY_COUNT                 1000000U

#define USART2_TX_DMA               DMA1_Stream6
#define USART2_TX_CHANNEL           4U

static void Delay(void)
{
    volatile uint32_t count;

    for (count = 0U; count < DELAY_COUNT; count++)
    {}
}

int main(void)
{
    GPIO_Config_t led =
    {
        .port = LED_PORT,
        .pin = LED_PIN,
        .mode = GPIO_CFG_MODE_OUTPUT | GPIO_OUTPUT_PP,
        .speed = GPIO_CFG_SPEED_LOW,
        .pull = GPIO_NO_PULL,
        .alternate_function = 0U
    };

    USART_Config_t usart =
    {
        .instance = USART2,
        .baud_rate = USART_BAUD_115200,
        .peripheral_clock = 42000000U
    };

    DMA_Config_t dma =
    {
        .controller = DMA_CONTROLLER_1,
        .stream = USART2_TX_DMA,
        .channel = USART2_TX_CHANNEL,

        .direction = DMA_DIRECTION_MEMORY_TO_PERIPHERAL,

        .memory_width = DMA_DATA_WIDTH_8BIT,
        .peripheral_width = DMA_DATA_WIDTH_8BIT,

        .priority = DMA_PRIORITY_HIGH,

        .memory_increment = 1U,
        .peripheral_increment = 0U,

        .transfer_complete_interrupt = 0U,
        .transfer_error_interrupt = 0U,
        .direct_mode_error_interrupt = 0U
    };

    USART_Status_t usart_status;
    DMA_Status_t dma_status;
    DMA_Flags_t dma_flags;

    static const uint8_t dma_message[] = "USART2 DMA Transmission Successful!\r\n";

    /* Initialize onboard green LED */

    GPIO_Init(&led);

    /* Initialize USART2 */

    usart_status = USART_Init(&usart);

    if (usart_status == USART_STATUS_OK)
    {
        /* Polling-based transmission */

        USART_TransmitString(USART2, "USART2 Initialized Successfully!\r\n");
    }
    else
    {
        while (1)
        {}
    }

    /* Initialize DMA1 Stream6 Channel4 */

    dma_status = DMA_Init(&dma);

    if (dma_status != DMA_STATUS_OK)
    {
        while (1)
        {}
    }

    /* Enable USART2 DMA transmitter request */

    USART2->CR3 |= USART_CR3_DMAT;

    /* DMA-based transmission */

    dma_status = DMA_Start(USART2_TX_DMA, (void *)dma_message, (uint32_t)&USART2->DR, sizeof(dma_message) - 1U);

    if (dma_status != DMA_STATUS_OK)
    {
        while (1)
        {}
    }

    /* Wait for DMA transfer completion */

    do
    {
        dma_status = DMA_GetStatus(USART2_TX_DMA, &dma_flags);

        if (dma_status != DMA_STATUS_OK)
        {
            while (1)
            {}
        }

    } while (!dma_flags.transfer_complete);

    /* Wait for USART transmission completion */

    while (!(USART2->SR & USART_SR_TC))
    {}

    /* Disable USART2 DMA transmitter request */

    USART2->CR3 &= ~USART_CR3_DMAT;

    /* Clear DMA flags */

    DMA_ClearFlags(USART2_TX_DMA);

    /* Main application loop */

    while (1)
    {
        GPIO_TogglePin(LED_PORT, LED_PIN);

        Delay();
    }

    return 0;
}
