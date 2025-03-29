# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Icpp-httplib -Ilib/json -Isrc -Icryptopp -Llib -lcryptopp

# Targets
API_SRC = src/API_Server/api.cpp src/File/FileEncryptor.cpp
API_OUT = api

TEST_SRC = test.cpp
TEST_OUT = test

all: $(API_OUT) $(TEST_OUT)

$(API_OUT): $(API_SRC)
	$(CXX) $(CXXFLAGS) $(API_SRC) -o $(API_OUT)

$(TEST_OUT): $(TEST_SRC)
	$(CXX) $(CXXFLAGS) $(TEST_SRC) -o $(TEST_OUT)

clean:
	rm -f $(API_OUT) $(TEST_OUT)
