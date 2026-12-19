#ifndef __CAN_DRV_H__
#define __CAN_DRV_H__
#include "tx_api.h"
#include "threadx_app.h"
#include "can.h"

#define LEN_CAN_RX_BUF   32

extern TX_QUEUE        can_rx_queue;
int can_tx0_ready(void);
int can_tx0_ok(void);
void can_tx0_abort(void);
void can_tx0_clear(void);
extern can_msg_t qu_rx_buff[LEN_CAN_RX_BUF];
extern tx_app_queue_t *queu_to_send;

#endif