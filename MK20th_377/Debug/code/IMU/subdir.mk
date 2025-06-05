################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/IMU/MKMath.c \
../code/IMU/MahonyAHRS.c 

COMPILED_SRCS += \
code/IMU/MKMath.src \
code/IMU/MahonyAHRS.src 

C_DEPS += \
code/IMU/MKMath.d \
code/IMU/MahonyAHRS.d 

OBJS += \
code/IMU/MKMath.o \
code/IMU/MahonyAHRS.o 


# Each subdirectory must supply rules for building sources it contributes
code/IMU/MKMath.src: ../code/IMU/MKMath.c code/IMU/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/IMU/MKMath.o: code/IMU/MKMath.src code/IMU/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/IMU/MahonyAHRS.src: ../code/IMU/MahonyAHRS.c code/IMU/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/IMU/MahonyAHRS.o: code/IMU/MahonyAHRS.src code/IMU/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-IMU

clean-code-2f-IMU:
	-$(RM) code/IMU/MKMath.d code/IMU/MKMath.o code/IMU/MKMath.src code/IMU/MahonyAHRS.d code/IMU/MahonyAHRS.o code/IMU/MahonyAHRS.src

.PHONY: clean-code-2f-IMU

