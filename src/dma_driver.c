#include "dma_driver.h"

/* DMA configuration */

#define DMA_DISABLE_TIMEOUT       100000UL

/* DMA stream flag positions */

static const uint8_t DMA_FlagPositions[4] =
{
    0U, 6U, 16U, 22U
};

/* DMA stream information */

typedef struct
{
    DMA_TypeDef *controller;
    uint8_t stream_number;

} DMA_StreamInfo_t;

/* Identify DMA controller and stream */

static uint8_t DMA_GetStreamInfo(DMA_Stream_TypeDef *stream, DMA_StreamInfo_t *info)
{
    static DMA_Stream_TypeDef *const dma1_streams[8] =
    {
        DMA1_Stream0, DMA1_Stream1,
        DMA1_Stream2, DMA1_Stream3,
        DMA1_Stream4, DMA1_Stream5,
        DMA1_Stream6, DMA1_Stream7
    };

    static DMA_Stream_TypeDef *const dma2_streams[8] =
    {
        DMA2_Stream0, DMA2_Stream1,
        DMA2_Stream2, DMA2_Stream3,
        DMA2_Stream4, DMA2_Stream5,
        DMA2_Stream6, DMA2_Stream7
    };

    uint8_t i;

    if (stream == 0 || info == 0)
        return 0U;

    for (i = 0U; i < 8U; i++)
    {
        if (stream == dma1_streams[i])
        {
            info->controller = DMA1;
            info->stream_number = i;
            return 1U;
        }

        if (stream == dma2_streams[i])
        {
            info->controller = DMA2;
            info->stream_number = i;
            return 1U;
        }
    }

    return 0U;
}

/* Enable DMA peripheral clock */

static void DMA_EnableClock(DMA_Controller_t controller)
{
    if (controller == DMA_CONTROLLER_1)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;
    }
    else if (controller == DMA_CONTROLLER_2)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
    }

    (void)RCC->AHB1ENR;
}

/* Clear DMA stream flags */

DMA_Status_t DMA_ClearFlags(DMA_Stream_TypeDef *stream)
{
    DMA_StreamInfo_t info;
    uint32_t shift;
    uint32_t flag_mask;

    if (!DMA_GetStreamInfo(stream, &info))
        return DMA_STATUS_INVALID_PARAM;

    shift = DMA_FlagPositions[info.stream_number % 4U];

    /* FEIF, DMEIF, TEIF, HTIF and TCIF */

    flag_mask = (0x3DUL << shift);

    if (info.stream_number < 4U)
    {
        info.controller->LIFCR = flag_mask;
    }
    else
    {
        info.controller->HIFCR = flag_mask;
    }

    return DMA_STATUS_OK;
}

/* Stop DMA stream */

DMA_Status_t DMA_Stop(DMA_Stream_TypeDef *stream)
{
    DMA_StreamInfo_t info;
    uint32_t timeout = DMA_DISABLE_TIMEOUT;

    if (!DMA_GetStreamInfo(stream, &info))
        return DMA_STATUS_INVALID_PARAM;

    stream->CR &= ~DMA_SxCR_EN;

    while ((stream->CR & DMA_SxCR_EN) && timeout > 0U)
    {
        timeout--;
    }

    if (stream->CR & DMA_SxCR_EN)
        return DMA_STATUS_TIMEOUT;

    return DMA_STATUS_OK;
}

/* Initialize DMA stream */

