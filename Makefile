CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
TARGET   = task_manager
SRCDIR   = src
SRCS     = $(SRCDIR)/Task.cpp $(SRCDIR)/User.cpp $(SRCDIR)/Project.cpp \
           $(SRCDIR)/FileManager.cpp $(SRCDIR)/TaskManager.cpp main.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run
