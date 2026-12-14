#ifndef __TRANSCEIVER_STATUS_H
#define __TRANSCEIVER_STATUS_H

#include <stdint.h>

// typedef enum 
// {
//     TRANSCEIVER_OK = 0,
//     TRANSCEIVER_STARTUP_FAIL
// } transceiver_error_t;

typedef enum
{
    TRANSCEIVER_OK = 0,
    XCVR_CMD_OK = 1,
    XCVR_RX_DATA_READY,
    XCVR_CMD_TIMEOUT,
    XCVR_CMD_PROCESSING_ERROR,
    XCVR_EXECUTION_FAIL,
    XCVR_TX_DONE,
    TRANSCEIVER_STARTUP_FAIL
} transceiver_status_t;

typedef enum
{
    STDBY_RC = 2,
    STDBY_XOSC,
    FS,
    RX,
    TX
} transceiver_mode_t;


#endif