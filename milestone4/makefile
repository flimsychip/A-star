# name to be given to exec file
TARGET := astar

# compiler
CXX := g++
# compilation flags
CXXFLAGS := -std=c++17 -Wall -g
# generate makefile dependencies
# these files will have .d instead of .o as the output
CPPFLAGS := -MMD -MP

# folder to contain build files (.o and .d)
BUILD_DIR := ./build
# path to folder containing source files (.cpp)
SRC_DIRS := ./src

# find all the files to compile
SRCS := $(shell find $(SRC_DIRS) -name '*.cpp')

# prepends BUILD_DIR and appends .o to every src file
OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# string substitution
# as an example, ./build/hello.o turns into ./build/hello.d
DEPS := $(OBJS:.o=.d)

# links .o files together
# $< is prereqs (all of objs)
# $@ is target file (build/target)
$(BUILD_DIR)/$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# compile each .cpp file into a .o file
# $< is first prereq (%.cpp)
# @ to suppress printing of command
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

.PHONY: clean run all
# clean up object files and executable
clean:
	rm -rf $(BUILD_DIR)
# run the program
# @ to suppress printing of command
run: $(BUILD_DIR)/$(TARGET)
	@./$(BUILD_DIR)/$(TARGET)

# include the .d makefiles
# - to suppress missing makefile errors on first build
# sort will remove duplicate header targets
-include $(sort $(DEPS))