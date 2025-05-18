################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Image/Image_Adding.c \
../code/Image/Image_Basic.c \
../code/Image/Image_Elements.c \
../code/Image/Image_Main.c 

COMPILED_SRCS += \
code/Image/Image_Adding.src \
code/Image/Image_Basic.src \
code/Image/Image_Elements.src \
code/Image/Image_Main.src 

C_DEPS += \
code/Image/Image_Adding.d \
code/Image/Image_Basic.d \
code/Image/Image_Elements.d \
code/Image/Image_Main.d 

OBJS += \
code/Image/Image_Adding.o \
code/Image/Image_Basic.o \
code/Image/Image_Elements.o \
code/Image/Image_Main.o 


# Each subdirectory must supply rules for building sources it contributes
code/Image/Image_Adding.src: ../code/Image/Image_Adding.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/Image_Adding.o: code/Image/Image_Adding.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/Image/Image_Basic.src: ../code/Image/Image_Basic.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/Image_Basic.o: code/Image/Image_Basic.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/Image/Image_Elements.src: ../code/Image/Image_Elements.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/Image_Elements.o: code/Image/Image_Elements.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/Image/Image_Main.src: ../code/Image/Image_Main.c code/Image/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/Image/Image_Main.o: code/Image/Image_Main.src code/Image/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-Image

clean-code-2f-Image:
	-$(RM) code/Image/Image_Adding.d code/Image/Image_Adding.o code/Image/Image_Adding.src code/Image/Image_Basic.d code/Image/Image_Basic.o code/Image/Image_Basic.src code/Image/Image_Elements.d code/Image/Image_Elements.o code/Image/Image_Elements.src code/Image/Image_Main.d code/Image/Image_Main.o code/Image/Image_Main.src

.PHONY: clean-code-2f-Image

