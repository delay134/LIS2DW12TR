#include "CH59x_common.h"
#include "stdlib.h"
#include "lis2dw12tr.h"

/*********************************************************************
 * @fn      I2C_GPIO_Init
 * @brief   初始化PB14/PB15为I2C上拉输入
 */
static void I2C_GPIO_Init(void)
{
    GPIOB_ModeCfg(LIS_SCL_PIN | LIS_SDA_PIN, GPIO_ModeIN_PU);
}

/*********************************************************************
 * @fn      LIS2DW12TR_I2C_Init
 * @brief   初始化LIS2DW12TR的I2C通信接口（引脚 + 主机模式）
 * @details 1. 初始化I2C对应GPIO引脚
 *          2. 配置硬件I2C为主机模式，400kHz快速模式
 */
void LIS2DW12TR_I2C_Init(void)
{
    I2C_GPIO_Init();
    I2C_Init(I2C_Mode_I2C, 400000, I2C_DutyCycle_16_9, I2C_Ack_Enable, I2C_AckAddr_7bit, MASTER_ADDR);
    // PRINT("I2C Init OK!\r\n");
}

/*********************************************************************
 * @fn      LIS2DW12_ReadID
 * @brief   读取LIS2DW12设备ID
 * @return  读到的ID值
 */
uint8_t LIS2DW12TR_ReadID(void)
{
    uint8_t id = 0;

    // 等待I2C总线空闲
    while(I2C_GetFlagStatus(I2C_FLAG_BUSY) != RESET);
    // PRINT("I2C not busy!\r\n");

    // ===================== 发送 START =====================
    // PRINT("Send Start!\r\n");
    I2C_GenerateSTART(ENABLE);
    // PRINT("Waite Send Start OK!\r\n");
    // 等待起始信号发送完成
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));
    // PRINT("Send Start OK!\r\n");

    // ===================== 发送 设备地址 =====================
    // 地址：0x18 + 写方向 = 0x30
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_READ, I2C_Direction_Transmitter);
    // PRINT("Send device address!\r\n");

    // 等待从机应答（LIS2DW12回应 = 通信成功）
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
    // PRINT("Send device address OK!\r\n");

    // 等待数据寄存器空
    while(I2C_GetFlagStatus(I2C_FLAG_TXE) != SET);
    // PRINT("TxE 空!\r\n");

    // 发送ID寄存器地址
    // PRINT("发送寄存器地址!\r\n");
    I2C_SendData(LIS2DW12TR_WHO_AM_I);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    // PRINT("寄存器地址发送成功!\r\n");

    // 发送重复起始信号
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));
    // PRINT("重复起始信号发送成功!\r\n");

    // 发送从机地址：0x18 + 读方向 = 0x31
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_READ, I2C_Direction_Receiver);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
    // PRINT("Send device address OK!\r\n");
    
    //关闭ACK
    I2C_AcknowledgeConfig(DISABLE);

    //发送停止信号
    I2C_GenerateSTOP(ENABLE);

    //等待数据寄存器空
    while(I2C_GetFlagStatus(I2C_FLAG_RXNE) != SET);
    // PRINT("RxNE 空!\r\n");

    //读取数据(关闭ACK)
    id = I2C_ReceiveData();

    return id;
}

/*********************************************************************
 * @fn      LIS2DW12TR_WriteReg
 * @brief   向LIS2DW12TR指定寄存器写1字节
 * @param   reg: 寄存器地址
 * @param   data: 要写入的数据
 * @return  无
 */
void LIS2DW12TR_WriteReg(uint8_t reg, uint8_t data)
{
    // 等待总线空闲
    while(I2C_GetFlagStatus(I2C_FLAG_BUSY) != RESET);

    // 起始信号
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));

    // 发送设备写地址
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_WRITE, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    // 等待数据寄存器空
    while(I2C_GetFlagStatus(I2C_FLAG_TXE) != SET);

    // 发送寄存器地址
    I2C_SendData(reg);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    // 【关键补充】7. 再次等待数据寄存器为空(TxE=1)
    while(I2C_GetFlagStatus(I2C_FLAG_TXE) != SET);

    // 发送数据
    I2C_SendData(data);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    // 停止
    I2C_GenerateSTOP(ENABLE);
}

/*********************************************************************
 * @fn      LIS2DW12_ReadReg
 * @brief   从LIS2DW12TR指定寄存器读1字节
 * @param   reg: 寄存器地址
 * @return  读到的数据
 */
uint8_t LIS2DW12TR_ReadReg(uint8_t reg)
{
    uint8_t data = 0;

    // 等待总线空闲
    while(I2C_GetFlagStatus(I2C_FLAG_BUSY) != RESET);

    // 起始
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));

    // 写地址
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_WRITE, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    while(I2C_GetFlagStatus(I2C_FLAG_TXE) != SET);

    // 发送寄存器地址
    I2C_SendData(reg);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    // 重复起始
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));

    // 读地址
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_READ, I2C_Direction_Receiver);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
    
    //关闭ACK
    I2C_AcknowledgeConfig(DISABLE);

    // 停止
    I2C_GenerateSTOP(ENABLE);

    //等待数据寄存器空
    while(I2C_GetFlagStatus(I2C_FLAG_RXNE) != SET);

    // 读取数据
    data = I2C_ReceiveData();

    return data;
}

/*********************************************************************
 * @fn      LIS2DW12TR_Test_Write_Read
 * @brief   测试LIS2DW12读写函数功能（写0x55、0xAA -> 读回）
 */
