# C++ GLFW + GLAD project Makefile (Linux / X11)

CC       := gcc
CXX      := g++
TARGET   := app
BUILD    := build

GLFW_DIR := third-party/glfw-3.5.1
GLAD_DIR := third-party/glad/glad

# Project sources
SRCS     := $(wildcard src/*.cpp)
HDRS     := $(wildcard src/*.h)
OBJS     := $(patsubst src/%.cpp,$(BUILD)/src/%.o,$(SRCS))

# GLAD
GLAD_SRC := $(GLAD_DIR)/src/gl.c
GLAD_OBJ := $(BUILD)/glad/gl.o

# GLFW (X11 backend)
GLFW_SRCS := \
	context.c init.c input.c monitor.c platform.c vulkan.c window.c \
	egl_context.c osmesa_context.c \
	null_init.c null_monitor.c null_window.c null_joystick.c \
	posix_time.c posix_thread.c posix_module.c \
	x11_init.c x11_monitor.c x11_window.c xkb_unicode.c glx_context.c \
	linux_joystick.c posix_poll.c

GLFW_OBJS := $(patsubst %.c,$(BUILD)/glfw/%.o,$(GLFW_SRCS))
GLFW_FULL_SRCS := $(patsubst %.c,$(GLFW_DIR)/src/%.c,$(GLFW_SRCS))

X11_LIBS := $(shell pkg-config --libs x11 xrandr xinerama xcursor xi) -ldl -lpthread -lm

INCLUDES := -I$(GLFW_DIR)/include -I$(GLAD_DIR)/include -Isrc

CFLAGS   := -O2 -D_DEFAULT_SOURCE -D_GLFW_X11 $(INCLUDES)
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra $(INCLUDES)
LDFLAGS  :=
LDLIBS   := $(X11_LIBS)

.PHONY: all run clean

all: $(TARGET) compile_commands.json

src/gl.hpp: third-party/glad/glad/include/glad/gl.h tools/gen_gl_wrappers.py
	python3 tools/gen_gl_wrappers.py $< $@

$(OBJS): src/gl.hpp $(HDRS)

compile_commands.json: tools/gen_compile_commands.py $(SRCS) $(HDRS) $(GLAD_SRC) $(GLFW_FULL_SRCS)
	python3 tools/gen_compile_commands.py "$(CXX)" "$(CXXFLAGS)" "$(CC)" "$(CFLAGS)" "$(SRCS)" "$(GLAD_SRC) $(GLFW_FULL_SRCS)"

$(TARGET): $(OBJS) $(GLAD_OBJ) $(GLFW_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD)/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(GLAD_OBJ): $(GLAD_SRC)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/glfw/%.o: $(GLFW_DIR)/src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD) $(TARGET)
