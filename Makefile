CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC_DIR  = src
SRCS     = $(wildcard $(SRC_DIR)/*.cpp)
TARGET   = tfidf

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	if exist $(TARGET).exe del $(TARGET).exe
	if exist $(TARGET) del $(TARGET)
