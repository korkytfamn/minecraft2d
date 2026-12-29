CXX = g++
BUILD_DIR = build
TARGET = game
LDFLAGS = -lSDL3

# 1. Ищем все папки внутри minecraft2d (исключая скрытые вроде .git, а также build и assets)
ALL_DIRS = $(shell find . -not -path '*/.*' -not -path './$(BUILD_DIR)*' -not -path './assets*' -type d)
INC_FLAGS = $(addprefix -I,$(ALL_DIRS))

CXXFLAGS = -Wall -Wextra -std=c++20 $(INC_FLAGS)

# 2. Ищем все .cpp файлы по всему проекту (кроме build и скрытых папок)
SRCS = $(shell find . -not -path '*/.*' -not -path './$(BUILD_DIR)*' -name '*.cpp')

# 3. Превращаем пути вроде ./tools/math.cpp в build/tools/math.o
OBJS = $(patsubst ./%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Компиляция каждого .cpp в зеркальную папку внутри build/
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Генерация файла флагов для clangd
lsp:
	@printf "%s\n" -std=c++20 $(INC_FLAGS) > compile_flags.txt

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all lsp run clean
