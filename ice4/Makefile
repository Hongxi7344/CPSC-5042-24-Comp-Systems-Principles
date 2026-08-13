CPPFLAGS = -std=c++20 -Wall -Werror -pedantic -ggdb -pthread
HDRS = UDPSocket.h TCPServer.h TCPClient.h
ICE3 = send_udp recv_udp dns_lookup ice3_recv ice3_send
ICE4 = server_tcp client_tcp ice4_server ice4_client

%.o : %.cpp $(HDRS)
	g++ $(CPPFLAGS) -c $< -o $@

ice4 : $(ICE4)

ice3 : $(ICE3)

ice4_server : TCPServer.o ice4_server.o
	g++ -lpthread $^ -o $@

ice4_client : TCPClient.o ice4_client.o
	g++ -lpthread $^ -o $@

server_tcp : server_tcp.o
	g++ $^ -o $@

client_tcp : client_tcp.o
	g++ $^ -o $@

ice3_send : UDPSocket.o ice3_send.o
	g++ -lpthread $^ -o $@

ice3_recv : UDPSocket.o ice3_recv.o
	g++ -lpthread $^ -o $@

send_udp : send_udp.o
	g++ $^ -o $@

recv_udp : recv_udp.o
	g++ $^ -o $@

dns_lookup : dns_lookup.o
	g++ $^ -o $@

clean :
	rm -f *.o $(ICE3) $(ICE4)

