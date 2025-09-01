SERVER = server.out
CLIENT = client.out
OBJECTS = $(SERVER) $(CLIENT)

CFLAGS =
LDFLAGS =
CC = g++

all: $(OBJECTS)

$(SERVER): server.cpp
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)
	
$(CLIENT): client.cpp
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)	

.PHONY: clean

clean:
	rm -f $(OBJECTS)
	rm -f *.o
