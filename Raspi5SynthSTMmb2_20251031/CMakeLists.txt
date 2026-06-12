cmake_minimum_required(VERSION 3.15)

project(Raspi5SynthSTMmb2_20251031 LANGUAGES C CXX ASM)

find_bsp(ID com.sysprogs.project_importers.stm32.cubemx SOURCE_PROJECT Raspi5SynthSTMmb2_20251031.ioc)

add_bsp_based_executable(
	NAME Raspi5SynthSTMmb2_20251031
	GENERATE_BIN
	GENERATE_MAP
	SOURCES ${BSP_ROOT}/midi.h ${BSP_ROOT}/midi.c)

