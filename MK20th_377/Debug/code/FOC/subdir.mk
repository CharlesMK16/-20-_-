################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/FOC/FOC.c \
../code/FOC/Fliter.c \
../code/FOC/GTM_PWM.c \
../code/FOC/GTM_PWM_ATOM.c \
../code/FOC/MT6701.c \
../code/FOC/Speed_PID.c 

COMPILED_SRCS += \
code/FOC/FOC.src \
code/FOC/Fliter.src \
code/FOC/GTM_PWM.src \
code/FOC/GTM_PWM_ATOM.src \
code/FOC/MT6701.src \
code/FOC/Speed_PID.src 

C_DEPS += \
code/FOC/FOC.d \
code/FOC/Fliter.d \
code/FOC/GTM_PWM.d \
code/FOC/GTM_PWM_ATOM.d \
code/FOC/MT6701.d \
code/FOC/Speed_PID.d 

OBJS += \
code/FOC/FOC.o \
code/FOC/Fliter.o \
code/FOC/GTM_PWM.o \
code/FOC/GTM_PWM_ATOM.o \
code/FOC/MT6701.o \
code/FOC/Speed_PID.o 


# Each subdirectory must supply rules for building sources it contributes
code/FOC/FOC.src: ../code/FOC/FOC.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/FOC.o: code/FOC/FOC.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/FOC/Fliter.src: ../code/FOC/Fliter.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/Fliter.o: code/FOC/Fliter.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/FOC/GTM_PWM.src: ../code/FOC/GTM_PWM.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/GTM_PWM.o: code/FOC/GTM_PWM.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/FOC/GTM_PWM_ATOM.src: ../code/FOC/GTM_PWM_ATOM.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/GTM_PWM_ATOM.o: code/FOC/GTM_PWM_ATOM.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/FOC/MT6701.src: ../code/FOC/MT6701.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/MT6701.o: code/FOC/MT6701.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/FOC/Speed_PID.src: ../code/FOC/Speed_PID.c code/FOC/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc37x "-fD:/MK/Competition/car/workplace/MK20th_377/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=3 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc37x -Y0 -N0 -Z0 -o "$@" "$<"
code/FOC/Speed_PID.o: code/FOC/Speed_PID.src code/FOC/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code-2f-FOC

clean-code-2f-FOC:
	-$(RM) code/FOC/FOC.d code/FOC/FOC.o code/FOC/FOC.src code/FOC/Fliter.d code/FOC/Fliter.o code/FOC/Fliter.src code/FOC/GTM_PWM.d code/FOC/GTM_PWM.o code/FOC/GTM_PWM.src code/FOC/GTM_PWM_ATOM.d code/FOC/GTM_PWM_ATOM.o code/FOC/GTM_PWM_ATOM.src code/FOC/MT6701.d code/FOC/MT6701.o code/FOC/MT6701.src code/FOC/Speed_PID.d code/FOC/Speed_PID.o code/FOC/Speed_PID.src

.PHONY: clean-code-2f-FOC

