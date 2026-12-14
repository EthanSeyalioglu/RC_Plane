#include "transceiver.h"
#include "spi.h"
#include "transceiver_status.h"


#define XCVR_NOP     0x00
#define XCVR_SPI_TIMEOUT_MS 10


void xcvr_send_cmd(transceiver_cmd_t* cmd)
{
    uint16_t len = (uint16_t) (cmd->param_count + 1);
    uint8_t cmd_buf[len];
    uint8_t response_buf[len];

    uint8_t op = cmd->opcode;
    cmd_buf[0] = op;
    for (int i = 1; i < len; i++)
    {
        cmd_buf[i] = cmd->params[i - 1];
    }


    HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, cmd_buf, response_buf, len, XCVR_SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_SET);


    uint8_t cmd_has_response = 0;

    switch (op)
    {
        case XCVR_GET_STATUS:
        case XCVR_READ_REGISTER:
        case XCVR_READ_BUFFER:
        case XCVR_GET_PACKET_TYPE:
        case XCVR_GET_RX_BUFFER_STATUS:
        case XCVR_GET_PACKET_STATUS:
        case XCVR_GET_RSSI_INST:
        case XCVR_GET_IRQ_STATUS:
            cmd_has_response = 1;
            break;
        default:
            cmd_has_response = 0;
    }
    
    if (cmd_has_response)
    {
        // TODO: Add handling for transceiver responses.
    }

    // TODO: Add Status checking after a delay.
}