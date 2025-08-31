OUT=out
ENTRY=src
ENTRY_CPP_CLIENT=client.cpp
ENTRY_CPP_SERVER=server.cpp
OUT_CPP_CLIENT=DebsClient
OUT_CPP_SERVER=DebsServer
COMPILATOR=g++

make_client:
	$(COMPILATOR) $(ENTRY)/$(ENTRY_CPP_CLIENT) -o $(OUT)/$(OUT_CPP_CLIENT)
make_server:
	$(COMPILATOR) $(ENTRY)/$(ENTRY_CPP_SERVER) -o $(OUT)/$(OUT_CPP_SERVER)
run_server:
	./$(OUT)/$(OUT_CPP_SERVER)
run_client:
	./$(OUT)/$(OUT_CPP_CLIENT)
Client: make_client run_client
Server:	make_server run_server
all: make_client make_server