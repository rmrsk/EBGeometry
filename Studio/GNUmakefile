# GNU makefile for building ebgstudio on its own, here in Studio/ (the binary is Studio/ebgstudio).
#
# EBGEOMETRY_HOME must point at the directory that contains EBGeometry.hpp (the
# EBGeometry repository root); it defaults to the in-tree location one level up.
# PRECISION selects the floating-point type models are built in (float, the
# default, or double). ASSERTIONS (ON/OFF) toggles EBGEOMETRY_EXPECT() runtime
# assertion checks. GPU (OFF, HIP or CUDA) compiles it for a GPU with hipcc or
# nvcc, so that render and view draw there (HIP_ARCH and CUDA_ARCH pick the
# target). VIEWER (SDL2 or OFF) builds the window of `ebgstudio view`, which
# needs SDL2; it is SDL2 when sdl2-config is found. A change of any of these, or
# of the library's headers, rebuilds what it affects. A CUDA build compiles the
# render kernels in parallel, one translation unit each (Kernels.cpp, see
# Kernels.hpp), JOBS at a time (default 7, the kernels and main.cpp at once,
# needing about 30 GB of memory; JOBS=3 needs about 15 GB, JOBS=1 compiles one
# at a time). Override any of these on the command line, e.g.:
#
#   make GPU=CUDA
#   make PRECISION=double VIEWER=OFF
#   make GPU=HIP HIP_ARCH=gfx942
#   make GPU=CUDA JOBS=3

EBGEOMETRY_HOME ?= ..
PRECISION       ?= float
ASSERTIONS      ?= OFF
GPU             ?= OFF
VIEWER          ?= $(if $(shell command -v sdl2-config 2>/dev/null),SDL2,OFF)
HIP_ARCH        ?= gfx90a
# The GPU in this machine (nvidia-smi), so that the binary carries its machine code; sm_70 without one.
CUDA_ARCH       ?= sm_$(or $(shell nvidia-smi --query-gpu=compute_cap --format=csv,noheader 2>/dev/null | grep -m1 -E '^[0-9]+\.[0-9]+$$' | tr -d .),70)

# make predefines CXX (as g++ on most systems), so `CXX ?=` would never apply: set it only when it
# still has make's built-in value. -std=c++17 is on the compile line, not in CXXFLAGS, so that a
# CXXFLAGS from the environment or the command line changes the optimization and warning flags only.
ifeq ($(origin CXX),default)
  CXX = g++
endif
CXXFLAGS ?= -O3 -march=native -Wall -Wextra

ifeq ($(GPU),HIP)
  CXX       = hipcc
  CXXFLAGS  = -O3 -Wall -Wextra -Wno-unused-parameter -x hip --offload-arch=$(HIP_ARCH)
else ifeq ($(GPU),CUDA)
  CXX       = nvcc
  CXXFLAGS  = -O3 -x cu -arch=$(CUDA_ARCH)
  LINKFLAGS = -arch=$(CUDA_ARCH)
else ifneq ($(GPU),OFF)
  $(error GPU must be OFF, HIP or CUDA)
endif

ifeq ($(ASSERTIONS),ON)
  CXXFLAGS += -DEBGEOMETRY_ENABLE_ASSERTIONS
endif

# The renderer draws on std::thread; older C libraries need -pthread for it (nvcc takes -lpthread).
ifeq ($(GPU),CUDA)
  LDLIBS += -lpthread
else
  LDLIBS += -pthread
endif

# VIEWER=SDL2 builds the window of `ebgstudio view`; it needs SDL2 and sdl2-config. Its panels are Dear ImGui's,
# fetched at IMGUI_TAG into _deps/imgui on the first build (git and the network needed then) and compiled with the host
# compiler HOSTCXX, whatever compiles main.cpp.
IMGUI_TAG ?= v1.93.0
IMGUI_DIR ?= _deps/imgui
HOSTCXX   ?= g++

