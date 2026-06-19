CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = server

SRC = \
	tcp_server.cpp \
	http_parser.cpp \
	http_router.cpp \
	http_serializer.cpp \
	static_files.cpp

OBJ = $(SRC:.cpp=.o)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)