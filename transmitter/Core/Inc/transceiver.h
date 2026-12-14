#ifndef __TRANSCEIVER_H
#define __TRANSCEIVER_H

#include "transceiver_status.h"


#define XCVR_MAX_PARAMS     8

// SX1280 Command Opcodes
#define XCVR_GET_STATUS                     0xC0
#define XCVR_WRITE_REGISTER                 0x18
#define XCVR_READ_REGISTER                  0x19
#define XCVR_WRITE_BUFFER                   0x1A
#define XCVR_READ_BUFFER                    0x1B
#define XCVR_SET_SLEEP                      0x84
#define XCVR_SET_STANDBY                    0x80
#define XCVR_SET_FS                         0xC1
#define XCVR_SET_TX                         0x83
#define XCVR_SET_RX                         0x82
#define XCVR_SET_RX_DUTY_CYCLE              0x94
#define XCVR_SET_CAD                        0xC5
#define XCVR_SET_TX_CONTINUOUS_WAVE         0xD1
#define XCVR_SET_TX_CONTINUOUS_PREAMBLE     0xD2
#define XCVR_SET_PACKET_TYPE                0x8A
#define XCVR_GET_PACKET_TYPE                0x03
#define XCVR_SET_RF_FREQUENCY               0x86
#define XCVR_SET_TX_PARAMS                  0x8E
#define XCVR_SET_CAD_PARAMS                 0x88
#define XCVR_SET_BUFFER_BASE_ADDRESS        0x8F
#define XCVR_SET_MODULATION_PARAMS          0x8B
#define XCVR_SET_PACKET_PARAMS              0x8C
#define XCVR_GET_RX_BUFFER_STATUS           0x17
#define XCVR_GET_PACKET_STATUS              0x1D
#define XCVR_GET_RSSI_INST                  0x1F
#define XCVR_SET_DIO_IRQ_PARAMS             0x8D
#define XCVR_GET_IRQ_STATUS                 0x15
#define XCVR_CLR_IRQ_STATUS                 0x97
#define XCVR_SET_REGULATOR_MODE             0x96
#define XCVR_SET_SAVE_CONTEXT               0xD5
#define XCVR_SET_AUTO_FS                    0x9E
#define XCVR_SET_AUTO_TX                    0x98
#define XCVR_SET_LONG_PREAMBLE              0x9B
#define XCVR_SET_UART_SPEED                 0x9D
#define XCVR_SET_RANGING_ROLE               0xA3
#define XCVR_SET_ADVANCED_RANGING           0x9A

#define XCVR_NOP                            0x00


// SX1280 Command Parameter Counts (SPI)
#define XCVR_GET_STATUS_PARAMS                  0
#define XCVR_READ_REGISTER_PARAMS               2   // address[15:8], address[7:0]
#define XCVR_READ_BUFFER_PARAMS                 1   // offset
#define XCVR_SET_SLEEP_PARAMS                   1
#define XCVR_SET_STANDBY_PARAMS                 1
#define XCVR_SET_FS_PARAMS                      0
#define XCVR_SET_TX_PARAMS_COUNT                3   // periodBase, count[15:8], count[7:0]
#define XCVR_SET_RX_PARAMS                      3
#define XCVR_SET_RX_DUTY_CYCLE_PARAMS           5
#define XCVR_SET_CAD_PARAMS_COUNT               0
#define XCVR_SET_TX_CONTINUOUS_WAVE_PARAMS      0
#define XCVR_SET_TX_CONTINUOUS_PREAMBLE_PARAMS  0
#define XCVR_SET_PACKET_TYPE_PARAMS             1
#define XCVR_GET_PACKET_TYPE_PARAMS             0
#define XCVR_SET_RF_FREQUENCY_PARAMS            3
#define XCVR_SET_TX_PARAMS_PARAMS               2   // power, rampTime
#define XCVR_SET_CAD_PARAMS_PARAMS              1
#define XCVR_SET_BUFFER_BASE_ADDRESS_PARAMS     2
#define XCVR_SET_MODULATION_PARAMS_PARAMS       3
#define XCVR_SET_PACKET_PARAMS_PARAMS           7
#define XCVR_GET_RX_BUFFER_STATUS_PARAMS        0
#define XCVR_GET_PACKET_STATUS_PARAMS           0
#define XCVR_GET_RSSI_INST_PARAMS               0
#define XCVR_SET_DIO_IRQ_PARAMS_PARAMS          8
#define XCVR_GET_IRQ_STATUS_PARAMS              0
#define XCVR_CLR_IRQ_STATUS_PARAMS              2
#define XCVR_SET_REGULATOR_MODE_PARAMS          1
#define XCVR_SET_SAVE_CONTEXT_PARAMS            0
#define XCVR_SET_AUTO_FS_PARAMS                 1
#define XCVR_SET_AUTO_TX_PARAMS                 2   // time[15:8], time[7:0]
#define XCVR_SET_LONG_PREAMBLE_PARAMS           1
#define XCVR_SET_UART_SPEED_PARAMS              1
#define XCVR_SET_RANGING_ROLE_PARAMS            1
#define XCVR_SET_ADVANCED_RANGING_PARAMS        1



typedef struct {
    uint8_t opcode;
    uint8_t param_count;
    uint8_t params[XCVR_MAX_PARAMS];
} transceiver_cmd_t;


void xcvr_send_cmd(transceiver_cmd_t* cmd);
void xcvr_send_cmd_with_response(transceiver_cmd_t* cmd, uint8_t* resp_buf, uint8_t resp_len);


#endif