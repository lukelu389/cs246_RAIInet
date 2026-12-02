# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            deletes all compiled dependencies and executables

# Target executable
TARGET = raiinet

# Source files (order matters: a module must come before the files that import it)
SRC = observer.cc subject.cc subject-impl.cc \
      link.cc link-impl.cc cell.cc cell-impl.cc board.cc board-impl.cc \
      core.cc player-impl.cc \
      quarantine.cc quarantine-impl.cc swap.cc swap-impl.cc \
      player.cc abilities-impl.cc \
      commandInterpreter.cc commandInterpreter-impl.cc \
      display.cc display-impl.cc textdisplay.cc textdisplay-impl.cc \
      xwindow.cc xwindow-impl.cc graphicsdisplay.cc graphicdisplay-impl.cc \
      game.cc game-impl.cc main.cc

# Dependencies / Modules
MODULES = iostream fstream sstream memory random utility vector stdexcept cstdlib string

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -fno-elide-constructors -Wall -std=c++20 -fmodules-ts -Werror=vla
XFLAGS = -I/opt/X11/include -L/opt/X11/lib -lX11
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR) # Dependencies for TARGET: SRC and MODULEDIR
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@ $(XFLAGS)

$(MODULEDIR): # To create MODULEDIR: compile all modules listed in MODULES
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR)
