
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g -Weffc++
LDFLAGS = 

SRC_DIR = src
INC_DIR = include
BIN_DIR = bin

INCLUDES = -I$(INC_DIR)

DEBUG_FLAGS = -DDEBUG
RELEASE_FLAGS = -DNDEBUG

SOURCES = \
	$(SRC_DIR)/AudioTrack.cpp \
	$(SRC_DIR)/CacheSlot.cpp \
	$(SRC_DIR)/ConfigurationManager.cpp \
	$(SRC_DIR)/DJSession.cpp \
	$(SRC_DIR)/DJLibraryService.cpp \
	$(SRC_DIR)/DJControllerService.cpp \
	$(SRC_DIR)/MixingEngineService.cpp \
	$(SRC_DIR)/LRUCache.cpp \
	$(SRC_DIR)/MP3Track.cpp \
	$(SRC_DIR)/Playlist.cpp \
	$(SRC_DIR)/SessionFileParser.cpp \
	$(SRC_DIR)/WAVTrack.cpp \
	$(SRC_DIR)/main.cpp

OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BIN_DIR)/%.o,$(SOURCES))

TARGET = $(BIN_DIR)/dj_manager

all: dirs $(TARGET)

dirs:
	mkdir -p $(BIN_DIR)

$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete! Run with: ./$(TARGET)"

debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: all
	@echo "Debug build complete!"

release: CXXFLAGS += $(RELEASE_FLAGS)
release: all
	@echo "Release build complete!"

$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

test-leaks: debug
	@echo "Running memory leak test with valgrind..."
	@echo "Note: Install valgrind first: sudo apt-get install valgrind"
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

test: $(TARGET)
	@echo "Running quick test..."
	./$(TARGET)

clean:
	@echo "Cleaning up..."
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete!"

install-deps:
	@echo "Installing development dependencies..."
	sudo apt-get update
	sudo apt-get install -y build-essential g++ valgrind gdb

help:
	@echo "DJ Track Session Manager - Build Targets:"
	@echo ""
	@echo "  all          - Build the program (default)"
	@echo "  debug        - Build with debug information"
	@echo "  release      - Build optimized version"
	@echo "  test         - Run the program"
	@echo "  test-leaks   - Run with valgrind memory leak detection"
	@echo "  clean        - Remove build files"
	@echo "  install-deps - Install required development tools"
	@echo "  help         - Show this help message"
	@echo ""

.PHONY: all debug sanitize release test test-leaks clean install-deps help examination
