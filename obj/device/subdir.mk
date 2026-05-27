################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../device/lis2dw12tr.c 

C_DEPS += \
./device/lis2dw12tr.d 

OBJS += \
./device/lis2dw12tr.o 

DIR_OBJS += \
./device/*.o \

DIR_DEPS += \
./device/*.d \

DIR_EXPANDS += \
./device/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
device/%.o: ../device/%.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -I"z:/xingyu_hu/test/LIS2DW12TR/StdPeriphDriver/inc" -I"z:/xingyu_hu/test/LIS2DW12TR/RVMSIS" -I"z:/xingyu_hu/test/LIS2DW12TR/device" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

