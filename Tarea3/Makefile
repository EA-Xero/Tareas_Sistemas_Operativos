CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -lpthread -IApp

SRC_DIR = App
OUT_DIR = out

# Compilara cualquier archivo .cpp en la carpeta App
SRCS = $(wildcard $(SRC_DIR)/*.cpp)

# Mandara el output a la carpeta out
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OUT_DIR)/%.o, $(SRCS))

#el main va a out/simulador
TARGET = $(OUT_DIR)/simulador

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

$(OUT_DIR)/%.o: $(SRC_DIR)/%.cpp $(wildcard $(SRC_DIR)/*.hpp) | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

clean:
	rm -rf $(OUT_DIR)


#Opciones para tests

# Ejecucion rapida de tests con parametros validos por defecto
run: all
	./$(TARGET) 10 4 contigua 8 64

# Ejecucion automatica de casos borde (validos e invalidos)
# Los deje tranquilo por ahora, puedes crear un testbench si quieres
test: all
	@echo "=== 1. Casos invalidos (deben mostrar error y salir con codigo != 0) ==="
	-./$(TARGET) 0 4 contigua 8 64
	-./$(TARGET) -5 4 contigua 8 64
	-./$(TARGET) 10 0 contigua 8 64
	-./$(TARGET) 10 20480 contigua 8 64
	-./$(TARGET) 10 4 random 8 64
	-./$(TARGET) 10 4 contigua 0 64
	-./$(TARGET) 10 4 contigua 64 8
	-./$(TARGET) 10 4 contigua 8 20000
	-./$(TARGET) abc 4 contigua 8 64
	-./$(TARGET) 10 4 contigua
	@echo "\n=== 2. Casos limite validos (la simulacion corre acelerada hasta llenar el disco) ==="
	SIM_TICK_MS=0 ./$(TARGET) 1 1 CONTIGUA 1 1
	SIM_TICK_MS=0 ./$(TARGET) 1 1024 EnLaZaDa 1024 1024
	SIM_TICK_MS=0 ./$(TARGET) 10 3 indexada 5 100
