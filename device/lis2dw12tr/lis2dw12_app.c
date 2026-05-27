#include "stdio.h"
#include "lis2dw12_reg.h"
#include "CH59x_common.h"
#include "lis2dw12tr.h"

// LIS2DW12_Init函数调试开关
#define LIS2DW12_Init_REG_DEBUG    0

extern stmdev_ctx_t* LIS2DW12_GetContext(void);
extern void LIS2DW12TR_I2C_Init(void);

static stmdev_ctx_t *ctx = NULL;
static lis2dw12_fs_t current_fs = LIS2DW12_2g;

// 初始化传感器
uint8_t LIS2DW12_Init(void)
{
    uint8_t device_id = 0;
    uint8_t retry = 0;

#if LIS2DW12_Init_REG_DEBUG
    uint8_t reg_val = 0;
    PRINT("\r\n--- LIS2DW12 CONFIG START ---\r\n");
#endif
    
    // 1. 初始化I2C硬件
    LIS2DW12TR_I2C_Init();
    DelayMs(10);
    
    // 2. 获取ST驱动上下文
    ctx = LIS2DW12_GetContext();
    if (ctx == NULL)
    {
        PRINT("Error: Get context failed!\r\n");
        return 1;
    }
    
    // 3. 读取设备ID（带重试）
    for (retry = 0; retry < 3; retry++)
    {
        lis2dw12_device_id_get(ctx, &device_id);
        PRINT("LIS2DW12 Device ID: 0x%02X (Expected: 0x44)\r\n", device_id);
        
        if (device_id == LIS2DW12_ID)
        {
            break;
        }
        DelayMs(10);
    }
    
    if (device_id != LIS2DW12_ID)
    {
        PRINT("Error: Device ID mismatch!\r\n");
        return 1;
    }
    
    // 4. 软件复位
    lis2dw12_reset_set(ctx);
#if LIS2DW12_Init_REG_DEBUG
    reg_val = LIS2DW12TR_ReadReg(0x21);
    PRINT("After reset: 0x21 = 0x%02X\r\n", reg_val);
#endif

    uint8_t reset_value = 1;
    do {
        DelayMs(1);
        lis2dw12_reset_get(ctx, &reset_value);
    } while(reset_value != 0);  // 等待软复位位自动清零

    ctx->mdelay(10);
    
    // 5. 设置块数据更新（避免读取时数据被更新）
    lis2dw12_block_data_update_set(ctx, PROPERTY_ENABLE);
#if LIS2DW12_Init_REG_DEBUG
    reg_val = LIS2DW12TR_ReadReg(0x21);
    PRINT("Set BDU: 0x21 = 0x%02X\r\n", reg_val);
#endif
    
    // 6. 设置量程为 ±2g
    current_fs = LIS2DW12_2g;
    lis2dw12_full_scale_set(ctx, current_fs);
#if LIS2DW12_Init_REG_DEBUG
    reg_val = LIS2DW12TR_ReadReg(0x25);
    PRINT("Set 2g: 0x25 = 0x%02X\r\n", reg_val);
#endif
    
    // 7. 设置数据输出速率 25Hz
    lis2dw12_data_rate_set(ctx, LIS2DW12_XL_ODR_25Hz);
#if LIS2DW12_Init_REG_DEBUG
    reg_val = LIS2DW12TR_ReadReg(0x20);
    PRINT("Set ODR25Hz: 0x20 = 0x%02X\r\n", reg_val);
    reg_val = LIS2DW12TR_ReadReg(0x22);
    PRINT("Set ODR25Hz: 0x22 = 0x%02X\r\n", reg_val);
#endif
    
    // 8. 设置工作模式为高性能模式
    lis2dw12_power_mode_set(ctx, LIS2DW12_HIGH_PERFORMANCE);
#if LIS2DW12_Init_REG_DEBUG
    reg_val = LIS2DW12TR_ReadReg(0x20);
    PRINT("Set MODEHIGH: 0x20 = 0x%02X\r\n", reg_val);
    reg_val = LIS2DW12TR_ReadReg(0x25);
    PRINT("Set MODEHIGH: 0x25 = 0x%02X\r\n", reg_val);
#endif
    
//     // 9. 启用地址自动递增
//     lis2dw12_auto_increment_set(ctx, PROPERTY_ENABLE);
// #if LIS2DW12_Init_REG_DEBUG
//     reg_val = LIS2DW12TR_ReadReg(0x21);
//     PRINT("Set AUTOINC: 0x21 = 0x%02X\r\n", reg_val);
// #endif
    
    // PRINT("LIS2DW12 Init Success!\r\n");
    // PRINT("  Full Scale: ±2g\r\n");
    // PRINT("  ODR: 100Hz\r\n");
    // PRINT("  Mode: High Performance\r\n");
    
    return 0;
}

