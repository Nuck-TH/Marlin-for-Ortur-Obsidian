# Marlin-for-Ortur-Obsidian
Ortur obsidian firmware

Slightly abridged contents of OPENSOURCE - Marlin_For_Obsidian_20210707.zip code release by Orthur with following deletions in Arduino_Core_STM32 to reduce repo size and avoid issues:

- Debug_ and Release_ dirs with build artefacts
- Following files in downloads dir:
  - CMSIS-5.5.1.tar.bz2
  - STM32-1.9.0.tar.bz2 
  - STM32F10x_FWLib.zip
  - STM32Tools-1.4.0-windows.tar.bz2
  - xpack-arm-none-eabi-gcc-9.2.1-1.1-win32-x32.zip
- .git dirs to avoid dirs being turned into submodules
  - Marlin_V2_STM32/libraries/CmBacktrace has changes on commit f1244876cd5aecdd371c3c535552ebb75b295ea7
  - Marlin_V2_STM32/libraries/STM32FreeRTOS has changes on commit bb0efc70fef1e6da3b0f73ea5a3429b3f23ce857
  - Marlin_V2_STM32/libraries/TFT_eSPI has changes on commit a6d50ea5ef6df5b13ea4b172ec6684abf98d490e

Untouched archive will be uploaded to release.