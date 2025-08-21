all:	stock_server stock_client

stock_server:	stock_server.cpp Market.h Market.cpp HashMap.h HashMap.cpp LinkedHashStock.h LinkedHashStock.cpp Stock.h Stock.cpp StringList.h StringList.cpp
	g++ -g -Wall -o stock_server stock_server.cpp Market.cpp HashMap.cpp LinkedHashStock.cpp Stock.cpp StringList.cpp

stock_client:	stock_client.cpp Market.h Market.cpp HashMap.h HashMap.cpp LinkedHashStock.h LinkedHashStock.cpp Stock.h Stock.cpp StringList.h StringList.cpp List.h
	g++ -g -Wall -o stock_client stock_client.cpp Market.cpp HashMap.cpp LinkedHashStock.cpp Stock.cpp StringList.cpp List.h

clean:
	rm MarketParentChild stock_server stock_client