// 获取加速度数据（返回mg值）
// 返回值: 0=成功, 1=数据未准备好
uint8_t LIS2DW12_GetAccel(float *accel_x_mg, float *accel_y_mg, float *accel_z_mg)
{
    uint8_t status_reg = 0;
    uint8_t raw_buf[6] = {0};
    int16_t raw_data[3] = {0};
    uint8_t xl, xh, yl, yh, zl, zh;
    
    if (ctx == NULL)
    {
        PRINT("GetAccel: ctx is NULL!\r\n");
        return 1;
    }
    
    // 读取 STATUS 寄存器
    status_reg = LIS2DW12TR_ReadReg(0x27);
    // 打印状态
    PRINT("STATUS=0x%02X\r\n", status_reg);
    
    // 检查 DRDY 位 (bit1) - 所有轴新数据就绪
    if (!(status_reg & 0x01))  // 0x01 = bit1 (DRDY)
    {
        PRINT("DRDY not set, return 1\r\n");
        return 1;  // 数据未准备好
    }
    // PRINT("DRDY set, reading data...\r\n");

    // 使用单字节读取（更可靠）
    xl = LIS2DW12TR_ReadReg(0x28);
    xh = LIS2DW12TR_ReadReg(0x29);
    yl = LIS2DW12TR_ReadReg(0x2A);
    yh = LIS2DW12TR_ReadReg(0x2B);
    zl = LIS2DW12TR_ReadReg(0x2C);
    zh = LIS2DW12TR_ReadReg(0x2D);
    PRINT("XL=0x%02X, XH=0x%02X, YL=0x%02X, YH=0x%02X, ZL=0x%02X, ZH=0x%02X\r\n",
        xl, xh, yl, yh, zl, zh);
    
    raw_data[0] = (int16_t)((xh << 8) | xl);
    raw_data[1] = (int16_t)((yh << 8) | yl);
    raw_data[2] = (int16_t)((zh << 8) | zl);

    // 转换前打印一次原始数据
    PRINT("[DATA] raw: X=%d, Y=%d, Z=%d\r\n", raw_data[0], raw_data[1], raw_data[2]);

    // 关键：14位左对齐数据，右移2位
    int16_t actual_x = raw_data[0] >> 2;
    int16_t actual_y = raw_data[1] >> 2;
    int16_t actual_z = raw_data[2] >> 2;
    
     // 使用 ST 库的转换函数（量程 ±2g）
    *accel_x_mg = lis2dw12_from_fs2_to_mg(actual_x);
    *accel_y_mg = lis2dw12_from_fs2_to_mg(actual_y);
    *accel_z_mg = lis2dw12_from_fs2_to_mg(actual_z);
    
    // // 读取原始加速度数据
    // LIS2DW12TR_ReadMultiReg(0x28, raw_buf, 6);
    
    // raw_data[0] = (int16_t)((raw_buf[1] << 8) | raw_buf[0]);
    // raw_data[1] = (int16_t)((raw_buf[3] << 8) | raw_buf[2]);
    // raw_data[2] = (int16_t)((raw_buf[5] << 8) | raw_buf[4]);

    // // 转换前打印一次原始数据
    // PRINT("[DATA] raw: X=%d, Y=%d, Z=%d\r\n", raw_data[0], raw_data[1], raw_data[2]);
    
    // // 转换为 mg
    // *accel_x_mg = lis2dw12_from_fs2_to_mg(raw_data[0]);
    // *accel_y_mg = lis2dw12_from_fs2_to_mg(raw_data[1]);
    // *accel_z_mg = lis2dw12_from_fs2_to_mg(raw_data[2]);
    
    return 0;
}

// 获取原始ADC值（调试用）
void LIS2DW12_GetRawData(int16_t *raw_x, int16_t *raw_y, int16_t *raw_z)
{
    int16_t raw_data[3] = {0};
    
    if (ctx != NULL)
    {
        lis2dw12_acceleration_raw_get(ctx, raw_data);
        *raw_x = raw_data[0];
        *raw_y = raw_data[1];
        *raw_z = raw_data[2];
    }
}
