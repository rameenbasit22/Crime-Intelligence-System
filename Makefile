CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Ibackend/include

SOURCES = backend/src/main.cpp \
          backend/src/crime.cpp \
          backend/src/suspect.cpp \
          backend/src/evidence.cpp \
          backend/src/storage.cpp \
          backend/src/dynamic_array.cpp \
          backend/src/merge_sort.cpp \
          backend/src/bst.cpp \
          backend/src/avl.cpp \
          backend/src/bloom_filter.cpp \
          backend/src/relationship.cpp \
          backend/src/graph.cpp \
          backend/src/dashboard.cpp

TARGET = crime_system.exe

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	del $(TARGET)

.PHONY: all run clean