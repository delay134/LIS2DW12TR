################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../device/lis2dw12tr/lis2dw12_app.c \
../device/lis2dw12tr/lis2dw12_port.c \
../device/lis2dw12tr/lis2dw12_reg.c \
../device/lis2dw12tr/lis2dw12tr.c 

C_DEPS += \
./device/lis2dw12tr/lis2dw12_app.d \
./device/lis2dw12tr/lis2dw12_port.d \
./device/lis2dw12tr/lis2dw12_reg.d \
./device/lis2dw12tr/lis2dw12tr.d 

OBJS += \
./device/lis2dw12tr/lis2dw12_app.o \
./device/lis2dw12tr/lis2dw12_port.o \
./device/lis2dw12tr/lis2dw12_reg.o \
./device/lis2dw12tr/lis2dw12tr.o 

DIR_OBJS += \
./device/lis2dw12tr/*.o \

DIR_DEPS += \
./device/lis2dw12tr/*.d \

DIR_EXPANDS += \
./device/lis2dw12tr/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
device/lis2dw12tr/%.o: ../device/lis2dw12tr/%.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -I"z:/xingyu_hu/test/LIS2DW12TR/StdPeriphDriver/inc" -I"z:/xingyu_hu/test/LIS2DW12TR/RVMSIS" -I"z:/xingyu_hu/test/LIS2DW12TR/device/lis2dw12tr" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

