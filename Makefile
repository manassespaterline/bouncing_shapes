ifeq ($(OS), Windows_NT)
	PLATFORM := windows
else
	PLATFORM := linux
endif

# Compilador.
CXX := g++

# C++ Standart.
CPPSTD := -std=c++17

# Directories:
SRCDIR := src
INCDIR := include
LIBDIR := lib
BUILDDIR := build

ifeq ($(PLATFORM), windows)
	TARGET := $(BUILDDIR)/app.exe
else
	TARGET := $(BUILDDIR)/app
endif


ifeq ($(PLATFORM), linux)
	# Compilation flags.
	CXXFLAGS := $(CPPSTD) -Wall -Wextra -I$(INCDIR) $(shell pkg-config --cflags SDL2_ttf SDL2_image)

	# Linking flags.
	LDFLAGS := $(shell pkg-config --libs SDL2_ttf SDL2_image) # Aqui é onde pode ir -lSDL2_ttf e -lSDL2_image.
endif

ifeq ($(PLATFORM), windows)
	# Compilation flags.
	CXXFLAGS := $(CPPSTD) -Wall -Wextra -I$(INCDIR) -I/mingw64/include/SDL2 -I/mingw64/include/SDL2/SDL_ttf -D_REENTRANT

	# Linking flags.
	LDFLAGS := -L/mingw64/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf # Aqui é onde pode ir -lSDL2_ttf e -lSDL2_image.
endif

# Cross-compilation (windows 64 bits).
CROSS_CXX = x86_64-w64-mingw32-g++
SDL2_WIN_PATH := $(HOME)/mingw-sdl2

CROSS_CXXFLAGS := $(CPPSTD) -Wall -Wextra -I$(INCDIR) -I$(SDL2_WIN_PATH)/x86_64-w64-mingw32/include/SDL2 -D_REENTRANT
CROSS_LDFLAGS := -L$(SDL2_WIN_PATH)/x86_64-w64-mingw32/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf -mwindows


# AUTO DETECT FILES.

# Recursive discovery of all source files and objects.
SRCS := $(shell find $(SRCDIR) -name '*.cpp')
OBJS := $(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)

# COMPILATION RULES.

all: $(TARGET)

# Generates the executable.
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

cross:
	@mkdir -p $(BUILDDIR)
	$(CROSS_CXX) $(SRCS) -o $(BUILDDIR)/app.exe $(CROSS_CXXFLAGS) $(CROSS_LDFLAGS)

clean:
	rm -rf $(BUILDDIR)
