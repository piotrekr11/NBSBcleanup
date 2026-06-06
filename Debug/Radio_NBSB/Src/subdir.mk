################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Radio_NBSB/Src/alt_driver.c \
../Radio_NBSB/Src/apploops.c \
../Radio_NBSB/Src/channel_sim.c \
../Radio_NBSB/Src/codec.c \
../Radio_NBSB/Src/content_def.c \
../Radio_NBSB/Src/cout.c \
../Radio_NBSB/Src/crc.c \
../Radio_NBSB/Src/crypto.c \
../Radio_NBSB/Src/demo_sequence.c \
../Radio_NBSB/Src/frame_former.c \
../Radio_NBSB/Src/frame_parser.c \
../Radio_NBSB/Src/globals.c \
../Radio_NBSB/Src/gpio.c \
../Radio_NBSB/Src/hamming.c \
../Radio_NBSB/Src/hard.c \
../Radio_NBSB/Src/hmac.c \
../Radio_NBSB/Src/interleaver.c \
../Radio_NBSB/Src/irq.c \
../Radio_NBSB/Src/memory.c \
../Radio_NBSB/Src/payload_length.c \
../Radio_NBSB/Src/radio.c \
../Radio_NBSB/Src/rpt.c \
../Radio_NBSB/Src/scan.c \
../Radio_NBSB/Src/seq.c \
../Radio_NBSB/Src/spi.c \
../Radio_NBSB/Src/time.c \
../Radio_NBSB/Src/timer.c \
../Radio_NBSB/Src/tools.c 

OBJS += \
./Radio_NBSB/Src/alt_driver.o \
./Radio_NBSB/Src/apploops.o \
./Radio_NBSB/Src/channel_sim.o \
./Radio_NBSB/Src/codec.o \
./Radio_NBSB/Src/content_def.o \
./Radio_NBSB/Src/cout.o \
./Radio_NBSB/Src/crc.o \
./Radio_NBSB/Src/crypto.o \
./Radio_NBSB/Src/demo_sequence.o \
./Radio_NBSB/Src/frame_former.o \
./Radio_NBSB/Src/frame_parser.o \
./Radio_NBSB/Src/globals.o \
./Radio_NBSB/Src/gpio.o \
./Radio_NBSB/Src/hamming.o \
./Radio_NBSB/Src/hard.o \
./Radio_NBSB/Src/hmac.o \
./Radio_NBSB/Src/interleaver.o \
./Radio_NBSB/Src/irq.o \
./Radio_NBSB/Src/memory.o \
./Radio_NBSB/Src/payload_length.o \
./Radio_NBSB/Src/radio.o \
./Radio_NBSB/Src/rpt.o \
./Radio_NBSB/Src/scan.o \
./Radio_NBSB/Src/seq.o \
./Radio_NBSB/Src/spi.o \
./Radio_NBSB/Src/time.o \
./Radio_NBSB/Src/timer.o \
./Radio_NBSB/Src/tools.o 

C_DEPS += \
./Radio_NBSB/Src/alt_driver.d \
./Radio_NBSB/Src/apploops.d \
./Radio_NBSB/Src/channel_sim.d \
./Radio_NBSB/Src/codec.d \
./Radio_NBSB/Src/content_def.d \
./Radio_NBSB/Src/cout.d \
./Radio_NBSB/Src/crc.d \
./Radio_NBSB/Src/crypto.d \
./Radio_NBSB/Src/demo_sequence.d \
./Radio_NBSB/Src/frame_former.d \
./Radio_NBSB/Src/frame_parser.d \
./Radio_NBSB/Src/globals.d \
./Radio_NBSB/Src/gpio.d \
./Radio_NBSB/Src/hamming.d \
./Radio_NBSB/Src/hard.d \
./Radio_NBSB/Src/hmac.d \
./Radio_NBSB/Src/interleaver.d \
./Radio_NBSB/Src/irq.d \
./Radio_NBSB/Src/memory.d \
./Radio_NBSB/Src/payload_length.d \
./Radio_NBSB/Src/radio.d \
./Radio_NBSB/Src/rpt.d \
./Radio_NBSB/Src/scan.d \
./Radio_NBSB/Src/seq.d \
./Radio_NBSB/Src/spi.d \
./Radio_NBSB/Src/time.d \
./Radio_NBSB/Src/timer.d \
./Radio_NBSB/Src/tools.d 


# Each subdirectory must supply rules for building sources it contributes
Radio_NBSB/Src/%.o Radio_NBSB/Src/%.su Radio_NBSB/Src/%.cyclo: ../Radio_NBSB/Src/%.c Radio_NBSB/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32U545xx -c -I../Core/Inc -I"C:/ST/STM32CubeExpansion_Crypto_V4.6.0/Middlewares/ST/STM32_Cryptographic/include" -I"C:/Users/adams/STM32CubeIDE/workspace_1.14.1/NBSB_Projekt/Radio_NBSB/Inc" -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Radio_NBSB-2f-Src

