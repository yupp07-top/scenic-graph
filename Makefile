# 编译器
CC = gcc
# 编译选项：开启所有警告，包含头文件路径，C99标准
CFLAGS = -Wall -Wextra -pedantic -std=c99 -I./include
# 链接选项
LDFLAGS =

# 目标可执行文件
TARGET = scenic_graph_b.exe

# 源文件
SRCS = src/graph.c src/main.c
# 头文件（用于依赖追踪）
HDRS = include/graph.h

# 默认目标
all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o $@ $(LDFLAGS)

# 清理
clean:
	rm -f $(TARGET)

# 运行
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run