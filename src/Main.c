/********************************** (C) COPYRIGHT *******************************
 * File Name          : Main.c
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2020/08/06
 * Description        : 串口1收发演示
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

#include "CH59x_common.h"
#include "lis2dw12tr.h"
#include "lis2dw12_reg.h"
#include "lis2dw12_app.h"

uint8_t TxBuff[] = "This is a tx exam\r\n";

#if WHO_AM_I
uint8_t data = 0;
#endif

void UART1_Init(void);

/*********************************************************************
 * @fn      main
 *
 * @brief   主函数
 *
 * @return  none
 */
int main()
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);

    float accel_x = 0, accel_y = 0, accel_z = 0;

    UART1_Init();
    LIS2DW12_Init();
    DelayMs(10);

#if WHO_AM_I
    data = LIS2DW12TR_ReadID();
    PRINT("WHO_AM_I = 0x%02X\r\n", data);

    if(data == LIS2DW12_ID)
    {
        PRINT("LIS2DW12TR 通信正常！\r\n");
    }
    else
    {
        PRINT("通信失败！\r\n");
    }
#endif

    PRINT("Start reading...\r\n");

    while(1)
    {
        DelayMs(50);
        
        PRINT("Calling GetAccel...\r\n");  // 添加这行，确认函数被调用
        uint8_t ret = LIS2DW12_GetAccel(&accel_x, &accel_y, &accel_z);
        PRINT("GetAccel returned: %d\r\n", ret);
        
        if(ret == 0)
        {
            PRINT("X=%d mg, Y=%d mg, Z=%d mg\r\n", (int)accel_x, (int)accel_y, (int)accel_z);
        }
    }
}

/*********************************************************************
 * @fn      UART1_Init
 * @brief   初始化串口1（PA8=RX, PA9=TX），用于打印调试信息
 */
void UART1_Init(void)
{
    /* 配置串口1：先配置IO口模式，再配置串口 */
    GPIOA_SetBits(GPIO_Pin_9);
    GPIOA_ModeCfg(GPIO_Pin_8, GPIO_ModeIN_PU);      // RXD-配置上拉输入
    GPIOA_ModeCfg(GPIO_Pin_9, GPIO_ModeOut_PP_5mA); // TXD-配置推挽输出
    UART1_DefInit();

#if 0 // 测试串口发送字符串
    UART1_SendString(TxBuff, sizeof(TxBuff));
#endif
}
