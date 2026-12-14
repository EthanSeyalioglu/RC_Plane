#include "transceiver.h"
#include "spi.h"
#include "transceiver_status.h"
#include <stdbool.h>


#define XCVR_SPI_TIMEOUT_MS 10


bool cmd_has_response(transceiver_cmd_t* cmd)
{
    uint8_t op = cmd->opcode;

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
            return true;
        default:
            return false;
    }

    return false;
}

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

    
    if (cmd_has_response(cmd))
    {
        // TODO: Add handling for transceiver responses.
    }

    // TODO: Add Status checking after a delay.
}


void xcvr_send_cmd_with_response(transceiver_cmd_t* cmd, uint8_t* resp_buf, uint8_t resp_len)
{
    uint16_t len = resp_len + 1;
    uint8_t cmd_buf[len];

    uint8_t op = cmd->opcode;
    cmd_buf[0] = op;

    for (int i = 1; i < len; i++)
    {
        if (i <= cmd->param_count)
        {
            cmd_buf[i] = cmd->params[i - 1];
        }
        else
        {
            cmd_buf[i] = XCVR_NOP;
        }
    }


    HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, cmd_buf, resp_buf, len, XCVR_SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_SET);

    
    if (cmd_has_response(cmd))
    {
        // TODO: Add handling for transceiver responses.
    }

    // TODO: Add Status checking after a delay.
}