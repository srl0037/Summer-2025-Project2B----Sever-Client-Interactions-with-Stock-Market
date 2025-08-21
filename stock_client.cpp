/*
********************
Susannah Lyon
Project 2B
CPSC 8140 // Mod 6
Dr. Dan Wooster
20 July 2025
********************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <strings.h>
#include <netdb.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include "List.h"
#include "Stock.h"
#include "Market.h"
#include <iostream>
#include <sstream> 
#include <iomanip>
#include <unistd.h> 

using namespace std;

#define BUFFER_SIZE 1024

/* define a port number to connect to ....*/
#define PORT 7777 // the port client will be connecting to 

#define MAXDATASIZE 100 // max number of bytes we can get at once 

int main(int argc, char *argv[])
{

	int sockfd, numbytes;  
    char buf[MAXDATASIZE];
    struct hostent *he;
    struct sockaddr_in their_addr; // connector's address information 

    if (argc != 2) {
        fprintf(stderr,"usage: client hostname\n");
        exit(1);
    }

    if ((he=gethostbyname(argv[1])) == NULL) {  // get the host info 
        perror("gethostbyname");
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    their_addr.sin_family = AF_INET;    // host byte order 
    their_addr.sin_port = htons(PORT);  // short, network byte order 
    their_addr.sin_addr = *((struct in_addr *)he->h_addr);
    bzero(&(their_addr.sin_zero), 8);   // zero the rest of the struct 	
	
	sleep(1);
	 if (connect(sockfd,(struct sockaddr *)&their_addr, sizeof(struct sockaddr)) == -1) {
        perror("connect");
        exit(1);
    }
	
	//variables
	List <Stock> stockList;
	float available_money = 10000.00;
	char sym[4];
   string quantity;
	int n;
	string stockDisplay = stockList.display();
	char request_buff[100];
	double price;
	string ticker;
	string stockName;
	int num_sold;
      
	cout << "Clinet: I have " << fixed << setprecision(2) <<  
   	available_money << " and the following stocks: " << endl 
       << "-------------------" << endl << stockDisplay.c_str()
       << "-------------------" << endl << endl;

	//primpt the user for purchase info
	cout << "Client What stock should client buy (provide valid ticker"
		"symbol)? ";
	//store value
   cin >> sym;
   cout << "Client: How many should client buy? (must be integer value) ";
   cin >> quantity;
   cout << endl;

   //build a string to send the purchase request
   //std::ostringstream send_string (std::ostringstream::ate);
   ostringstream send_string;
   send_string << sym << " " << quantity << " " << available_money << " " ;

   //making a string out of send_string and placing into char buff
   strncpy(request_buff, send_string.str().c_str(), sizeof(request_buff) - 1);
   request_buff[sizeof(request_buff) - 1] = '\0';
	n = strlen(request_buff);

	//send message to server
	if (send(sockfd, request_buff, n, 0) == -1)
		perror ("clinet send");

	//recieve the server's purhcase confirmation and update values
	// format num_sold@cost_per_share:ticker:full_name_of_stock
	//clear the line buffer
     
	if ((numbytes=recv(sockfd, buf, MAXDATASIZE, 0)) == -1) {
		perror("recv");
		exit(1);
	}

	if (numbytes <= 0) {
		cerr << "No data received from server.\n";
		close(sockfd);
	}
		
	buf[numbytes] = '\0';

	if (strcmp(buf, "0@0.00:NULL:No such stock")== 0){
		exit(0);
	}

	char* token = strtok(buf, "@");

	if (token == nullptr) {
    	cerr << "Failed to parse quantity." << endl;
    	exit(1);
	}
	num_sold = std::stoi(token);

	token = strtok(nullptr, ":");
	if (token == nullptr) {
    	cerr << "Failed to parse price." << endl;
    	exit(1);
	}

	price = std::stod(token);

	token = strtok(nullptr, ":");
	if (token == nullptr) {
		cerr << "Failed to parse ticker." << endl;
    	exit(1);
	}

	ticker.assign(token);

	token = strtok(nullptr, "\n");
	if (token == nullptr) {
   	cerr << "Failed to parse stock name." << endl;
   	exit(1);
	}
	
	stockName.assign(token);

	//update avail money
	available_money = available_money - (price*num_sold);

	//make new stock object with this info
	Stock newStock(stockName, ticker, num_sold, price);
	stockList.insert(newStock);

	// display an updated list of stock
	//updated buff creation
	string updatedDisplay = stockList.display();

	cout << "Clinet: clinet now has $" << fixed << setprecision(2) << 
		available_money << " and the following stocks: " << endl 
		<< "-------------------" << endl << updatedDisplay.c_str()
		<< "-------------------" << endl << endl;

	close(sockfd);
	exit(0);
	return 0;
	
}
