#include "../SIM_MODULE/sim.h"

#include <string.h>

/* External UART */
extern UART_HandleTypeDef huart3;

/* Control flag */
int runnableSIM = 0;

/* Buffer */
#define RX_BUFFER_SIZE 300
static uint8_t rx_data;
static char rx_buffer[RX_BUFFER_SIZE];
static int rx_index = 0;

/* State machine */
typedef enum {
    SIM_INIT,
    SIM_WAIT_AT,
    SIM_SEND_CSQ,
    SIM_WAIT_CSQ,
    SIM_DONE
} SIM_State;

static SIM_State simState;

/* UART RX interrupt */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        if (rx_index < RX_BUFFER_SIZE - 1)
        {
            rx_buffer[rx_index++] = rx_data;
        }

        HAL_UART_Receive_IT(&huart3, &rx_data, 1);
    }
}

/* Send command */
void SIM_SendCommand(char *cmd)
{
    HAL_UART_Transmit(&huart3, (uint8_t*)cmd, strlen(cmd), 1000);
}

/* Check response */
int SIM_CheckResponse(char *keyword)
{
    if (strstr(rx_buffer, keyword) != NULL)
    {
        memset(rx_buffer, 0, RX_BUFFER_SIZE);
        rx_index = 0;
        return 1;
    }
    return 0;
}

/* Init SIM */
void init_sim(void)
{
    rx_index = 0;
    memset(rx_buffer, 0, RX_BUFFER_SIZE);

    HAL_UART_Receive_IT(&huart3, &rx_data, 1);

    /* IMPORTANT for SIM7600 boot */
    HAL_Delay(5000);

    simState = SIM_INIT;
}

/* Main logic */
void sim_main_runnable(int a)
{
    runnableSIM = a;

    if (!runnableSIM)
        return;

    switch(simState)
    {
        case SIM_INIT:
            SIM_SendCommand("AT\r\n");
            simState = SIM_WAIT_AT;
            break;

        case SIM_WAIT_AT:
            if (SIM_CheckResponse("OK"))
            {
                HAL_Delay(500);
                SIM_SendCommand("AT+CSQ\r\n");
                simState = SIM_WAIT_CSQ;
            }
            break;

        case SIM_WAIT_CSQ:
            if (SIM_CheckResponse("OK"))
            {
                simState = SIM_DONE;
            }
            break;

        case SIM_DONE:
            runnableSIM = 0;
            break;

        default:
            break;
    }
}
