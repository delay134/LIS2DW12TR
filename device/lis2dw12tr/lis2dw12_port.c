#include "lis2dw12_reg.h"
#include "CH59x_common.h"

// ==================== 引用您已有的I2C函数 ====================
extern void LIS2DW12TR_WriteReg(uint8_t reg, uint8_t data);
extern uint8_t LIS2DW12TR_ReadReg(uint8_t reg);
extern void LIS2DW12TR_ReadMultiReg(uint8_t reg, uint8_t *data, uint8_t len);

// ST驱动上下文（全局变量）
static stmdev_ctx_t lis2dw12_ctx;

// ==================== ST写函数适配 ====================
// ST要求: 可以连续写多个寄存器
// 您的函数: 只能单字节写
// 解决方法: 循环调用多次单字节写
static int32_t lis2dw12_i2c_write(void *handle, uint8_t reg, const uint8_t *buf, uint16_t len)
{
    (void)handle;  // 不使用handle参数
    
    for (uint16_t i = 0; i < len; i++)
    {
        LIS2DW12TR_WriteReg(reg + i, buf[i]);
    }
    
    return 0;  // 返回0表示成功
}

// ==================== ST读函数适配 ====================
static int32_t lis2dw12_i2c_read(void *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    (void)handle;
    
    if (len == 1)
    {
        // 单字节读取
        *buf = LIS2DW12TR_ReadReg(reg);
    }
    else
    {
        // 多字节读取（寄存器地址自动递增）
        LIS2DW12TR_ReadMultiReg(reg, buf, len);
    }
    
    return 0;
}

// ==================== 延时函数适配 ====================
static void lis2dw12_delay_ms(uint32_t ms)
{
    DelayMs(ms);
}

// ==================== 获取ST驱动上下文 ====================
stmdev_ctx_t* LIS2DW12_GetContext(void)
{
    // 填充函数指针
    lis2dw12_ctx.write_reg = lis2dw12_i2c_write;
    lis2dw12_ctx.read_reg = lis2dw12_i2c_read;
    lis2dw12_ctx.mdelay = lis2dw12_delay_ms;
    lis2dw12_ctx.handle = NULL;
    
    return &lis2dw12_ctx;
}
