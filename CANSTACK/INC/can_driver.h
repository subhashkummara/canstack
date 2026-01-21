#ifndef CAN_DRIVE_H
#define CAN_DRIVE_H

#include <stdint.h>
#include <stdbool.h>

#define CAN_DEBUG_ENABLE 1;

#if CAN_DEBUG_ENABLE
    #define CANDEBUGPRINT(fmt, ...) printf("[CAN_DRV] " fmt "\n", ##__VA_ARGS__)
    #define CANERRORPRINT(fmt, ...) printf("[CAN_ERR] " fmt "\n", ##__VA_ARGS__)
#else
    #define CAN_DEBUG_PRINT(fmt, ...)
    #define CAN_ERROR_PRINT(fmt, ...)
#endif

#define CAN_MAX_DLC            8 
#define CAN_TX_MAILBOX_COUNT  3
#define CAN_RX_FIFO_SIZE      16
#define CAN_FILTER_COUNT      14

typedef enum {
    CAN_OK = 0 ,
    CAN_ERROR,
    CAN_ERROR_TIMEOUT,
    CAN_ERROR_BUSOFF,
    CAN_ERROR_PASSIVE,
    CAN_ERROR_WARNING,
    CAN_ERROR_NO_MAILBOX,
    CAN_ERROR_TNVALID_PARAM
}CAN_ErrorType;

typedef enum{
    CAN_FRAME_STANDARD,
    CAN_FRAME_EXTENDED
}CAN_FrameType;

typedef struct{
    uint32_t id;
    CAN_FrameType frameType;
    uint8_t dlc;
    uint8_t data[CAN_MAX_DLC];
    uint32_t timestamp;
}CAN_Message;

typedef struct {
    uint32_t txcount;
    uint32_t rxcount;
    uint32_t errorCount;
    uint32_t busoffcount;
    uint32_t overrunCount;
    uint32_t lastError;
}CAN_Statistics;

typedef enum {
    CAN_STATE_UNITIALISED = 0 ,
    CAN_STATE_READY,
    CAN_STATE_TRANSMITTING,
    CAN_STATE_RECIEVING,
    CAN_STATE_ERROR,
    CAN_STATE_BUS_OFF
}CAN_StateType;

//fuction prototypes

CAN_ErrorType CAN_Init(uint32_t baudrate);
CAN_ErrorType CAN_DEInit(noid);
CAN_ErrorType CAN_TRANSMIT(CAN_Message *msg , uint32_t timeout);
CAN_ErrorType CAN_RECIEVE(CAN_Message *msg , uint32_t timeout);
CAN_ErrorType CAN_SetFilter(uint32_t filterId, uint32_t mask);
CAN_StateType CAN_GetState(void);
void CAN_GetStatistics(CAN_Statistics *stats);
void CAN_ClearStatistics(void);
void CAN_ErrorHandler(void);

#endif //can_driver.h
