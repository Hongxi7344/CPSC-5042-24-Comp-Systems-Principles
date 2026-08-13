CPPFLAGS = -std=c++20 -Wall -Werror -pedantic -ggdb -pthread
HDRS = TCPServer.h TCPClient.h
OBJS = TCPServer.o TCPClient.o Participant.o Coordinator.o

P2 = Participant Coordinator

p2 : $(P2)

%.o : %.cpp $(HDRS)
	g++ $(CPPFLAGS) -c $< -o $@

Participant : TCPServer.o Participant.o
	g++ $(CPPFLAGS) -lpthread $^ -o $@

Coordinator : TCPClient.o Coordinator.o
	g++ $(CPPFLAGS) -lpthread $^ -o $@

send_udp : send_udp.o
	g++ $(CPPFLAGS) $^ -o $@

recv_udp : recv_udp.o
	g++ $(CPPFLAGS) $^ -o $@

dns_lookup : dns_lookup.o
	g++ $(CPPFLAGS) $^ -o $@

clean :
	rm -f *.o $(P2)