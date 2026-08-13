CPPFLAGS = -std=c++20 -Wall -Werror -pedantic -ggdb -pthread
HDRS = UDPSocket.h
OBJS = UDPSocket.o

%.o : %.cpp $(HDRS)
	g++ $(CPPFLAGS) -c $< -o $@

ice3 : send_udp recv_udp dns_lookup ice3_recv ice3_send

ice3_send : $(OBJS) ice3_send.o
	g++ -lpthread $^ -o $@

ice3_recv : $(OBJS) ice3_recv.o
	g++ -lpthread $^ -o $@

send_udp : send_udp.o
	g++ $^ -o $@

recv_udp : recv_udp.o
	g++ $^ -o $@

dns_lookup : dns_lookup.o
	g++ $^ -o $@

clean :
	rm -f *.o ice3_send ice3_recv send_udp recv_udp dns_lookup