void LIS2DW12TR_Test_Write_Read(void)
{
    uint8_t w_data = 0x55;
    uint8_t r_data = 0;

    PRINT("=========================================\r\n");
    PRINT("     LIS2DW12 读写寄存器测试开始\r\n");
    PRINT("测试寄存器: CTRL_REG2    地址: 0x21\r\n");
    PRINT("=========================================\r\n");

    // 1. 写入 0x55
    LIS2DW12TR_WriteReg(0x21, w_data);
    DelayMs(10);
    r_data = LIS2DW12TR_ReadReg(0x21);
    PRINT("写 0x55 读回: 0x%02X\r\n", r_data);

    // 2. 写入 0xAA
    w_data = 0xAA;
    LIS2DW12TR_WriteReg(0x21, w_data);
    DelayMs(10);
    r_data = LIS2DW12TR_ReadReg(0x21);
    PRINT("写 0xAA 读回: 0x%02X\r\n", r_data);

    PRINT("=========================================\r\n");
    if((r_data == 0xAA)/*  && (LIS2DW12_ReadReg(0x21) == 0xAA) */)
    {
        PRINT("读写函数测试：成功！\r\n");
    }
    else
    {
        PRINT("读写函数测试：失败！\r\n");
    }
    PRINT("=========================================\r\n");
}

/*********************************************************************
 * @fn      LIS2DW12TR_ReadMultiReg
 * @brief   从LIS2DW12TR指定寄存器开始连续读取多字节
 * @param   reg: 起始寄存器地址
 * @param   data: 存储读取数据的缓冲区指针
 * @param   len: 要读取的字节数（N≥2）
 * @return  无
 */
void LIS2DW12TR_ReadMultiReg(uint8_t reg, uint8_t *data, uint8_t len)
{
    uint8_t i;
    
    // 等待总线空闲
    while(I2C_GetFlagStatus(I2C_FLAG_BUSY) != RESET);
    
    // 起始
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));
    
    // 写地址（发送寄存器地址需要写操作）
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_WRITE, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
    
    while(I2C_GetFlagStatus(I2C_FLAG_TXE) != SET);
    
    // 发送起始寄存器地址，自动置1 bit7，启用地址自增
    I2C_SendData(reg | 0x80);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    
    // 重复起始
    I2C_GenerateSTART(ENABLE);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));
    
    // 读地址
    I2C_Send7bitAddress(LIS2DW12TR_ADDR_READ, I2C_Direction_Receiver);
    while(!I2C_CheckEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));

    // ========== 关键修复：加一次等待数据就绪 ==========
    while(I2C_GetFlagStatus(I2C_FLAG_RXNE) != SET);
    
    // 连续读取数据
    for(i = 0; i < len; i++)
    {
        // 最后一个字节：关闭ACK
        if(i == len - 1)
        {
            I2C_AcknowledgeConfig(DISABLE);
        }
        else
        {
            I2C_AcknowledgeConfig(ENABLE);
        }

        // 等待数据就绪
        while(!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_RECEIVED));
        data[i] = I2C_ReceiveData();
    }

    // 读取完所有字节后，再发送停止信号
    I2C_GenerateSTOP(ENABLE);
    I2C_AcknowledgeConfig(ENABLE);
}

/*********************************************************************
 * @fn      LIS2DW12_Test_MultiReadWrite
 * @brief   测试连续写 + 连续读 5个寄存器 (0x20~0x24)
 ******************************************************************************/
void LIS2DW12TR_Test_MultiReadWrite(void)
{
    uint8_t w_buf[5] = {0x11, 0x22, 0x33, 0x44, 0x55}; // 自定义测试数据
    uint8_t r_buf[5] = {0};
    uint8_t i;
    uint8_t err = 0;

    PRINT("\r\n=========================================\r\n");
    PRINT("    LIS2DW12 多寄存器读写综合测试\r\n");
    PRINT("=========================================\r\n");

    // ===================== 1. 依次写入 5 个寄存器 =====================
    PRINT("写入数据：");
    for(i=0; i<5; i++)
    {
        LIS2DW12TR_WriteReg(0x20 + i, w_buf[i]);
        PRINT("0x%02X ", w_buf[i]);
    }
    PRINT("\r\n");

    DelayMs(5);

    // ===================== 2. 【关键】单字节读取，验证写入成功 =====================
    PRINT("单字节读取验证：");
    for(i=0; i<5; i++)
    {
        uint8_t temp = LIS2DW12TR_ReadReg(0x20 + i); // 逐个读
        PRINT("0x%02X ", temp);

        if(temp != w_buf[i]) // 只要有一个不对，直接标记错误
        {
            err = 1;
        }
    }
    PRINT("\r\n");

    if(err == 1)
    {
        PRINT("写入失败！单字节读取不一致\r\n");
        PRINT("=========================================\r\n");
        return;
    }

    // ===================== 3. 多字节连续读取 =====================
    PRINT("多字节连续读取：");
    LIS2DW12TR_ReadMultiReg(0x20, r_buf, 5);
    for(i=0; i<5; i++)
    {
        PRINT("0x%02X ", r_buf[i]);
    }
    PRINT("\r\n");

    // ===================== 4. 最终对比 =====================
    for(i=0; i<5; i++)
    {
        if(w_buf[i] != r_buf[i])
        {
            err = 1;
            break;
        }
    }

    PRINT("=========================================\r\n");
    if(err == 0)
    {
        PRINT("多寄存器读写测试：全部成功！\r\n");
    }
    else
    {
        PRINT("多字节读取失败！\r\n");
    }
    PRINT("=========================================\r\n");
}
