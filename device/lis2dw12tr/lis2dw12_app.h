#ifndef LIS2DW12_APP_H
#define LIS2DW12_APP_H

#include <stdint.h>

// 初始化传感器
// 返回值: 0=成功, 1=失败
uint8_t LIS2DW12_Init(void);

// 获取加速度数据（轮询方式）
// 参数: 输出加速度数据，单位mg
// 返回值: 0=数据有效, 1=数据未准备好
uint8_t LIS2DW12_GetAccel(float *accel_x_mg, float *accel_y_mg, float *accel_z_mg);

// 获取原始ADC值（调试用）
void LIS2DW12_GetRawData(int16_t *raw_x, int16_t *raw_y, int16_t *raw_z);

#endif