clean-Radio_NBSB-2f-Src:
	-$(RM) ./Radio_NBSB/Src/alt_driver.cyclo ./Radio_NBSB/Src/alt_driver.d ./Radio_NBSB/Src/alt_driver.o ./Radio_NBSB/Src/alt_driver.su ./Radio_NBSB/Src/apploops.cyclo ./Radio_NBSB/Src/apploops.d ./Radio_NBSB/Src/apploops.o ./Radio_NBSB/Src/apploops.su ./Radio_NBSB/Src/channel_sim.cyclo ./Radio_NBSB/Src/channel_sim.d ./Radio_NBSB/Src/channel_sim.o ./Radio_NBSB/Src/channel_sim.su ./Radio_NBSB/Src/codec.cyclo ./Radio_NBSB/Src/codec.d ./Radio_NBSB/Src/codec.o ./Radio_NBSB/Src/codec.su ./Radio_NBSB/Src/content_def.cyclo ./Radio_NBSB/Src/content_def.d ./Radio_NBSB/Src/content_def.o ./Radio_NBSB/Src/content_def.su ./Radio_NBSB/Src/cout.cyclo ./Radio_NBSB/Src/cout.d ./Radio_NBSB/Src/cout.o ./Radio_NBSB/Src/cout.su ./Radio_NBSB/Src/crc.cyclo ./Radio_NBSB/Src/crc.d ./Radio_NBSB/Src/crc.o ./Radio_NBSB/Src/crc.su ./Radio_NBSB/Src/crypto.cyclo ./Radio_NBSB/Src/crypto.d ./Radio_NBSB/Src/crypto.o ./Radio_NBSB/Src/crypto.su ./Radio_NBSB/Src/demo_sequence.cyclo ./Radio_NBSB/Src/demo_sequence.d ./Radio_NBSB/Src/demo_sequence.o ./Radio_NBSB/Src/demo_sequence.su ./Radio_NBSB/Src/frame_former.cyclo ./Radio_NBSB/Src/frame_former.d ./Radio_NBSB/Src/frame_former.o ./Radio_NBSB/Src/frame_former.su ./Radio_NBSB/Src/frame_parser.cyclo ./Radio_NBSB/Src/frame_parser.d ./Radio_NBSB/Src/frame_parser.o ./Radio_NBSB/Src/frame_parser.su ./Radio_NBSB/Src/globals.cyclo ./Radio_NBSB/Src/globals.d ./Radio_NBSB/Src/globals.o ./Radio_NBSB/Src/globals.su ./Radio_NBSB/Src/gpio.cyclo ./Radio_NBSB/Src/gpio.d ./Radio_NBSB/Src/gpio.o ./Radio_NBSB/Src/gpio.su ./Radio_NBSB/Src/hamming.cyclo ./Radio_NBSB/Src/hamming.d ./Radio_NBSB/Src/hamming.o ./Radio_NBSB/Src/hamming.su ./Radio_NBSB/Src/hard.cyclo ./Radio_NBSB/Src/hard.d ./Radio_NBSB/Src/hard.o ./Radio_NBSB/Src/hard.su ./Radio_NBSB/Src/hmac.cyclo ./Radio_NBSB/Src/hmac.d ./Radio_NBSB/Src/hmac.o ./Radio_NBSB/Src/hmac.su ./Radio_NBSB/Src/interleaver.cyclo ./Radio_NBSB/Src/interleaver.d ./Radio_NBSB/Src/interleaver.o ./Radio_NBSB/Src/interleaver.su ./Radio_NBSB/Src/irq.cyclo ./Radio_NBSB/Src/irq.d ./Radio_NBSB/Src/irq.o ./Radio_NBSB/Src/irq.su ./Radio_NBSB/Src/memory.cyclo ./Radio_NBSB/Src/memory.d ./Radio_NBSB/Src/memory.o ./Radio_NBSB/Src/memory.su ./Radio_NBSB/Src/payload_length.cyclo ./Radio_NBSB/Src/payload_length.d ./Radio_NBSB/Src/payload_length.o ./Radio_NBSB/Src/payload_length.su ./Radio_NBSB/Src/radio.cyclo ./Radio_NBSB/Src/radio.d ./Radio_NBSB/Src/radio.o ./Radio_NBSB/Src/radio.su ./Radio_NBSB/Src/rpt.cyclo ./Radio_NBSB/Src/rpt.d ./Radio_NBSB/Src/rpt.o ./Radio_NBSB/Src/rpt.su ./Radio_NBSB/Src/scan.cyclo ./Radio_NBSB/Src/scan.d ./Radio_NBSB/Src/scan.o ./Radio_NBSB/Src/scan.su ./Radio_NBSB/Src/seq.cyclo ./Radio_NBSB/Src/seq.d ./Radio_NBSB/Src/seq.o ./Radio_NBSB/Src/seq.su ./Radio_NBSB/Src/spi.cyclo ./Radio_NBSB/Src/spi.d ./Radio_NBSB/Src/spi.o ./Radio_NBSB/Src/spi.su ./Radio_NBSB/Src/time.cyclo ./Radio_NBSB/Src/time.d ./Radio_NBSB/Src/time.o ./Radio_NBSB/Src/time.su ./Radio_NBSB/Src/timer.cyclo ./Radio_NBSB/Src/timer.d ./Radio_NBSB/Src/timer.o ./Radio_NBSB/Src/timer.su ./Radio_NBSB/Src/tools.cyclo ./Radio_NBSB/Src/tools.d ./Radio_NBSB/Src/tools.o ./Radio_NBSB/Src/tools.su

.PHONY: clean-Radio_NBSB-2f-Src

