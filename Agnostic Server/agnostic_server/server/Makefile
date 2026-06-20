CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = server

SRC = \
	tcp_server.cpp \
	http_parser.cpp \
	http_serializer.cpp \
	http_dynamic_router.cpp \
	http_static_router.cpp \
	static_files.cpp \
	interaction.cpp \
	js_runtime.cpp

OBJ = $(SRC:.cpp=.o)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) quickjs/libquickjs.a -lm -lpthread -ldl -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)