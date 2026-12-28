# 注意：GNU make 自带 CC=cc，用 ?= 不会生效，所以这里直接赋值；
# 需要换编译器时用命令行覆盖，例如 make CC=clang。
CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra
LDLIBS := -lm

ifeq ($(OS),Windows_NT)
EXE := .exe
RM := del /f /q
else
EXE :=
RM := rm -f
endif

LIB_SRC := src/aabb.c src/hittable.c src/material.c src/camera.c src/bvh.c src/render.c
HEADERS := $(wildcard src/*.h)
TESTS := test_vec$(EXE) test_bvh$(EXE) test_render$(EXE)

.PHONY: all test bench clean

all: raytracer$(EXE)

# 一次编译成可执行文件，不留目标文件，clean 只需要删二进制和渲染结果。
raytracer$(EXE): $(LIB_SRC) src/main.c $(HEADERS)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) src/main.c $(LDLIBS)

test_vec$(EXE): tests/test_vec.c tests/test_util.h src/vec3.h
	$(CC) $(CFLAGS) -Isrc -o $@ tests/test_vec.c $(LDLIBS)

test_bvh$(EXE): tests/test_bvh.c tests/test_util.h $(HEADERS)
	$(CC) $(CFLAGS) -Isrc -o $@ tests/test_bvh.c $(LIB_SRC) $(LDLIBS)

test_render$(EXE): tests/test_render.c tests/test_util.h $(HEADERS)
	$(CC) $(CFLAGS) -Isrc -o $@ tests/test_render.c $(LIB_SRC) $(LDLIBS)

test: $(TESTS)
	./test_vec$(EXE)
	./test_bvh$(EXE)
	./test_render$(EXE)

bench: raytracer$(EXE)
	./raytracer$(EXE) --width 400 --height 225 --samples 50 --out bench-bvh.ppm
	./raytracer$(EXE) --width 400 --height 225 --samples 50 --no-bvh --out bench-list.ppm

clean:
	-$(RM) raytracer$(EXE) $(TESTS) *.ppm
