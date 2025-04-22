################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/PurpleMood/PurpleMood.c 

COMPILED_SRCS += \
code/PurpleMood/PurpleMood.src 

C_DEPS += \
code/PurpleMood/PurpleMood.d 

OBJS += \
code/PurpleMood/PurpleMood.o 


# Each subdirectory must supply rules for building sources it contributes
code/PurpleMood/PurpleMood.src: ../code/PurpleMood/PurpleMood.c code/PurpleMood/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/PurpleMood/PurpleMood.o: code/PurpleMood/PurpleMood.src code/PurpleMood/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-PurpleMood

clean-code-2f-PurpleMood:
	-$(RM) code/PurpleMood/PurpleMood.d code/PurpleMood/PurpleMood.o code/PurpleMood/PurpleMood.src

.PHONY: clean-code-2f-PurpleMood

