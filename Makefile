CXX = g++
BUILD_DIR = build
TARGET = game

SDL_CFLAGS := $(shell pkg-config --cflags sdl3 2>/dev/null)
SDL_LIBS := $(shell pkg-config --libs sdl3 2>/dev/null || echo -lSDL3)
LDFLAGS = $(SDL_LIBS)

# 1. Ищем все папки внутри проекта (исключая скрытые, build, assets и run_game)
ALL_DIRS := $(shell find . -not -path '*/.*' -not -path './$(BUILD_DIR)*' -not -path './assets*' -not -path './run_game*' -type d | sort)
CLEAN_DIRS := $(patsubst ./%,%,$(ALL_DIRS))
INC_FLAGS := $(addprefix -I,$(CLEAN_DIRS))
ABS_INC_FLAGS := $(addprefix -I$(CURDIR)/,$(CLEAN_DIRS))

CXXFLAGS = -Wall -Wextra -std=c++20 $(INC_FLAGS) $(SDL_CFLAGS)
DEPFLAGS = -MMD -MP

# 2. Ищем все .cpp файлы по всему проекту (кроме build, assets, run_game и скрытых папок)
SRCS := $(shell find . -not -path '*/.*' -not -path './$(BUILD_DIR)*' -not -path './assets*' -not -path './run_game*' -name '*.cpp' | sort)
CLEAN_SRCS := $(patsubst ./%,%,$(SRCS))

# 3. Превращаем пути вроде include/tools/pngloader.cpp в build/include/tools/pngloader.o
OBJS := $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(CLEAN_SRCS))
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Компиляция каждого .cpp в зеркальную папку внутри build/
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

# Генерация compile_commands.json и compile_flags.txt для clangd
lsp:
	@printf "%s\n" -std=c++20 $(ABS_INC_FLAGS) $(SDL_CFLAGS) > compile_flags.txt
	@python3 -c 'import json, os, shlex, sys; root = sys.argv[1]; cxx = sys.argv[2]; flags = shlex.split(sys.argv[3]); srcs = shlex.split(sys.argv[4]); db = [{"directory": root, "file": os.path.join(root, s), "arguments": [cxx, *flags, "-c", s]} for s in srcs]; open("compile_commands.json", "w", encoding="utf-8").write(json.dumps(db, indent=2) + "\n")' "$(CURDIR)" "$(CXX)" "$(CXXFLAGS)" "$(CLEAN_SRCS)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all lsp run clean
