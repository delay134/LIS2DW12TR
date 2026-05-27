//==================== 电路的引脚定义 ====================
#define LIS_SCL_PIN     GPIO_Pin_15  // PB15
#define LIS_SDA_PIN     GPIO_Pin_14  // PB14

//==================== LIS2DW12TR I2C 定义 ====================
#define SLAVE_ADDR             0x18    // LIS2DW12TR 7位设备地址
#define MASTER_ADDR            0x00    // 主模式，瞎填的,没有用到
#define LIS2DW12TR_ADDR_WRITE    0x30    // 设备写地址
#define LIS2DW12TR_ADDR_READ     0x31    // 设备读地址
#define LIS2DW12TR_WHO_AM_I      0x0F    // ID寄存器
#define LIS2DW12TR_ID            0x44    // 正确ID值

#define WHO_AM_I        0

void LIS2DW12TR_I2C_Init(void);
uint8_t LIS2DW12TR_ReadID(void);
void LIS2DW12TR_WriteReg(uint8_t reg, uint8_t data);
uint8_t LIS2DW12TR_ReadReg(uint8_t reg);
void LIS2DW12TR_ReadMultiReg(uint8_t reg, uint8_t *data, uint8_t len);

void LIS2DW12TR_Test_Write_Read(void);
void LIS2DW12TR_Test_MultiReadWrite(void);
