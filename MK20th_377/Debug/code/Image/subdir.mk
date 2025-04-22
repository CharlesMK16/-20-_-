################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Image/Image.c \
../code/Image/image_Grey.c 

COMPILED_SRCS += \
code/Image/Image.src \
code/Image/image_Grey.src 

C_DEPS += \
code/Image/Image.d \
code/Image/image_Grey.d 

OBJS += \
code/Image/Image.o \
code/Image/image_Grey.o 


# Each subdirectory must supply rules for building sources it contributes
code/Image/Image.src: ../code/Image/Image.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/Image.o: code/Image/Image.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/Image/image_Grey.src: ../code/Image/image_Grey.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/image_Grey.o: code/Image/image_Grey.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-Image

clean-code-2f-Image:
	-$(RM) code/Image/Image.d code/Image/Image.o code/Image/Image.src code/Image/image_Grey.d code/Image/image_Grey.o code/Image/image_Grey.src

.PHONY: clean-code-2f-Image