# The window's fonts (SIL Open Font License 1.1), fetched at their tags into _deps/fonts on the first build, checked
# against their SHA-256, and compiled into the binary: Inter for the panes, JetBrains Mono for the model's text.
FONT_SANS_URL := https://raw.githubusercontent.com/rsms/inter/v4.1/docs/font-files/InterVariable.ttf
FONT_SANS_SHA := 4989b125924991b90d05b2d16e0e388c48f7d5bb8b30539bbf9c755278d0ccaf
FONT_MONO_URL := https://raw.githubusercontent.com/JetBrains/JetBrainsMono/v2.304/fonts/ttf/JetBrainsMono-Regular.ttf
FONT_MONO_SHA := a0bf60ef0f83c5ed4d7a75d45838548b1f6873372dfac88f71804491898d138f

# The file dialogs (portable-file-dialogs, one header, WTFPL), fetched at a commit and checked the same way: the
# system's own dialogs on Windows and macOS, zenity or kdialog on Linux.
PFD_URL := https://raw.githubusercontent.com/samhocevar/portable-file-dialogs/c12ea8c9a727f5320a2b4570aee863bbede2a204/portable-file-dialogs.h
PFD_SHA := 5cb1e6e63af588a274c676519be4cd763ce77904632c58a5b1393b438d1c7c6a

ifeq ($(VIEWER),SDL2)
  CXXFLAGS += -DEBGEOMETRY_VIEWER_SDL2 $(shell sdl2-config --cflags) -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends -I_deps/pfd
  LDLIBS   += $(shell sdl2-config --libs)
  ifeq ($(GPU),CUDA)
    CXXFLAGS += -DSDL_DISABLE_IMMINTRIN_H
  endif
  IMGUI_SOURCES := imgui imgui_draw imgui_tables imgui_widgets backends/imgui_impl_sdl2 backends/imgui_impl_sdlrenderer2
  IMGUI_OBJECTS := $(foreach s,$(IMGUI_SOURCES),_deps/imgui-$(notdir $(s)).o) _deps/studio-fonts.o
else ifneq ($(VIEWER),OFF)
  $(error VIEWER must be OFF or SDL2)
endif

# On Windows (MinGW-w64, in MSYS2): a console program, as CMake builds it (sdl2-config's -mwindows would make it a GUI
# one, whose commands print nothing), with COM's libraries for the file dialogs, objects past 2^16 sections, the 8 MB
# stack of Linux and macOS, which the language's depth limits are set for, and its manifest (ebgstudio.rc), which
# makes its code page UTF-8 so that it opens models in folders with any name.
ifeq ($(OS),Windows_NT)
  CXXFLAGS  += -Wa,-mbig-obj
  LDLIBS    := $(filter-out -mwindows,$(LDLIBS)) -lole32 -luuid -lshell32 -Wl,--stack,8388608
  RESOURCES := _deps/ebgstudio-resources.o
endif

TARGET  := ebgstudio
DEFINES := -I$(EBGEOMETRY_HOME) -DEBGEOMETRY_STUDIO_PRECISION=$(PRECISION)
JOBS    ?= 7

