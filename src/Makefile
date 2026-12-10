CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
CC       := gcc
CFLAGS   := -std=c99 -Wall -Wextra -g
DIRS     := ui business/model business/control business/exception \
            business/validation business/repository business/log \
            business/report business/command business/memento business/sorteio business/observer business/checagem business/escudo infra
LIB_SRCS := $(wildcard $(addsuffix /*.cpp,$(DIRS)))
HDRS     := $(wildcard $(addsuffix /*.h,$(DIRS)))
# Bibliotecas externas em C (ver infra/externo/): compiladas como C.
C_SRCS   := $(wildcard infra/externo/*/*.c)
C_OBJS   := $(C_SRCS:.c=.o)
SRCS     := main.cpp $(LIB_SRCS)
TARGET   := rpg
TEST_DIR := ../test
TEST_BIN := $(TEST_DIR)/test_runner
TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)

$(TARGET): $(SRCS) $(HDRS) $(C_OBJS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(C_OBJS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

$(TEST_BIN): $(TEST_SRCS) $(LIB_SRCS) $(HDRS) $(C_OBJS) $(wildcard $(TEST_DIR)/*.h)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) $(LIB_SRCS) $(C_OBJS) -o $@

test: $(TEST_BIN)
	$(TEST_BIN)

clean:
	rm -f $(TARGET) $(TEST_BIN) $(C_OBJS)

.PHONY: run test clean
