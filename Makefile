# Carpetas
SRC = src
INC = include
OBJDIR = build
DOC = doc
DATOS = datos

# Archivos fuente
CPP = $(SRC)/main.cpp $(SRC)/evento.cpp $(SRC)/arboleventos.cpp
OBJ = $(patsubst $(SRC)/%.cpp,$(OBJDIR)/%.o,$(CPP))

# Compilador y opciones
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -I$(INC)

# Ejecutable
TARGET = programa

# Regla principal
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

$(OBJDIR)/%.o: $(SRC)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

# Reglas de limpieza
clean:
	rm -rf $(OBJDIR) $(TARGET)

distclean: clean
	rm -rf $(DOC)/html $(DOC)/latex

# Documentación
doc:
	doxygen $(DOC)/Doxyfile

# Ejecutar el programa
run: $(TARGET)
	./$(TARGET)

# Depuración
debug: CXXFLAGS += -g
debug: $(TARGET)

# Instalación (crear estructura de directorios)
init:
	mkdir -p $(SRC) $(INC) $(OBJDIR) $(DOC) $(DATOS)

.PHONY: all clean distclean doc run debug init