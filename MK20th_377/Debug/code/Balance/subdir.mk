################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Balance/Balance.c 

COMPILED_SRCS += \
code/Balance/Balance.src 

C_DEPS += \
code/Balance/Balance.d 

OBJS += \
code/Balance/Balance.o 


# Each subdirectory must supply rules for building sources it contributes
code/Balance/Balance.src: ../code/Balance/Balance.c code/Balance/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Balance/Balance.o: code/Balance/Balance.src code/Balance/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-Balance

clean-code-2f-Balance:
	-$(RM) code/Balance/Balance.d code/Balance/Balance.o code/Balance/Balance.src

.PHONY: clean-code-2f-Balance

