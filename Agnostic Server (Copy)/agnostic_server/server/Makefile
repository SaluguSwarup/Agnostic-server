CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = server

SRC = \
	tcp_server.cpp \
	http_parser.cpp \
	http_router.cpp \
	http_serializer.cpp \
	static_files.cpp \
	interaction.cpp \
	js_runtime.cpp

OBJ = $(SRC:.cpp=.o)

QUICKJS_DIR = quickjs
QUICKJS_LIB = $(QUICKJS_DIR)/libquickjs.a

LIBS = \
	$(QUICKJS_LIB) \
	-lm \
	-lpthread \
	-ldl

# ==========================
# Main Server
# ==========================

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) $(LIBS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(QUICKJS_DIR) -c $< -o $@

# ==========================
# QuickJS Test
# ==========================

quickjs_test: test_quickjs.cpp
	$(CXX) \
	$(CXXFLAGS) \
	-I$(QUICKJS_DIR) \
	test_quickjs.cpp \
	$(LIBS) \
	-o quickjs_test

# ==========================
# Clean
# ==========================

clean:
	rm -f \
	$(OBJ) \
	$(TARGET) \
	quickjs_test