################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Vofa/Vofa.c 

COMPILED_SRCS += \
code/Vofa/Vofa.src 

C_DEPS += \
code/Vofa/Vofa.d 

OBJS += \
code/Vofa/Vofa.o 


# Each subdirectory must supply rules for building sources it contributes
code/Vofa/Vofa.src: ../code/Vofa/Vofa.c code/Vofa/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Vofa/Vofa.o: code/Vofa/Vofa.src code/Vofa/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-Vofa

clean-code-2f-Vofa:
	-$(RM) code/Vofa/Vofa.d code/Vofa/Vofa.o code/Vofa/Vofa.src

.PHONY: clean-code-2f-Vofa

