CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++20 -I.
LDFLAGS = -lSDL3

# Список всех .cpp файлов (добавляйте новые сюда через пробел)
SRCS = main.cpp tools/pngloader.cpp input.cpp

# Автоматически превращаем .cpp в .o (объектные файлы)
OBJS = $(SRCS:.cpp=.o)
TARGET = minecraft2d

all: $(TARGET)

# Линковка всех объектных файлов в финальную программу
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Правило компиляции каждого .cpp в .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка временных файлов (вызывается командой make clean)
clean:
	rm -f $(OBJS) $(TARGET)


