"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/19355/workspace_ccstheia/Episode2" -I"C:/Users/19355/workspace_ccstheia/Episode2/Debug" -I"C:/TI/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_10_00_04/source" -gdwarf-3 -Wall -MMD -MP -MF"empty.d_raw" -MT"empty.o"  @"./device.opt"  -o"empty.o" "../empty.c"
[0]../empty.c:65:66: error: too few arguments to function call, expected 2, have 1
   65 |             while (!(DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST) & DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      |                      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~              ^
[1]C:/TI/mspm0_sdk_2_10_00_04/source\ti/driverlib/dl_adc12.h:2022:26: note: 'DL_ADC12_getRawInterruptStatus' declared here
 2022 | __STATIC_INLINE uint32_t DL_ADC12_getRawInterruptStatus(
      |                          ^
 2023 |     const ADC12_Regs *adc12, uint32_t interruptMask)
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
1 error generated.
Arm Compiler - building file: "../User/Sensor/gw_analogue.c"
"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/19355/workspace_ccstheia/Episode2" -I"C:/Users/19355/workspace_ccstheia/Episode2/Debug" -I"C:/TI/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_10_00_04/source" -gdwarf-3 -Wall -MMD -MP -MF"User/Sensor/gw_analogue.d_raw" -MT"User/Sensor/gw_analogue.o"  @"./device.opt"  -o"User/Sensor/gw_analogue.o" "../User/Sensor/gw_analogue.c"
[2]../User/Sensor/gw_analogue.c:126:58: error: too few arguments to function call, expected 2, have 1
  126 |     while (!(DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST) & DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      |              ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~              ^
[3]C:/TI/mspm0_sdk_2_10_00_04/source\ti/driverlib/dl_adc12.h:2022:26: note: 'DL_ADC12_getRawInterruptStatus' declared here
 2022 | __STATIC_INLINE uint32_t DL_ADC12_getRawInterruptStatus(
      |                          ^
 2023 |     const ADC12_Regs *adc12, uint32_t interruptMask)
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
[4]../User/Sensor/gw_analogue.c:146:60: error: too few arguments to function call, expected 2, have 1
  146 |       while (!(DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST) & DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      |                ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~              ^
[5]C:/TI/mspm0_sdk_2_10_00_04/source\ti/driverlib/dl_adc12.h:2022:26: note: 'DL_ADC12_getRawInterruptStatus' declared here
 2022 | __STATIC_INLINE uint32_t DL_ADC12_getRawInterruptStatus(
      |                          ^
 2023 |     const ADC12_Regs *adc12, uint32_t interruptMask)
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
[6]../User/Sensor/gw_analogue.c:167:60: error: too few arguments to function call, expected 2, have 1
  167 |       while (!(DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST) & DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      |                ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~              ^
[7]C:/TI/mspm0_sdk_2_10_00_04/source\ti/driverlib/dl_adc12.h:2022:26: note: 'DL_ADC12_getRawInterruptStatus' declared here
 2022 | __STATIC_INLINE uint32_t DL_ADC12_getRawInterruptStatus(
      |                          ^
 2023 |     const ADC12_Regs *adc12, uint32_t interruptMask)
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
3 errors generated.
[8]gmake: Target 'all' not remade because of errors.

**** Build finished ****