# What a build depends on besides its sources: the library's headers, and the settings, kept in .build-flags and
# rewritten only when they differ, so that switching PRECISION, GPU, VIEWER or ASSERTIONS rebuilds every object.
LIBRARY  := $(wildcard $(EBGEOMETRY_HOME)/EBGeometry.hpp $(EBGEOMETRY_HOME)/Source/*.hpp)
SETTINGS := $(CXX) $(CXXFLAGS) $(DEFINES) $(LDLIBS)
$(shell printf '%s\n' '$(SETTINGS)' | cmp -s - .build-flags || printf '%s\n' '$(SETTINGS)' > .build-flags)
DEPENDS  := .build-flags $(LIBRARY) $(wildcard Window.hpp Panels.hpp Theme.hpp Document.hpp LineEndings.hpp) \
            $(if $(IMGUI_OBJECTS),$(IMGUI_DIR)/imgui.h _deps/pfd/portable-file-dialogs.h)

ifeq ($(GPU),CUDA)
# The render kernels, one translation unit each (see Kernels.hpp, which gives both counts); without the window, only
# those the render command launches.
COUNT   := $(shell sed -n 's/.*constexpr int Count *= *\([0-9]*\);.*/\1/p' Kernels.hpp)
ifeq ($(VIEWER),OFF)
  COUNT := $(shell sed -n 's/.*constexpr int CountWithoutViewer *= *\([0-9]*\);.*/\1/p' Kernels.hpp)
endif
KERNELS := $(foreach k,$(shell seq 0 $$(($(COUNT) - 1))),kernel$(k).o)

MAKEFLAGS += -j$(JOBS)

$(TARGET): main.o $(KERNELS) $(IMGUI_OBJECTS) $(RESOURCES)
	$(CXX) $(LINKFLAGS) $^ -o $@ $(LDLIBS)

main.o: main.cpp Writer.hpp Kernels.hpp $(DEPENDS)
	$(CXX) -std=c++17 $(CXXFLAGS) $(DEFINES) -DEBGEOMETRY_STUDIO_SPLIT_KERNELS -c $< -o $@

kernel%.o: Kernels.cpp Kernels.hpp $(DEPENDS)
	$(CXX) -std=c++17 $(CXXFLAGS) $(DEFINES) -DEBGEOMETRY_STUDIO_KERNEL=$* -c $< -o $@
else
$(TARGET): main.cpp Writer.hpp $(DEPENDS) $(IMGUI_OBJECTS) $(RESOURCES)
	$(CXX) -std=c++17 $(CXXFLAGS) $(DEFINES) $< $(IMGUI_OBJECTS) $(RESOURCES) -o $@ $(LDLIBS)
endif

# The manifest, compiled into an object the linker takes (Windows only).
_deps/ebgstudio-resources.o: ebgstudio.rc ebgstudio.manifest
	mkdir -p _deps
	windres $< -O coff -o $@

# Dear ImGui: fetched once, at its tag; its sources compiled with the host compiler.
$(IMGUI_DIR)/imgui.h:
	git clone --quiet --depth 1 --branch $(IMGUI_TAG) https://github.com/ocornut/imgui.git $(IMGUI_DIR)

_deps/imgui-%.o: $(IMGUI_DIR)/imgui.h
	$(HOSTCXX) -std=c++17 -O2 $(shell sdl2-config --cflags) -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends -c \
	  $(firstword $(wildcard $(IMGUI_DIR)/$*.cpp $(IMGUI_DIR)/backends/$*.cpp)) -o $@

# The fonts: fetched once and checked, then turned into C arrays by ImGui's own tool (made extern: a const array at
# namespace scope is local to its file in C++).
_deps/fonts/sans.ttf:
	mkdir -p _deps/fonts && curl -fsSL -o $@.part $(FONT_SANS_URL)
	echo "$(FONT_SANS_SHA)  $@.part" | sha256sum -c --quiet - && mv $@.part $@

_deps/fonts/mono.ttf:
	mkdir -p _deps/fonts && curl -fsSL -o $@.part $(FONT_MONO_URL)
	echo "$(FONT_MONO_SHA)  $@.part" | sha256sum -c --quiet - && mv $@.part $@

_deps/pfd/portable-file-dialogs.h:
	mkdir -p _deps/pfd && curl -fsSL -o $@.part $(PFD_URL)
	echo "$(PFD_SHA)  $@.part" | sha256sum -c --quiet - && mv $@.part $@

_deps/binary_to_compressed_c: $(IMGUI_DIR)/imgui.h
	$(HOSTCXX) -O2 $(IMGUI_DIR)/misc/fonts/binary_to_compressed_c.cpp -o $@

_deps/studio-fonts.cpp: _deps/binary_to_compressed_c _deps/fonts/sans.ttf _deps/fonts/mono.ttf
	./_deps/binary_to_compressed_c -nostatic -base85 _deps/fonts/sans.ttf StudioInter > $@.raw
	./_deps/binary_to_compressed_c -nostatic -base85 _deps/fonts/mono.ttf StudioMono >> $@.raw
	sed 's/^const /extern const /' $@.raw > $@.part && mv $@.part $@ && rm -f $@.raw

_deps/studio-fonts.o: _deps/studio-fonts.cpp
	$(HOSTCXX) -std=c++17 -O0 -c $< -o $@

.PHONY: clean
clean:
	$(RM) $(TARGET) main.o kernel*.o .build-flags _deps/imgui-*.o _deps/studio-fonts.*
