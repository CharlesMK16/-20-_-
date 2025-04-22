################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/IMU/AttitudeSolve.c \
../code/IMU/MKMath.c 

COMPILED_SRCS += \
code/IMU/AttitudeSolve.src \
code/IMU/MKMath.src 

C_DEPS += \
code/IMU/AttitudeSolve.d \
code/IMU/MKMath.d 

OBJS += \
code/IMU/AttitudeSolve.o \
code/IMU/MKMath.o 


# Each subdirectory must supply rules for building sources it contributes
code/IMU/AttitudeSolve.src: ../code/IMU/AttitudeSolve.c code/IMU/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/IMU/AttitudeSolve.o: code/IMU/AttitudeSolve.src code/IMU/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/IMU/MKMath.src: ../code/IMU/MKMath.c code/IMU/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/IMU/MKMath.o: code/IMU/MKMath.src code/IMU/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-IMU

clean-code-2f-IMU:
	-$(RM) code/IMU/AttitudeSolve.d code/IMU/AttitudeSolve.o code/IMU/AttitudeSolve.src code/IMU/MKMath.d code/IMU/MKMath.o code/IMU/MKMath.src

.PHONY: clean-code-2f-IMU

