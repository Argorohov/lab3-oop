CXX := g++
BUILD_DIR := build
SOURCES := $(wildcard src/*.cpp src/*/*.cpp)
MODULES := $(sort $(dir $(SOURCES)))
OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/obj/%.o,$(SOURCES))
DIRECTORIES := $(sort $(patsubst %/,%,$(dir $(OBJECTS))))
INCLUDES := $(addprefix -I,$(MODULES))

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
GAME := $(BUILD_DIR)/game.exe
else
GAME := $(BUILD_DIR)/game
endif

.PHONY: all
all: $(GAME)

$(GAME): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o "$@" $^ $(LDLIBS)

.SECONDEXPANSION:
$(BUILD_DIR)/obj/%.o: src/%.cpp Makefile | $$(@D)
	$(CXX) $(CPPFLAGS) $(INCLUDES) -std=c++17 $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(DIRECTORIES):
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$@)" mkdir "$(subst /,\,$@)"
else
	@mkdir -p "$@"
endif

-include $(OBJECTS:.o=.d)
