CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude  -MMD -MP
LDLIBS := -lsfml-graphics -lsfml-window -lsfml-system
TARGET := snowman-parabox
SRCS := src/main.cpp src/Case.cpp src/Monde.cpp src/Vue.cpp src/Controleur.cpp \
        src/Entite.cpp src/Cible.cpp src/Level.cpp src/LevelBuilder.cpp \
        src/Parser.cpp src/Jeu.cpp src/Historique.cpp
OBJS := $(SRCS:.cpp=.o)

DEPS := $(OBJS:.o=.d)

.PHONY: all clean run

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)