DMA_Status_t DMA_Init(DMA_Config_t *config)
{
    uint32_t cr = 0U;
    DMA_StreamInfo_t info;

    if (config == 0)
        return DMA_STATUS_INVALID_PARAM;

    if (!DMA_GetStreamInfo(config->stream, &info))
        return DMA_STATUS_INVALID_PARAM;

    if (config->controller > DMA_CONTROLLER_2 ||
        config->channel > 7U ||
        config->direction > DMA_DIRECTION_MEMORY_TO_MEMORY ||
        config->direction == DMA_DIRECTION_MEMORY_TO_MEMORY ||
        config->memory_width > DMA_DATA_WIDTH_32BIT ||
        config->peripheral_width > DMA_DATA_WIDTH_32BIT)
        return DMA_STATUS_INVALID_PARAM;

    if ((config->controller == DMA_CONTROLLER_1 && info.controller != DMA1) ||
        (config->controller == DMA_CONTROLLER_2 && info.controller != DMA2))
        return DMA_STATUS_INVALID_PARAM;

    if (config->priority != DMA_PRIORITY_LOW &&
        config->priority != DMA_PRIORITY_MEDIUM &&
        config->priority != DMA_PRIORITY_HIGH &&
        config->priority != DMA_PRIORITY_VERY_HIGH)
        return DMA_STATUS_INVALID_PARAM;

    if (config->memory_increment > 1U ||
        config->peripheral_increment > 1U ||
        config->transfer_complete_interrupt > 1U ||
        config->transfer_error_interrupt > 1U ||
        config->direct_mode_error_interrupt > 1U)
        return DMA_STATUS_INVALID_PARAM;

    /* Enable DMA clock */

    DMA_EnableClock(config->controller);

    /* Disable stream before configuration */

    if (config->stream->CR & DMA_SxCR_EN)
    {
        if (DMA_Stop(config->stream) != DMA_STATUS_OK)
            return DMA_STATUS_TIMEOUT;
    }

    /* Clear previous configuration */

    config->stream->CR = 0U;
    config->stream->FCR = 0U;

    /* Select DMA channel */

    cr |= ((uint32_t)config->channel << DMA_SxCR_CHSEL_Pos);

    /* Configure transfer direction */

    cr |= ((uint32_t)config->direction << DMA_SxCR_DIR_Pos);

    /* Configure data widths */

    cr |= ((uint32_t)config->memory_width << DMA_SxCR_MSIZE_Pos);
    cr |= ((uint32_t)config->peripheral_width << DMA_SxCR_PSIZE_Pos);

    /* Configure priority using HAL register values */

    cr |= config->priority;

    /* Configure increment modes */

    if (config->memory_increment)
        cr |= DMA_SxCR_MINC;

    if (config->peripheral_increment)
        cr |= DMA_SxCR_PINC;

    /* Configure interrupts */

    if (config->transfer_complete_interrupt)
        cr |= DMA_SxCR_TCIE;

    if (config->transfer_error_interrupt)
        cr |= DMA_SxCR_TEIE;

    if (config->direct_mode_error_interrupt)
        cr |= DMA_SxCR_DMEIE;

    /* Apply configuration */

    config->stream->CR = cr;

    /* Direct mode, FIFO disabled */

    config->stream->FCR = 0U;

    /* Clear pending flags */

    DMA_ClearFlags(config->stream);

    return DMA_STATUS_OK;
}

/* Start DMA transfer */

DMA_Status_t DMA_Start(DMA_Stream_TypeDef *stream, void *memory_address, uint32_t peripheral_address, uint16_t transfer_count)
{
    DMA_StreamInfo_t info;

    if (!DMA_GetStreamInfo(stream, &info))
        return DMA_STATUS_INVALID_PARAM;

    if (memory_address == 0 || peripheral_address == 0U || transfer_count == 0U)
        return DMA_STATUS_INVALID_PARAM;

    if (stream->CR & DMA_SxCR_EN)
        return DMA_STATUS_BUSY;

    /* Clear previous transfer flags */

    DMA_ClearFlags(stream);

    /* Configure transfer addresses */

    stream->M0AR = (uint32_t)(uintptr_t)memory_address;
    stream->PAR = peripheral_address;

    /* Configure number of data items */

    stream->NDTR = transfer_count;

    /* Enable DMA stream */

    stream->CR |= DMA_SxCR_EN;

    return DMA_STATUS_OK;
}

/* Read DMA transfer status */

DMA_Status_t DMA_GetStatus(DMA_Stream_TypeDef *stream, DMA_Flags_t *flags)
{
    DMA_StreamInfo_t info;
    uint32_t status_register;
    uint32_t shift;

    if (flags == 0)
        return DMA_STATUS_INVALID_PARAM;

    if (!DMA_GetStreamInfo(stream, &info))
        return DMA_STATUS_INVALID_PARAM;

    shift = DMA_FlagPositions[info.stream_number % 4U];

    if (info.stream_number < 4U)
    {
        status_register = info.controller->LISR;
    }
    else
    {
        status_register = info.controller->HISR;
    }

    flags->fifo_error = (uint8_t)((status_register >> shift) & 1U);
    flags->direct_mode_error = (uint8_t)((status_register >> (shift + 2U)) & 1U);
    flags->transfer_error = (uint8_t)((status_register >> (shift + 3U)) & 1U);
    flags->half_transfer = (uint8_t)((status_register >> (shift + 4U)) & 1U);
    flags->transfer_complete = (uint8_t)((status_register >> (shift + 5U)) & 1U);

    if (flags->transfer_error)
        return DMA_STATUS_TRANSFER_ERROR;

    if (flags->direct_mode_error)
        return DMA_STATUS_DIRECT_MODE_ERROR;

    return DMA_STATUS_OK;
}
