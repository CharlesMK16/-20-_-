################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Battery/Bat.c 

COMPILED_SRCS += \
code/Battery/Bat.src 

C_DEPS += \
code/Battery/Bat.d 

OBJS += \
code/Battery/Bat.o 


# Each subdirectory must supply rules for building sources it contributes
code/Battery/Bat.src: ../code/Battery/Bat.c code/Battery/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Battery/Bat.o: code/Battery/Bat.src code/Battery/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-Battery

clean-code-2f-Battery:
	-$(RM) code/Battery/Bat.d code/Battery/Bat.o code/Battery/Bat.src

.PHONY: clean-code-2f-Battery

